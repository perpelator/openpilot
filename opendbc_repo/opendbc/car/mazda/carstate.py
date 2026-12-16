import copy

from opendbc.can import CANDefine, CANParser
from opendbc.car import DT_CTRL, Bus, create_button_events, structs
from opendbc.car.common.conversions import Conversions as CV
from opendbc.car.interfaces import CarStateBase
from opendbc.car.mazda.values import CAR, DBC, LKAS_LIMITS, TI_STATE, CarControllerParams, MazdaFlags
from opendbc.car.mazda.stock_aol import qualified

ButtonType = structs.CarState.ButtonEvent.Type

DASHBOARD_CARS = frozenset(CAR)


def uses_body_bus(CP):
  return bool(CP.flags & (MazdaFlags.GEN2 | MazdaFlags.GEN3 | MazdaFlags.TORQUE_INTERCEPTOR))


class DashboardCameraParser(CANParser):
  def __init__(self, dbc_name):
    super().__init__(dbc_name, [], 2)
    signs = "CAM_TRAFFIC_SIGNS"
    self.dashboard_parser = CANParser(dbc_name, [(signs, float('nan'))], 2, signals={signs: ("STOP_SIGN",)})

  def update(self, strings, sendcan=False):
    packets = strings
    if packets and not isinstance(packets[0], list | tuple):
      packets = [packets]
    result = super().update(packets, sendcan)
    admitted = [(stamp, [(address, data, bus) for address, data, bus in frames
                         if address == 0x35F and bus == 2 and len(data) == 8]) for stamp, frames in packets]
    self.dashboard_parser.update(admitted, sendcan)
    return result


