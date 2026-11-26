#!/usr/bin/env python3
from math import exp, fabs

import numpy as np

from opendbc.car import get_safety_config, structs
from opendbc.car.common.conversions import Conversions as CV
from opendbc.car.interfaces import CarInterfaceBase, TorqueFromLateralAccelCallbackType, LateralAccelFromTorqueCallbackType
from opendbc.car.mazda.carcontroller import CarController
from opendbc.car.mazda.carstate import CarState
from opendbc.car.mazda.values import CAR, LKAS_LIMITS, MazdaFlags, GEN2, GEN3


_CX5_EPS_SWAP_FW = {
  ('engine', 0x7E0): b'PX2H-188K2-E'.ljust(24, b'\x00'),
  ('transmission', 0x7E1): b'PYB2-21PS1-G'.ljust(24, b'\x00'),
  ('eps', 0x730): b'KSD5-3210X-C-00'.ljust(24, b'\x00'),
}

# sigmoid + linear lateral accel <-> torque curves (a, b, c, unused)
NON_LINEAR_TORQUE_PARAMS = {
  CAR.MAZDA_3_2019: (4.6, 0.6, 0.134, 0.3605),
  CAR.MAZDA_CX_30: (4.68689, 0.79999, 0.18244, 0.38763),
  CAR.MAZDA_CX_30_2023: (4.68689, 0.79999, 0.18244, 0.38763),
  CAR.MAZDA_CX_50: (4.68689, 0.79999, 0.18244, 0.38763),
}

DASHCAM_ONLY_EXEMPT = (CAR.MAZDA_CX5, CAR.MAZDA_CX5_2022, CAR.MAZDA_CX9_2021, CAR.MAZDA_CX8,
                       CAR.MAZDA_3_2019, CAR.MAZDA_CX_30, CAR.MAZDA_CX_50, CAR.MAZDA_3_2023, CAR.MAZDA_CX_30_2023)


def _has_cx5_eps_swap(car_fw):
  observed = {(str(fw.ecu), fw.address, bytes(fw.fwVersion)) for fw in car_fw
              if fw.brand == 'mazda' and fw.bus == 0 and fw.subAddress == 0 and not fw.logging and
              (str(fw.ecu), fw.address) in _CX5_EPS_SWAP_FW}
  return observed == {(ecu, address, version) for (ecu, address), version in _CX5_EPS_SWAP_FW.items()}


class CarInterface(CarInterfaceBase):
  CarState = CarState
  CarController = CarController

  def get_lataccel_torque_siglin(self) -> tuple[list[float], np.ndarray]:
    a, b, c, _ = NON_LINEAR_TORQUE_PARAMS[self.CP.carFingerprint]

    def torque_from_lateral_accel_siglin_func(lateral_acceleration: float) -> float:
      sig_input = a * lateral_acceleration
      sig = np.sign(sig_input) * (1 / (1 + exp(-fabs(sig_input))) - 0.5)
      return float((sig * b) + (lateral_acceleration * c))

    lataccel_values = np.arange(-8.0, 8.0, 0.01)
    torque_values = [torque_from_lateral_accel_siglin_func(x) for x in lataccel_values]
    assert min(torque_values) < -1 and max(torque_values) > 1, "The torque values should cover the range [-1, 1]"
    return torque_values, lataccel_values

  def torque_from_lateral_accel(self) -> TorqueFromLateralAccelCallbackType:
    if self.CP.carFingerprint in NON_LINEAR_TORQUE_PARAMS:
      torque_values, lataccel_values = self.get_lataccel_torque_siglin()

      def torque_from_lateral_accel_siglin(lateral_acceleration: float, torque_params: structs.CarParams.LateralTorqueTuning):
        return np.interp(lateral_acceleration, lataccel_values, torque_values)
      return torque_from_lateral_accel_siglin
    return self.torque_from_lateral_accel_linear

  def lateral_accel_from_torque(self) -> LateralAccelFromTorqueCallbackType:
    if self.CP.carFingerprint in NON_LINEAR_TORQUE_PARAMS:
      torque_values, lataccel_values = self.get_lataccel_torque_siglin()

      def lateral_accel_from_torque_siglin(torque: float, torque_params: structs.CarParams.LateralTorqueTuning):
        return np.interp(torque, torque_values, lataccel_values)
      return lateral_accel_from_torque_siglin
    return self.lateral_accel_from_torque_linear

  @staticmethod
  def _get_params(ret: structs.CarParams, candidate, fingerprint, car_fw, alpha_long, is_release, docs) -> structs.CarParams:
    ret.brand = "mazda"
    ret.safetyConfigs = [get_safety_config(structs.CarParams.SafetyModel.mazda)]
    ret.radarUnavailable = True
    ret.deprecated.enableBsm = True

    ret.dashcamOnly = candidate not in DASHCAM_ONLY_EXEMPT

    ret.steerActuatorDelay = 0.1
    ret.steerLimitTimer = 0.8

    CarInterfaceBase.configure_torque_tune(candidate, ret.lateralTuning)

    if candidate in GEN2 or candidate in GEN3:
      # GEN2/GEN3 steer through the Torque Interceptor (0x249 on bus 1), so there is no low-speed cutoff.
      ret.steerActuatorDelay = 0.5
      ret.steerAtStandstill = True
      ret.deprecated.enableBsm = False
      # Generation bits go in safetyParam; optional hardware bits are added by hardware_options.prepare().
      ret.safetyConfigs[0].safetyParam = int(int(ret.flags) & (MazdaFlags.GEN2 | MazdaFlags.GEN3))

      if candidate in GEN2:
        ret.alphaLongitudinalAvailable = alpha_long
        ret.openpilotLongitudinalControl = True
        ret.stopAccel = -0.5
        ret.longitudinalActuatorDelay = 0.35  # gas is ~0.25s and brake ~0.5s
        ret.longitudinalTuning.kiBP = [0., 35.]
        ret.longitudinalTuning.kiV = [0.1, 0.1]
        ret.deprecated.startingState = True
        ret.deprecated.vEgoStarting = 0.2
      else:
        ret.alphaLongitudinalAvailable = False
        ret.openpilotLongitudinalControl = False
    else:
      eps_swap = candidate == CAR.MAZDA_CX5 and _has_cx5_eps_swap(car_fw)
      # Both low-speed profiles still use the EPS LKAS_BLOCK signal in CarState.
      if candidate != CAR.MAZDA_CX5_2022 and not eps_swap:
        ret.minSteerSpeed = LKAS_LIMITS.DISABLE_SPEED * CV.KPH_TO_MS
      ret.centerToFront = ret.wheelbase * 0.41

    return ret
