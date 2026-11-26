from dataclasses import dataclass
from types import SimpleNamespace

from opendbc.car import gen_empty_fingerprint
from opendbc.car.mazda.interface import CarInterface
from opendbc.car.mazda.values import CAR
from openpilot.starpilot.ui import mazda_hardware_feature
from openpilot.starpilot.ui.mazda_hardware_feature import FEATURE_KEYS, MazdaHardwareFeature


@dataclass(frozen=True)
class Row:
  key: str
  available: bool
  capability: object = None


class Owner:
  def __init__(self, cp, values=None, parked=True):
    self.cp, self.values, self.parked, self.params = cp, dict(values or {}), parked, object()

  def vehicle_params(self):
    return self.cp

  def authority(self, name):
    return self.parked

  def _bool_row(self, key, label, allowed, reason=""):
    return Row(key, allowed)

  def _readable(self, key):
    return True

  def _value(self, key):
    return (self.values.get(key, "0"), None, True)


def cp_for(model):
  return CarInterface.get_params(model, gen_empty_fingerprint(), [], False, False, False)


def keys(feature):
  return [row.key for row in feature.rows(True)]


def test_gen2_rows_hide_gen1_retrofits():
  rows = keys(MazdaHardwareFeature(Owner(cp_for(CAR.MAZDA_3_2019))))
  assert rows == ["ManualTransmission", "BlendedACC"]


def test_gen1_rows_offer_interceptors_and_blended_only_with_ri():
  cp = cp_for(CAR.MAZDA_CX5)
  assert keys(MazdaHardwareFeature(Owner(cp))) == ["TorqueInterceptorEnabled", "RadarInterceptorEnabled", "NoMRCC", "NoFSC",
                                                    "ManualTransmission"]
  assert "BlendedACC" in keys(MazdaHardwareFeature(Owner(cp, {"RadarInterceptorEnabled": "1"})))


def test_non_mazda_has_no_rows():
  cp = SimpleNamespace(brand="toyota", notCar=False, safetyConfigs=[])
  assert MazdaHardwareFeature(Owner(cp)).rows(True) == []


def test_rows_locked_when_not_parked():
  rows = MazdaHardwareFeature(Owner(cp_for(CAR.MAZDA_3_2019), parked=False)).rows(False)
  assert rows and not any(row.available for row in rows)


def test_apply_rejects_rows_not_offered(monkeypatch):
  owner = Owner(cp_for(CAR.MAZDA_3_2019))
  feature = MazdaHardwareFeature(owner)
  commits = []
  monkeypatch.setattr(mazda_hardware_feature, "commit_exact",
                      lambda params, **kw: commits.append(kw) or SimpleNamespace(committed=True, verified=True))
  capability = feature.capability()
  request = SimpleNamespace(key="TorqueInterceptorEnabled", value="On", capability=capability, expected=None)
  assert not feature.apply(request)  # GEN1-only option on a GEN2 car
  assert feature.apply(replace_ns(request, key="BlendedACC", value="Off"))
  assert commits[-1]["key"] == "BlendedACC" and commits[-1]["raw"] == b"0"
  assert not feature.apply(replace_ns(request, key="BlendedACC", capability=("other", "x")))


def test_feature_keys_cover_registry():
  assert FEATURE_KEYS == {"TorqueInterceptorEnabled", "RadarInterceptorEnabled", "NoMRCC", "NoFSC",
                          "ManualTransmission", "BlendedACC"}


def replace_ns(ns, **kw):
  return SimpleNamespace(**{**vars(ns), **kw})



def test_mazda_theme_is_an_appearance_row_on_any_car(tmp_path):
  from openpilot.common.params import Params
  from openpilot.starpilot.ui.appearance_owner import AppearanceOwner
  from openpilot.starpilot.ui.presentation import Profile

  params = Params(str(tmp_path))
  owner = AppearanceOwner(params, lambda: True)
  for profile in (Profile.COMPACT, Profile.LARGE):
    row = next(row for row in owner.snapshot(profile).rows if row.key == "MazdaTheme")
    assert row.value == "Off" and row.available and row.default_value == "Off"
  assert owner.apply(SimpleNamespace(key="MazdaTheme", value="On", expected=row.source))
  assert params.get_bool("MazdaTheme")
  assert next(r for r in owner.snapshot(Profile.LARGE).rows if r.key == "MazdaTheme").value == "On"
