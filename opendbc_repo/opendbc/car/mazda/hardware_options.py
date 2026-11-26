"""Optional Mazda hardware selected at startup (MoreTore Torque/Radar Interceptor and related options).

These options change CarParams and the panda safety param, so they are read once from vehicle
preferences before the interface is created and applied here. opendbc never reads Params itself.
"""
from dataclasses import dataclass

from opendbc.car import structs

KEYS = ("TorqueInterceptorEnabled", "RadarInterceptorEnabled", "NoMRCC", "NoFSC", "ManualTransmission", "BlendedACC")


@dataclass(frozen=True)
class MazdaHardware:
  torque_interceptor: bool = False
  radar_interceptor: bool = False
  no_mrcc: bool = False
  no_fsc: bool = False
  manual_transmission: bool = False


def supported(cp):
  try:
    return bool(cp.brand == "mazda" and not cp.notCar and len(cp.safetyConfigs) == 1 and
                cp.safetyConfigs[0].safetyModel == structs.CarParams.SafetyModel.mazda)
  except (AttributeError, IndexError, TypeError):
    return False


def is_gen1(cp):
  from opendbc.car.mazda.values import MazdaFlags
  return not (int(cp.flags) & (MazdaFlags.GEN2 | MazdaFlags.GEN3))


def blended_acc_supported(cp):
  """Blended ACC applies to any Mazda where openpilot sends longitudinal commands over stock ACC."""
  return supported(cp) and bool(cp.openpilotLongitudinalControl)


def prepare(cp, hardware: MazdaHardware, *, alpha_long=False):
  """Apply the selected optional hardware to a freshly fingerprinted Mazda CarParams."""
  if not supported(cp):
    return cp
  from opendbc.car.mazda.values import MazdaFlags

  safety = cp.safetyConfigs[0]

  if hardware.manual_transmission:
    cp.flags |= int(MazdaFlags.MANUAL_TRANSMISSION)
    cp.transmissionType = structs.CarParams.TransmissionType.manual

  # The remaining options are GEN1 retrofits; GEN2/GEN3 always steer through the interceptor.
  if not is_gen1(cp):
    return cp

  if hardware.torque_interceptor:
    cp.flags |= int(MazdaFlags.TORQUE_INTERCEPTOR)
    safety.safetyParam |= int(MazdaFlags.TORQUE_INTERCEPTOR)
    cp.minSteerSpeed = 0.
    cp.steerAtStandstill = True
    cp.steerActuatorDelay = 0.335

  if hardware.radar_interceptor:
    cp.flags |= int(MazdaFlags.RADAR_INTERCEPTOR)
    safety.safetyParam |= int(MazdaFlags.RADAR_INTERCEPTOR)
    cp.alphaLongitudinalAvailable = alpha_long
    cp.openpilotLongitudinalControl = True
    cp.radarUnavailable = False
    cp.deprecated.startingState = True
    # The TI2 fork also used kp [1.3, 1.0, 0.7] @ [0, 5, 30] m/s; 7.0 sources kp from the longitudinal extension.
    cp.longitudinalTuning.kiBP = [0., 5., 20., 30.]
    cp.longitudinalTuning.kiV = [0.36, 0.23, 0.17, 0.1]

  if hardware.no_mrcc:  # no Mazda Radar Cruise Control: CRZ_CTRL is missing
    cp.flags |= int(MazdaFlags.NO_MRCC)
    safety.safetyParam |= int(MazdaFlags.NO_MRCC)

  if hardware.no_fsc:  # no Front Sensing Camera
    cp.flags |= int(MazdaFlags.NO_FSC)
    safety.safetyParam |= int(MazdaFlags.NO_FSC)

  return cp
