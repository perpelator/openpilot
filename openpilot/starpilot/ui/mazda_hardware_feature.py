"""Saved next-drive Mazda hardware options (MoreTore Torque/Radar Interceptor and related retrofits)."""
import hashlib
from dataclasses import replace

from opendbc.car.mazda.hardware_options import KEYS, blended_acc_supported, is_gen1, supported
from openpilot.starpilot.saved_document import commit_exact

NEXT_DRIVE = " Applies after the next startup."
GEN1_ROWS = (
  ("TorqueInterceptorEnabled", "Torque Interceptor",
   "A Torque Interceptor is installed: steer at all speeds and read driver torque from the interceptor." + NEXT_DRIVE),
  ("RadarInterceptorEnabled", "Radar Interceptor",
   "A Radar Interceptor is installed: openpilot controls acceleration and braking." + NEXT_DRIVE),
  ("NoMRCC", "No Mazda Radar Cruise Control", "This car has no MRCC; read cruise state from the pedal message." + NEXT_DRIVE),
  ("NoFSC", "No Front Sensing Camera", "This car has no front sensing camera." + NEXT_DRIVE),
)
COMMON_ROWS = (
  ("ManualTransmission", "Manual Transmission", "This car has a manual transmission." + NEXT_DRIVE),
)
BLENDED_ROW = ("BlendedACC", "Blended ACC",
               "Stock ACC drives normally and openpilot takes over when Experimental Mode is active." + NEXT_DRIVE)
THEME_ROW = ("MazdaTheme", "Mazda Theme", "Replace StarPilot's purple accents with Mazda gray and white.")
FEATURE_KEYS = frozenset((*KEYS, THEME_ROW[0]))


class MazdaHardwareFeature:
  def __init__(self, owner):
    self.owner = owner

  def capability(self):
    cp = self.owner.vehicle_params()
    if not supported(cp):
      return None
    reader = cp.as_reader() if hasattr(cp, "as_reader") else cp
    return (str(cp.carFingerprint), hashlib.sha256(reader.as_builder().to_bytes()).hexdigest())

  def _specs(self):
    cp = self.owner.vehicle_params()
    specs = list(GEN1_ROWS) if is_gen1(cp) else []
    specs.extend(COMMON_ROWS)
    # RI turns on openpilot longitudinal at startup, so offer Blended ACC whenever RI is selected too.
    ri_selected = self.owner._value("RadarInterceptorEnabled")[0] == "1"
    if blended_acc_supported(cp) or (is_gen1(cp) and ri_selected):
      specs.append(BLENDED_ROW)
    specs.append(THEME_ROW)
    return specs

  def rows(self, parked):
    capability = self.capability()
    if capability is None:
      return []
    allowed = parked and self.owner.authority("parked_preferences")
    rows = []
    for key, title, reason in self._specs():
      row = self.owner._bool_row(key, title, allowed, reason)
      rows.append(replace(row, capability=capability, available=row.available and self.owner._readable(key)))
    return rows

  def apply(self, request):
    capability = self.capability()
    if (capability is None or request.capability != capability or request.value not in ("Off", "On") or
        request.key not in {key for key, _, _ in self._specs()}):
      return False

    def authorized():
      return self.owner.authority("parked_preferences") and self.capability() == capability
    result = commit_exact(self.owner.params, key=request.key, max_bytes=8, expected=request.expected,
                          raw=b"1" if request.value == "On" else b"0", authorized=authorized, temp_prefix=".mazda-hw-")
    return result.committed and result.verified
