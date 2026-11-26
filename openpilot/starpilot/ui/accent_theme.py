"""Runtime accent theme (ported from the StarPilot-TI2 Mazda theme).

StarPilot's accent purple is shared across many widgets. Colors created with `themed()` are
registered here and recolored in place when the theme changes, so widgets holding a reference
pick up the new color on their next frame. Per-frame colors use `tint()`.

The Mazda theme replaces each purple with a neutral gray of the same peak brightness, so bright
accents become white and darker purple shades become matching grays.
"""
from openpilot.starpilot.ui.raylib import rl

MAZDA_THEME_PARAM = "MazdaTheme"

_mazda_theme = False
_registry: list[tuple[rl.Color, tuple[int, int, int]]] = []


def _resolve(stock: tuple[int, int, int]) -> tuple[int, int, int]:
  if not _mazda_theme:
    return stock
  peak = max(stock)
  return (peak, peak, peak)


def themed(r: int, g: int, b: int, a: int = 255) -> rl.Color:
  """Create a color that follows the active theme."""
  color = rl.Color(*_resolve((r, g, b)), a)
  _registry.append((color, (r, g, b)))
  return color


def tint(r: int, g: int, b: int) -> tuple[int, int, int]:
  """Theme an RGB tuple computed per frame."""
  return _resolve((r, g, b))


def mazda_theme_enabled() -> bool:
  return _mazda_theme


def set_mazda_theme(enabled: bool) -> None:
  global _mazda_theme
  enabled = bool(enabled)
  if enabled == _mazda_theme:
    return
  _mazda_theme = enabled
  for color, stock in _registry:
    color.r, color.g, color.b = _resolve(stock)
