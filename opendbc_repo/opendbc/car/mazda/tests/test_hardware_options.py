import pytest

from opendbc.car import gen_empty_fingerprint, structs
from opendbc.car.mazda.hardware_options import MazdaHardware, prepare
from opendbc.car.mazda.interface import CarInterface
from opendbc.car.mazda.values import CAR, GEN1, GEN2, GEN3, MazdaFlags


def params(model):
  return CarInterface.get_params(model, gen_empty_fingerprint(), [], False, False, False)


@pytest.mark.parametrize("model", sorted(GEN1))
def test_stock_gen1_keeps_zero_safety_param(model):
  # 7.0's stock AOL path requires safetyParam == 0 and flags == GEN1 on unmodified GEN1 cars.
  cp = prepare(params(model), MazdaHardware())
  assert cp.safetyConfigs[0].safetyParam == 0
  assert int(cp.flags) == int(MazdaFlags.GEN1)


@pytest.mark.parametrize("model", sorted(GEN2 | GEN3))
def test_gen2_gen3_safety_param_carries_generation(model):
  cp = prepare(params(model), MazdaHardware())
  expected = MazdaFlags.GEN2 if model in GEN2 else MazdaFlags.GEN3
  assert cp.safetyConfigs[0].safetyParam == int(expected)
  assert cp.steerAtStandstill
  assert cp.minSteerSpeed == 0.


def test_gen1_torque_interceptor():
  cp = prepare(params(CAR.MAZDA_3), MazdaHardware(torque_interceptor=True))
  assert cp.flags & MazdaFlags.TORQUE_INTERCEPTOR
  assert cp.safetyConfigs[0].safetyParam == int(MazdaFlags.TORQUE_INTERCEPTOR)
  assert cp.minSteerSpeed == 0. and cp.steerAtStandstill


def test_gen1_radar_interceptor_enables_openpilot_long():
  cp = prepare(params(CAR.MAZDA_CX5), MazdaHardware(radar_interceptor=True, no_mrcc=True))
  assert cp.openpilotLongitudinalControl and not cp.radarUnavailable
  assert cp.safetyConfigs[0].safetyParam == int(MazdaFlags.RADAR_INTERCEPTOR | MazdaFlags.NO_MRCC)


def test_gen1_options_ignored_on_gen2():
  cp = prepare(params(CAR.MAZDA_3_2019), MazdaHardware(torque_interceptor=True, radar_interceptor=True, no_mrcc=True, no_fsc=True))
  assert cp.safetyConfigs[0].safetyParam == int(MazdaFlags.GEN2)
  assert not cp.flags & (MazdaFlags.TORQUE_INTERCEPTOR | MazdaFlags.RADAR_INTERCEPTOR)


def test_manual_transmission():
  cp = prepare(params(CAR.MAZDA_3_2019), MazdaHardware(manual_transmission=True))
  assert cp.transmissionType == structs.CarParams.TransmissionType.manual
  assert cp.flags & MazdaFlags.MANUAL_TRANSMISSION


def test_2023_mazda3_is_gen2_with_openpilot_long():
  cp = params(CAR.MAZDA_3_2019)
  assert not cp.dashcamOnly
  assert cp.openpilotLongitudinalControl
  assert cp.flags & MazdaFlags.GEN2


@pytest.mark.parametrize("model", sorted(GEN2 | GEN3))
def test_gen2_gen3_interface_builds_and_updates(model):
  # CarState/CarController must construct and run one cycle on an empty CAN stream.
  cp = prepare(params(model), MazdaHardware())
  ci = CarInterface(cp)
  ci.update([(100_000_000, [])])
  cc = structs.CarControl().as_reader()
  ci.apply(cc, 100_000_000)
