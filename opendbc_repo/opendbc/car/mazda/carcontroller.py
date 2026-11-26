from types import SimpleNamespace

from opendbc.can import CANPacker
from opendbc.car import DT_CTRL, Bus, structs
from opendbc.car.common.filter_simple import FirstOrderFilter
from opendbc.car.lateral import apply_driver_steer_torque_limits
from opendbc.car.interfaces import CarControllerBase
from opendbc.car.mazda import mazdacan
from opendbc.car.mazda.values import CarControllerParams, Buttons, MazdaFlags

VisualAlert = structs.CarControl.HUDControl.VisualAlert
LongCtrlState = structs.CarControl.Actuators.LongControlState

# GEN2 ACC hold/resume timing, in 100 Hz frames
HOLD_DELAY_FRAMES = 50     # wait 0.5 s after stopping before holding
HOLD_FRAMES = 600          # hold the electric brake for up to 6 s
RESUME_FRAMES = 50         # keep RESUME asserted for 0.5 s to release the brake


def ti_limits(ccp):
  return SimpleNamespace(STEER_MAX=ccp.TI_STEER_MAX, STEER_DELTA_UP=ccp.TI_STEER_DELTA_UP,
                         STEER_DELTA_DOWN=ccp.TI_STEER_DELTA_DOWN, STEER_DRIVER_ALLOWANCE=ccp.TI_STEER_DRIVER_ALLOWANCE,
                         STEER_DRIVER_MULTIPLIER=ccp.TI_STEER_DRIVER_MULTIPLIER, STEER_DRIVER_FACTOR=ccp.TI_STEER_DRIVER_FACTOR)


