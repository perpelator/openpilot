from opendbc.can import CANPacker
from opendbc.car import gen_empty_fingerprint, structs
from opendbc.car.mazda.interface import CarInterface
from opendbc.car.mazda.values import CAR

GAP = structs.CarState.ButtonEvent.Type.gapAdjustCruise


def gap_events(settings):
  cp = CarInterface.get_params(CAR.MAZDA_3_2019, gen_empty_fingerprint(), [], False, False, False)
  ci = CarInterface(cp)
  packer = CANPacker('mazda_2019')
  events = []
  for tick, setting in enumerate(settings, 1):
    frame = packer.make_can_msg('CRUZE_STATE', 0, {'DISTANCE_SETTING': setting, 'CRZ_STATE': 2 if setting else 0})
    state = ci.update([(tick * 10_000_000, [frame])])
    events.extend((tick, bool(e.pressed)) for e in state.buttonEvents if e.type == GAP)
  return events


def test_each_distance_step_is_one_press_and_release():
  # Off -> on at 3 (no press), 3 -> 2 -> 2 (one press), 2 -> 1 (one press).
  assert gap_events([0, 3, 3, 2, 2, 2, 1, 1]) == [(4, True), (5, False), (7, True), (8, False)]


def test_cruise_turning_on_or_off_is_not_a_press():
  assert gap_events([0, 0, 4, 4, 0, 0, 2, 2]) == []