class CarState(CarStateBase):
  def __init__(self, CP):
    super().__init__(CP)

    can_define = CANDefine(DBC[CP.carFingerprint][Bus.pt])
    self.shifter_values = can_define.dv["GEAR"]["GEAR"]
    if CP.flags & MazdaFlags.MANUAL_TRANSMISSION:
      self.shifter_values = can_define.dv["MANUAL_GEAR"]["GEAR"]
    self.params = CarControllerParams(CP)

    self.crz_btns_counter = 0
    self.acc_active_last = False
    self.lkas_allowed_speed = False

    self.distance_button = 0
    self.distance_setting = 0  # GEN2/GEN3: the car's ACC follow-distance setting, 0 while ACC is off
    self.accel_button = 0
    self.decel_button = 0
    self.cancel_button = 0
    self.dashboard_stop_sign = None
    self.cam_lkas = None
    self.cam_laneinfo = None

    # Torque Interceptor state (GEN1 TI)
    self.ti_ramp_down = False
    self.ti_version = 1
    self.ti_state = TI_STATE.RUN
    self.ti_violation = 0
    self.ti_error = 0
    self.ti_lkas_allowed = False
    self.ti_unhealthy_frames = 0  # GEN2/GEN3: consecutive frames with a TI CPU out of RUN or reporting a violation

    # Radar Interceptor / GEN2 passthrough copies of stock messages
    self.crz_info = None
    self.crz_cntr = None
    self.acc = None
    self._prev_steering_angle = 0.

  def update(self, can_parsers) -> structs.CarState:
    if self.CP.flags & (MazdaFlags.GEN2 | MazdaFlags.GEN3):
      return self.update_gen2(can_parsers)

    cp = can_parsers[Bus.pt]
    cp_cam = can_parsers[Bus.cam]
    ti = bool(self.CP.flags & MazdaFlags.TORQUE_INTERCEPTOR)

    ret = structs.CarState()

    self.parse_wheel_speeds(ret,
      cp.vl["WHEEL_SPEEDS"]["FL"],
      cp.vl["WHEEL_SPEEDS"]["FR"],
      cp.vl["WHEEL_SPEEDS"]["RL"],
      cp.vl["WHEEL_SPEEDS"]["RR"],
    )

    # Match panda speed reading
    speed_kph = cp.vl["ENGINE_DATA"]["SPEED"]
    ret.standstill = speed_kph <= .1

    can_gear = int(cp.vl["GEAR"]["GEAR"])
    ret.gearShifter = self.parse_gear_shifter(self.shifter_values.get(can_gear, None))

    ret.genericToggle = bool(cp.vl["BLINK_INFO"]["HIGH_BEAMS"])
    ret.leftBlindspot = cp.vl["BSM"]["LEFT_BS_STATUS"] != 0
    ret.rightBlindspot = cp.vl["BSM"]["RIGHT_BS_STATUS"] != 0
    ret.leftBlinker, ret.rightBlinker = self.update_blinker_from_lamp(40, cp.vl["BLINK_INFO"]["LEFT_BLINK"] == 1,
                                                                      cp.vl["BLINK_INFO"]["RIGHT_BLINK"] == 1)

    ret.steeringAngleDeg = cp.vl["STEER"]["STEER_ANGLE"]
    if ti:
      ti_feedback = can_parsers[Bus.body].vl["TI_FEEDBACK"]
      ret.steeringTorque = ti_feedback["TI_TORQUE_SENSOR"]
      self.ti_version = ti_feedback["VERSION_NUMBER"]
      self.ti_state = ti_feedback["STATE"]  # DISCOVER = 0, OFF = 1, DRIVER_OVER = 2, RUN = 3
      self.ti_violation = ti_feedback["VIOL"]  # 0 = no violation
      self.ti_error = ti_feedback["ERROR"]  # 0 = no error
      if self.ti_version > 1:
        self.ti_ramp_down = ti_feedback["RAMP_DOWN"] == 1
      ret.steeringPressed = abs(ret.steeringTorque) > LKAS_LIMITS.TI_STEER_THRESHOLD
      self.ti_lkas_allowed = not self.ti_ramp_down and self.ti_state == TI_STATE.RUN
    else:
      ret.steeringTorque = cp.vl["STEER_TORQUE"]["STEER_TORQUE_SENSOR"]
      ret.steeringPressed = abs(ret.steeringTorque) > LKAS_LIMITS.STEER_THRESHOLD

    ret.steeringTorqueEps = cp.vl["STEER_TORQUE"]["STEER_TORQUE_MOTOR"]
    ret.steeringRateDeg = cp.vl["STEER_RATE"]["STEER_ANGLE_RATE"]

    ret.brakePressed = cp.vl["PEDALS"]["BRAKE_ON"] == 1

    ret.seatbeltUnlatched = cp.vl["SEATBELT"]["DRIVER_SEATBELT"] == 0
    ret.doorOpen = any([cp.vl["DOORS"]["FL"], cp.vl["DOORS"]["FR"],
                        cp.vl["DOORS"]["BL"], cp.vl["DOORS"]["BR"]])

    # TODO: this should be from 0 - 1.
    ret.gasPressed = cp.vl["ENGINE_DATA"]["PEDAL_GAS"] > 0

    # Either due to low speed or hands off
    lkas_blocked = cp.vl["STEER_RATE"]["LKAS_BLOCK"] == 1

    if self.CP.minSteerSpeed > 0:
      # LKAS is enabled at 52kph going up and disabled at 45kph going down
      # wait for LKAS_BLOCK signal to clear when going up since it lags behind the speed sometimes
      if speed_kph > LKAS_LIMITS.ENABLE_SPEED and not lkas_blocked:
        self.lkas_allowed_speed = True
      elif speed_kph < LKAS_LIMITS.DISABLE_SPEED:
        self.lkas_allowed_speed = False
    else:
      self.lkas_allowed_speed = True

    # TODO: the signal used for available seems to be the adaptive cruise signal, instead of the main on
    #       it should be used for carState.cruiseState.nonAdaptive instead
    if self.CP.flags & (MazdaFlags.RADAR_INTERCEPTOR | MazdaFlags.NO_MRCC):
      if self.CP.flags & MazdaFlags.RADAR_INTERCEPTOR:
        self.crz_info = copy.copy(cp_cam.vl["CRZ_INFO"])
        self.crz_cntr = copy.copy(cp_cam.vl["CRZ_CTRL"])
      ret.cruiseState.enabled = cp.vl["PEDALS"]["ACC_ACTIVE"] == 1
      ret.cruiseState.available = cp.vl["PEDALS"]["CRZ_AVAILABLE"] == 1
    else:
      ret.cruiseState.available = cp.vl["CRZ_CTRL"]["CRZ_AVAILABLE"] == 1
      ret.cruiseState.enabled = cp.vl["CRZ_CTRL"]["CRZ_ACTIVE"] == 1
    ret.cruiseState.standstill = cp.vl["PEDALS"]["STANDSTILL"] == 1
    ret.cruiseState.speed = cp.vl["CRZ_EVENTS"]["CRZ_SPEED"] * CV.KPH_TO_MS

    no_fsc = bool(self.CP.flags & MazdaFlags.NO_FSC)
    # stock lkas should be on
    # TODO: is this needed?
    ret.invalidLkasSetting = (not no_fsc) and cp_cam.vl["CAM_LANEINFO"]["LANE_LINES"] == 0

    if not ti:
      if ret.cruiseState.enabled:
        if not self.lkas_allowed_speed and self.acc_active_last:
          self.low_speed_alert = True
        else:
          self.low_speed_alert = False
      ret.lowSpeedAlert = self.low_speed_alert

    # Check if LKAS is disabled due to lack of driver torque when all other states indicate
    # it should be enabled (steer lockout). Don't warn until we actually get lkas active
    # and lose it again, i.e, after initial lkas activation
    ret.steerFaultTemporary = self.lkas_allowed_speed and lkas_blocked and not self.ti_lkas_allowed

    self.acc_active_last = ret.cruiseState.enabled

    self.crz_btns_counter = cp.vl["CRZ_BTNS"]["CTR"]

    # parsers used by the Radar Interceptor message builders
    self.cp = cp
    self.cp_cam = cp_cam

    # camera signals
    if not no_fsc:
      self.cam_lkas = cp_cam.vl["CAM_LKAS"]
      self.cam_laneinfo = cp_cam.vl["CAM_LANEINFO"]
      ret.steerFaultPermanent = (not ti) and cp_cam.vl["CAM_LKAS"]["ERR_BIT_1"] == 1

    # cruise control button events: distance, inc, and dec
    prev_cancel_button = self.cancel_button
    self.cancel_button = cp.vl["CRZ_BTNS"]["CAN_OFF"]
    prev_distance_button = self.distance_button
    prev_accel_button = self.accel_button
    prev_decel_button = self.decel_button
    self.distance_button = cp.vl["CRZ_BTNS"]["DISTANCE_LESS"]
    self.accel_button = cp.vl["CRZ_BTNS"]["RES"]
    self.decel_button = cp.vl["CRZ_BTNS"]["SET_M"]

    ret.buttonEvents = [
      *(create_button_events(self.cancel_button, prev_cancel_button, {1: ButtonType.cancel}) if qualified(self.CP, marked_only=True) else []),
      *create_button_events(self.distance_button, prev_distance_button, {1: ButtonType.gapAdjustCruise}),
      *create_button_events(self.accel_button, prev_accel_button, {1: ButtonType.accelCruise}),
      *create_button_events(self.decel_button, prev_decel_button, {1: ButtonType.decelCruise}),
    ]

    self.dashboard_stop_sign = None
    if isinstance(cp_cam, DashboardCameraParser):
      dashboard = cp_cam.dashboard_parser
      stamp = dashboard.ts_nanos["CAM_TRAFFIC_SIGNS"]["STOP_SIGN"]
      if stamp > 0:
        self.dashboard_stop_sign = (dashboard.vl["CAM_TRAFFIC_SIGNS"]["STOP_SIGN"] == 9, stamp)

    return ret

  def update_gen2(self, can_parsers) -> structs.CarState:
    cp = can_parsers[Bus.pt]
    cp_cam = can_parsers[Bus.cam]
    cp_body = can_parsers[Bus.body]
    ret = structs.CarState()

    self.parse_wheel_speeds(ret,
      cp_cam.vl["WHEEL_SPEEDS"]["FL"],
      cp_cam.vl["WHEEL_SPEEDS"]["FR"],
      cp_cam.vl["WHEEL_SPEEDS"]["RL"],
      cp_cam.vl["WHEEL_SPEEDS"]["RR"],
    )

    # Driver torque comes from the Torque Interceptor on the aux bus
    ret.steeringTorque = cp_body.vl["TI_FEEDBACK"]["STEER_TORQUE_SENSOR"]
    ret.steeringPressed = abs(ret.steeringTorque) > self.params.STEER_DRIVER_ALLOWANCE

    if self.CP.flags & MazdaFlags.MANUAL_TRANSMISSION:
      can_gear = int(cp_cam.vl["MANUAL_GEAR"]["GEAR"])
    else:
      can_gear = int(cp_cam.vl["GEAR"]["GEAR"])
    ret.gearShifter = self.parse_gear_shifter(self.shifter_values.get(can_gear, None))

    ret.leftBlinker, ret.rightBlinker = self.update_blinker_from_lamp(100, cp.vl["BLINK_INFO"]["LEFT_BLINK"] == 1,
                                                                      cp.vl["BLINK_INFO"]["RIGHT_BLINK"] == 1)

    ret.gasPressed = cp_cam.vl["ENGINE_DATA"]["PEDAL_GAS"] > 0
    ret.seatbeltUnlatched = False  # cruise will not engage if seatbelt is unlatched (handled by car)
    ret.doorOpen = False  # cruise will not engage if a door is open (handled by car)
    ret.brakePressed = cp.vl["BRAKE_PEDAL"]["BRAKE_PRESSED"] == 1
    ret.steerFaultPermanent = False  # TODO: locate signal; the car shows a dash light on fault
    # The TI's four CPUs report RUN with no violation while healthy; anything else means our torque may not reach the rack.
    # A healthy TI also reports a short violation right after power-on, which this surfaces as a standstill-only advisory.
    ti_feedback = cp_body.vl["TI_FEEDBACK"]
    ti_healthy = all(ti_feedback[f"CPU_{i}_STATE"] == TI_STATE.RUN and ti_feedback[f"CPU_{i}_VIOL"] == 0 for i in range(4))
    self.ti_unhealthy_frames = 0 if ti_healthy else self.ti_unhealthy_frames + 1
    ret.steerFaultTemporary = self.ti_unhealthy_frames > LKAS_LIMITS.TI_FAULT_FRAMES

    unit_conversion = CV.MPH_TO_MS if cp.vl["SYSTEM_SETTINGS"]["IMPERIAL_UNIT"] else CV.KPH_TO_MS
    ret.standstill = cp_cam.vl["SPEED"]["SPEED"] * unit_conversion < 0.1
    if self.CP.flags & MazdaFlags.GEN2:
      ret.cruiseState.speed = cp.vl["CRUZE_STATE"]["CRZ_SPEED"] * unit_conversion
      ret.cruiseState.enabled = cp.vl["CRUZE_STATE"]["CRZ_STATE"] >= 2
      ret.cruiseState.available = cp.vl["CRUZE_STATE"]["CRZ_STATE"] != 0
    else:
      ret.cruiseState.speed = cp_body.vl["CRUZE_STATE"]["CRZ_SPEED"] * unit_conversion
      ret.cruiseState.enabled = cp_body.vl["CRUZE_STATE"]["CRZ_STATE"] >= 3
      ret.cruiseState.available = cp_body.vl["CRUZE_STATE"]["CRZ_STATE"] >= 2
    ret.steeringAngleDeg = cp.vl["STEER"]["STEER_ANGLE"]
    ret.steeringRateDeg = (ret.steeringAngleDeg - self._prev_steering_angle) / DT_CTRL
    self._prev_steering_angle = ret.steeringAngleDeg
    ret.cruiseState.standstill = ret.standstill if not self.CP.openpilotLongitudinalControl else False

    # GEN2/GEN3 expose no distance button, only the follow-distance setting it steps (1-4, 0 while ACC is off).
    # StarPilot's personality follows this setting (openpilot/starpilot/car/toyota/gap_personality.py).
    cruze_state = cp.vl["CRUZE_STATE"] if self.CP.flags & MazdaFlags.GEN2 else cp_body.vl["CRUZE_STATE"]
    self.distance_setting = int(cruze_state["DISTANCE_SETTING"])

    if self.CP.flags & MazdaFlags.GEN2:
      self.acc = copy.copy(cp.vl["ACC"])

    return ret

  @staticmethod
  def get_can_parsers(CP):
    dbc = DBC[CP.carFingerprint][Bus.pt]
    parsers = {
      Bus.pt: CANParser(dbc, [], 0),
      Bus.cam: (DashboardCameraParser(dbc)
                if CP.brand == 'mazda' and CP.carFingerprint in DASHBOARD_CARS and
                int(CP.flags) == int(MazdaFlags.GEN1) and not CP.notCar
                else CANParser(dbc, [], 2)),
    }
    if uses_body_bus(CP):
      parsers[Bus.body] = CANParser(dbc, [], 1)
    return parsers
