from opendbc.can import CANPacker
from opendbc.car import Bus, gen_empty_fingerprint
from opendbc.car.mazda.interface import CarInterface
from opendbc.car.mazda.values import CAR, LKAS_LIMITS, TI_STATE

HEALTHY = {**{f"CPU_{i}_STATE": TI_STATE.RUN for i in range(4)}, **{f"CPU_{i}_VIOL": 0 for i in range(4)}}


def _interface():
  cp = CarInterface.get_params(CAR.MAZDA_3_2019, gen_empty_fingerprint(), [], False, False, False)
  ci = CarInterface(cp)
  ci.CS.update(ci.can_parsers)  # Arm the lazily subscribed messages as on the first Card cycle.
  return ci


def _drive(ci, packer, frames, values, start=0):
  """Feed TI_FEEDBACK at 100 Hz on the TI bus and return steerFaultTemporary after each frame."""
  faults = []
  for n in range(frames):
    stamp = 10_000_000_000 + (start + n) * 10_000_000
    ci.can_parsers[Bus.body].update([(stamp, [packer.make_can_msg('TI_FEEDBACK', 1, values)])])
    faults.append(ci.CS.update(ci.can_parsers).steerFaultTemporary)
  return faults


def test_healthy_ti_never_faults():
  ci, packer = _interface(), CANPacker('mazda_2019')
  assert not any(_drive(ci, packer, 300, HEALTHY))


def test_cpu_leaving_run_faults_after_debounce_and_recovers():
  ci, packer = _interface(), CANPacker('mazda_2019')
  _drive(ci, packer, 10, HEALTHY)
  faults = _drive(ci, packer, 100, {**HEALTHY, 'CPU_2_STATE': TI_STATE.DRIVER_OVER}, start=10)
  assert not any(faults[:LKAS_LIMITS.TI_FAULT_FRAMES])
  assert all(faults[LKAS_LIMITS.TI_FAULT_FRAMES:])
  assert not any(_drive(ci, packer, 5, HEALTHY, start=110))


def test_violation_faults_and_a_brief_glitch_does_not():
  ci, packer = _interface(), CANPacker('mazda_2019')
  _drive(ci, packer, 10, HEALTHY)
  assert not any(_drive(ci, packer, 20, {**HEALTHY, 'CPU_0_VIOL': 2}, start=10))
  assert not any(_drive(ci, packer, 10, HEALTHY, start=30))
  assert _drive(ci, packer, 80, {**HEALTHY, 'CPU_3_VIOL': 2}, start=40)[-1]
