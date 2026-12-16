from pathlib import Path
from unittest.mock import Mock, patch

from openpilot.common.basedir import BASEDIR
from openpilot.starpilot.ui import nightfall
from openpilot.starpilot.ui.accent_theme import set_mazda_theme
from openpilot.starpilot.ui.home import validate_home_asset


def rgb(color):
  return color.r, color.g, color.b


def test_mazda_theme_turns_home_accents_white_and_restores_purple():
  try:
    set_mazda_theme(True)
    assert rgb(nightfall.LILAC) == (255, 255, 255)
    assert all(c.r == c.g == c.b for c in (nightfall.INK, nightfall.MUTED, nightfall.LINE, nightfall.PANEL,
                                           nightfall.PANEL_PRIMARY, nightfall.BORDER_PRIMARY))
    assert rgb(nightfall.TEAL) == (117, 225, 204)  # status colors are not accents
  finally:
    set_mazda_theme(False)
  assert rgb(nightfall.LILAC) == (201, 174, 255)


def test_mazda_theme_swaps_the_eclipse_for_the_reviewed_mazda3_artwork():
  assert validate_home_asset(Path(BASEDIR) / "openpilot/selfdrive/assets", nightfall.MAZDA_HERO)
  view = Mock()
  try:
    set_mazda_theme(True)
    with patch.object(nightfall, "_asset") as asset:
      nightfall._eclipse(view)
    (args, _), = [(c.args, c.kwargs) for c in asset.call_args_list]
    assert args[1] == nightfall.MAZDA_HERO
    x, y, w, h = args[2:6]
    journal = nightfall._rect(nightfall.Action.OPEN_JOURNAL)
    assert x + w <= 2076 and y + h < journal.y  # right-aligned with the cards and clear of the journal card
  finally:
    set_mazda_theme(False)
