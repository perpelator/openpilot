"""Use the factory gap as StarPilot's personality on Toyota SecOC long and Mazda GEN2/GEN3."""

from opendbc.car import Bus
from opendbc.car.toyota.values import CAR, DBC, ToyotaFlags
from openpilot.starpilot.saved_source import read_saved

KEY = "ToyotaDashDistanceSync"
CARS = frozenset(car for car in CAR if car.config.flags & ToyotaFlags.SECOC and DBC[car][Bus.pt] == "toyota_secoc_pt_generated")
MAX_GAP_AGE_NS = 300_000_000


def supported(cp):
  return bool(cp is not None and cp.brand == 'toyota' and cp.carFingerprint in CARS and cp.flags & ToyotaFlags.SECOC and
              cp.pcmCruise and cp.openpilotLongitudinalControl and not (cp.notCar or cp.passive or cp.dashcamOnly))


def mazda_supported(cp):
  """GEN2/GEN3 have no distance button on CAN, so the car's distance setting always drives the personality."""
  from opendbc.car.mazda.values import MazdaFlags
  return bool(cp is not None and cp.brand == 'mazda' and int(cp.flags) & (MazdaFlags.GEN2 | MazdaFlags.GEN3) and
              cp.openpilotLongitudinalControl and not (cp.notCar or cp.passive or cp.dashcamOnly))


def enabled(cp, params):
  return mazda_supported(cp) or (supported(cp) and read_saved(params, KEY, 8) == (b"1", True))


# Mazda DISTANCE_SETTING (4 close .. 1 far, 0 while ACC is off) onto the shared 1 far / 2 medium / 3 close gap.
MAZDA_GAP = {4: 3, 3: 2, 2: 2, 1: 1}


def observed_gap(ci, cs):
  if not (cs.canValid and not cs.canTimeout and cs.cruiseState.available and not cs.accFaulted):
    return 0
  if ci.CP.brand == 'mazda':
    from opendbc.car.mazda.values import MazdaFlags
    parser = ci.can_parsers[Bus.pt if ci.CP.flags & MazdaFlags.GEN2 else Bus.body]
    stamp = parser.ts_nanos["CRUZE_STATE"]["DISTANCE_SETTING"]
    gap = MAZDA_GAP.get(ci.CS.distance_setting, 0)
    return gap if gap and 0 < stamp and 0 <= parser._last_update_nanos - stamp <= MAX_GAP_AGE_NS else 0
  parser = ci.can_parsers[Bus.pt]
  stamp = parser.ts_nanos["PCM_CRUISE_2"]["PCM_FOLLOW_DISTANCE"]
  value = ci.CS.pcm_follow_distance
  return int(value) if value in (1, 2, 3) and 0 < stamp and 0 <= parser._last_update_nanos - stamp <= MAX_GAP_AGE_NS else 0


def admitted_personality(sm, car_state_ns, now_ns):
  if not (0 < car_state_ns <= now_ns <= car_state_ns + MAX_GAP_AGE_NS and sm.valid['starpilotCarState']):
    return None
  companion = sm['starpilotCarState']
  if (companion.sourceCarStateMonoTime == car_state_ns == sm.logMonoTime['starpilotCarState'] and
      companion.toyotaDashGap in (1, 2, 3)):
    return 3 - int(companion.toyotaDashGap)
  return None
