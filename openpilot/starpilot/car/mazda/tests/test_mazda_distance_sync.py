from unittest.mock import patch

from opendbc.can import CANPacker
from opendbc.car import Bus, gen_empty_fingerprint, structs
from opendbc.car.mazda.interface import CarInterface
from opendbc.car.mazda.values import CAR
from openpilot.cereal import messaging
from openpilot.common.params import Params
from openpilot.selfdrive.selfdrived.events import Events
from openpilot.selfdrive.selfdrived.selfdrived import SelfdriveD
from openpilot.starpilot.car.toyota.gap_personality import enabled, observed_gap


def test_gen2_always_follows_the_car_distance_setting_and_gen1_does_not(tmp_path):
  params = Params(str(tmp_path))
  gen2 = CarInterface.get_params(CAR.MAZDA_3_2019, gen_empty_fingerprint(), [], False, False, False)
  gen1 = CarInterface.get_params(CAR.MAZDA_CX5_2022, gen_empty_fingerprint(), [], False, False, False)
  assert enabled(gen2, params)
  assert not enabled(gen1, params)


def test_car_distance_setting_drives_personality(tmp_path):
  cp = CarInterface.get_params(CAR.MAZDA_3_2019, gen_empty_fingerprint(), [], False, False, False)
  ci = CarInterface(cp)
  parser = ci.can_parsers[Bus.pt]
  ci.CS.update(ci.can_parsers)  # Arm the lazily subscribed messages as on the first Card cycle.
  packer = CANPacker('mazda_2019')
  cs = structs.CarState(canValid=True)
  cs.cruiseState.available = True
  now = 10_000_000_000
  sd = SelfdriveD.__new__(SelfdriveD)
  sd.params = Params(str(tmp_path))
  sd.events = Events()
  sd.personality = 1
  sd.toyota_dashboard_personality = None
  sm = messaging.SubMaster(['starpilotCarState'])
  sd.sm = sm

  # (car bars, expected gap, expected personality: 0 aggressive / 1 standard / 2 relaxed)
  for count, (bars, gap_expected, personality) in enumerate(((4, 3, 0), (3, 2, 1), (2, 2, 1), (1, 1, 2), (4, 3, 0))):
    stamp = now + count * 100_000_000
    parser.update([(stamp, [packer.make_can_msg('CRUZE_STATE', 0, {'DISTANCE_SETTING': bars, 'CRZ_STATE': 2})])])
    ci.CS.update(ci.can_parsers)
    gap = observed_gap(ci, cs)
    assert gap == gap_expected
    sample = messaging.new_message('starpilotCarState', valid=True, logMonoTime=stamp)
    sample.starpilotCarState.sourceCarStateMonoTime = stamp
    sample.starpilotCarState.toyotaDashGap = gap
    sm.update_msgs(stamp / 1e9, [sample.as_reader()])
    sd.aol_car_state_log_ns = stamp
    sd.events.clear()
    with patch('openpilot.selfdrive.selfdrived.selfdrived.time.monotonic_ns', return_value=stamp):
      sd.update_toyota_dash_personality()
    assert sd.personality == personality

  # Cruise off (0) or a stale message never changes the personality.
  parser.update([(stamp + 100_000_000, [packer.make_can_msg('CRUZE_STATE', 0, {'DISTANCE_SETTING': 0, 'CRZ_STATE': 0})])])
  ci.CS.update(ci.can_parsers)
  assert not observed_gap(ci, cs)
  parser.update([(stamp + 900_000_000, [])])
  ci.CS.distance_setting = 4
  assert not observed_gap(ci, cs)