class CarController(CarControllerBase):
  def __init__(self, dbc_names, CP):
    super().__init__(dbc_names, CP)
    self.apply_torque_last = 0
    self.ti_apply_torque_last = 0
    self.packer = CANPacker(dbc_names[Bus.pt])
    self.brake_counter = 0
    self.ccp = CarControllerParams(CP)
    self.ti_ccp = ti_limits(self.ccp)
    self.gen1 = not (CP.flags & (MazdaFlags.GEN2 | MazdaFlags.GEN3))
    self.torque_interceptor = self.gen1 and bool(CP.flags & MazdaFlags.TORQUE_INTERCEPTOR)

    self.hold_timer_frame = 0
    self.hold_delay_frame = 0
    self.resume_timer_frame = 0
    self.acc_filter = FirstOrderFilter(0.0, .1, DT_CTRL, initialized=False)
    self.long_active_last = False

    # Set by openpilot.starpilot.controller_extensions.configure_controller when Blended ACC is enabled.
    # None means plain openpilot longitudinal (the same as Blended ACC off).
    self.blended_acc_input = None

  def _blended_target(self, CC, op_acc, stock_acc):
    """Blended ACC: follow stock ACC unless experimental mode is active, filtering the handoff."""
    if not CC.longActive:
      return stock_acc
    if not self.long_active_last:
      self.acc_filter.initialized = False
    target = op_acc if self.blended_acc_input.experimental_active() else stock_acc
    return self.acc_filter.update(target)

  def update(self, CC, CS, now_nanos):
    _projection = self.learning_projection_observer
    if _projection is not None:
      _projection.begin(CC.actuators.torque, self.frame)
    can_sends = []

    apply_torque = 0
    ti_apply_torque = 0

    if CC.latActive:
      # calculate steer and also set limits due to driver torque
      new_torque = int(round(CC.actuators.torque * self.ccp.STEER_MAX))
      if _projection is not None:
        _projection.input(new_torque, self.ccp.STEER_MAX, self.apply_torque_last, CS.out.steeringTorque, self.ccp, limiter='driver')
      apply_torque = apply_driver_steer_torque_limits(new_torque, self.apply_torque_last,
                                                      CS.out.steeringTorque, self.ccp)
      if self.torque_interceptor and CS.ti_lkas_allowed:
        ti_new_torque = int(round(CC.actuators.torque * self.ti_ccp.STEER_MAX))
        ti_apply_torque = apply_driver_steer_torque_limits(ti_new_torque, self.ti_apply_torque_last,
                                                           CS.out.steeringTorque, self.ti_ccp)

    self.apply_torque_last = apply_torque
    self.ti_apply_torque_last = ti_apply_torque

    if self.gen1:
      if CC.cruiseControl.cancel:
        # If brake is pressed, let us wait >70ms before trying to disable crz to avoid
        # a race condition with the stock system, where the second cancel from openpilot
        # will disable the crz 'main on'. crz ctrl msg runs at 50hz. 70ms allows us to
        # read 3 messages and most likely sync state before we attempt cancel.
        self.brake_counter = self.brake_counter + 1
        if self.frame % 10 == 0 and not (CS.out.brakePressed and self.brake_counter < 7):
          # Cancel Stock ACC if it's enabled while OP is disengaged
          # Send at a rate of 10hz until we sync with stock ACC state
          can_sends.append(mazdacan.create_button_cmd(self.packer, self.CP, CS.crz_btns_counter, Buttons.CANCEL))
      else:
        self.brake_counter = 0
        if CC.cruiseControl.resume and self.frame % 5 == 0:
          # Mazda Stop and Go requires a RES button (or gas) press if the car stops more than 3 seconds
          # Send Resume button when planner wants car to move
          can_sends.append(mazdacan.create_button_cmd(self.packer, self.CP, CS.crz_btns_counter, Buttons.RESUME))

      # send HUD alerts
      if self.frame % 50 == 0 and CS.cam_laneinfo is not None:
        ldw = CC.hudControl.visualAlert == VisualAlert.ldw
        steer_required = CC.hudControl.visualAlert == VisualAlert.steerRequired
        # TODO: find a way to silence audible warnings so we can add more hud alerts
        steer_required = steer_required and CS.lkas_allowed_speed
        can_sends.append(mazdacan.create_alert_command(self.packer, CS.cam_laneinfo, ldw, steer_required))

      # GEN1 Radar Interceptor longitudinal
      if self.CP.openpilotLongitudinalControl and CS.crz_info is not None:
        hold = False
        if CS.out.standstill:
          hold = (self.frame - self.hold_timer_frame) < HOLD_FRAMES
        else:
          self.hold_timer_frame = self.frame
          stock_acc = CS.crz_info["ACCEL_CMD"]
          op_acc = max(-1000, min(CC.actuators.accel * 1150, 1000))
          if self.blended_acc_input is not None:
            acc_output = self._blended_target(CC, op_acc, stock_acc)
          else:
            acc_output = op_acc
          CS.crz_info["ACCEL_CMD"] = max(-1000, min(acc_output, 1000))

        if self.frame % 2 == 0:
          can_sends.extend(mazdacan.create_radar_command(self.packer, self.frame, CC.longActive, CS, hold))

    elif self.CP.flags & MazdaFlags.GEN2 and CS.acc is not None:
      if self.CP.openpilotLongitudinalControl:
        stock_acc = CS.acc["ACCEL_CMD"]
        op_acc = (CC.actuators.accel * 200) + 2000
        if self.blended_acc_input is not None:
          acc_output = self._blended_target(CC, op_acc, stock_acc)
        else:
          acc_output = op_acc if CC.longActive else stock_acc
        CS.acc["ACCEL_CMD"] = acc_output

      if self.frame % 2 == 0:  # send ACC command at 50hz
        # Without this hold/resume logic the car only stops momentarily and then creeps forward.
        # Holding lets the electric brake hold the car; the hold delay also works around stock ACC
        # sometimes braking too early when coming to a stop.
        hold = False
        if CS.out.standstill:
          if (self.frame - self.hold_delay_frame) >= HOLD_DELAY_FRAMES:
            if ((CC.cruiseControl.resume and CC.actuators.longControlState != LongCtrlState.stopping) or
                CC.cruiseControl.override or CS.out.gasPressed or
                CC.actuators.longControlState == LongCtrlState.starting or CS.acc["RESUME"]):
              self.resume_timer_frame = self.frame
            else:
              hold = (self.frame - self.hold_timer_frame) < HOLD_FRAMES
        else:
          self.hold_timer_frame = self.frame
          self.hold_delay_frame = self.frame

        resume = (self.frame - self.resume_timer_frame) < RESUME_FRAMES
        can_sends.append(mazdacan.create_acc_cmd(self.packer, CS.acc, hold, resume))

    # send steering command (last, so the learning projection observes the steering frame)
    can_sends.extend(mazdacan.create_steering_control(self.packer, self.CP, self.frame, apply_torque, CS.cam_lkas,
                                                      ti_apply_torque if self.torque_interceptor else None))
    if _projection is not None and can_sends:
      _projection.emit('mazda.CAM_LKAS', apply_torque, CC.latActive, can_sends[-1])

    new_actuators = CC.actuators.as_builder()
    new_actuators.torque = apply_torque / self.ccp.STEER_MAX
    new_actuators.torqueOutputCan = apply_torque

    self.long_active_last = CC.longActive
    self.frame += 1
    if _projection is not None:
      _projection.finish(new_actuators.torque)
    return new_actuators, can_sends
