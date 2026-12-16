import json
from pathlib import Path
import tempfile
from types import SimpleNamespace
from typing import Any, cast
import unittest
from unittest.mock import Mock, patch

from openpilot.starpilot.models.catalog import BY_ID, DEFAULT_SMALL
from openpilot.starpilot.ui.models_state import model_display_text
from openpilot.selfdrive.ui.lib.driving_model import (
  DEFAULT_DRIVING_MODEL_NAME,
  active_driving_model_name,
  format_driving_model_label,
)


class _DummyLabel:
  def __init__(self, font_size: int):
    self.font_size = font_size
    self.text = ""
    self.pos = (0.0, 0.0)
    self.max_width: int | None = None
    self.rendered = False

  @property
  def text_width(self) -> float:
    return len(self.text) * self.font_size * 0.5

  def set_text(self, text: str):
    self.text = text

  def set_position(self, x: float, y: float):
    self.pos = (x, y)

  def set_max_width(self, max_width: int | None):
    self.max_width = max_width

  def render(self):
    self.rendered = True


class TestHomeModelLabel(unittest.TestCase):
  def test_default_name_synced_with_model_catalog(self):
    self.assertEqual(DEFAULT_DRIVING_MODEL_NAME, BY_ID[DEFAULT_SMALL].name)
    self.assertEqual(format_driving_model_label(), f"Driving model: {BY_ID[DEFAULT_SMALL].name}")

  def test_active_driving_model_name_reads_preferences_and_falls_back(self):
    small_alt = next(
      entry for entry in BY_ID.values()
      if entry.model_id not in (DEFAULT_SMALL, "bundled-current") and not entry.uses_external_gpu
    )
    big_alt = next(entry for entry in BY_ID.values() if entry.uses_external_gpu)

    with tempfile.TemporaryDirectory() as tmp:
      root = Path(tmp)
      self.assertEqual(active_driving_model_name(chestnut_available=False, root=root), DEFAULT_DRIVING_MODEL_NAME)

      (root / "preferences.json").write_text(json.dumps({"small": small_alt.model_id, "big": big_alt.model_id}))
      self.assertEqual(active_driving_model_name(chestnut_available=False, root=root), model_display_text(small_alt.name))
      self.assertEqual(active_driving_model_name(chestnut_available=True, root=root), model_display_text(big_alt.name))

    with patch("openpilot.selfdrive.ui.lib.driving_model.requested_runtime_id", side_effect=OSError("unavailable")):
      self.assertEqual(active_driving_model_name(chestnut_available=False), DEFAULT_DRIVING_MODEL_NAME)

  def test_mici_home_renders_driving_model_without_overlap(self):
    from openpilot.starpilot.ui.raylib import rl
    from openpilot.selfdrive.ui.mici.layouts import home as mici_home

    for version_text, rect_x in (
      (("7.1.2", "bder/main", "45da9f8", "Dec 15"), 0),
      (("7.1.2", "bder/main", "45da9f8", "Dec 15"), 536),
      (("7.1.2", "release-mici", "45da9f8", "Dec 15"), 536),
      (None, 536),
    ):
      with self.subTest(version_text=version_text, rect_x=rect_x):
        layout = cast(Any, mici_home.MiciHomeLayout.__new__(mici_home.MiciHomeLayout))
        layout._rect = rl.Rectangle(rect_x, 0, 536, 240)
        layout._version_text = version_text
        layout._model_text = format_driving_model_label(DEFAULT_DRIVING_MODEL_NAME)
        layout._openpilot_label = _DummyLabel(96)
        layout._version_label = _DummyLabel(36)
        layout._date_label = _DummyLabel(36)
        layout._branch_label = _DummyLabel(36)
        layout._version_commit_label = _DummyLabel(36)
        layout._model_label = _DummyLabel(mici_home.MODEL_LABEL_FONT_SIZE)
        for icon_name in (
          "_experimental_icon", "_usb_icon", "_chestnut_icon", "_chestnut_loading_icon",
          "_chestnut_failed_icon", "_mic_icon", "_body_icon",
        ):
          setattr(layout, icon_name, Mock())
        layout._status_bar_layout = Mock()
        layout._alerts_pill = Mock(rect=rl.Rectangle(0, 0, 104, 52))

        fake_ui_state = SimpleNamespace(
          usb_connected=False,
          usb_unknown=False,
          chestnut_state=mici_home.ChestnutState.DISCONNECTED,
          experimental_mode=False,
          recording_audio=False,
          is_body=False,
        )
        with patch.object(mici_home, "ui_state", fake_ui_state), \
             patch.object(mici_home.gui_app, "_width", 536), \
             patch.object(mici_home.rl, "get_time", return_value=0.0):
          layout._render(layout._rect)

        self.assertTrue(layout._model_label.rendered)
        self.assertEqual(layout._model_label.text, f"Driving model: {DEFAULT_DRIVING_MODEL_NAME}")
        model_x, model_y = layout._model_label.pos
        assert layout._model_label.max_width is not None
        self.assertGreater(layout._model_label.max_width, 300)
        self.assertLessEqual(model_x + layout._model_label.max_width, rect_x + 536 - mici_home.HOME_PADDING)
        # Stays well above the bottom alerts pill (y=188) and status bar (y=192)
        self.assertLess(model_y + mici_home.MODEL_LABEL_FONT_SIZE, 188)
        if version_text is not None and version_text[1] not in mici_home.RELEASE_BRANCHES:
          commit_right = layout._version_commit_label.pos[0] + layout._version_commit_label.text_width
          self.assertGreaterEqual(model_x, commit_right + 20)

  def test_large_home_renders_driving_model_footer(self):
    from openpilot.starpilot.ui.raylib import rl
    from openpilot.selfdrive.ui.layouts import home as big_home

    layout = big_home.HomeLayout.__new__(big_home.HomeLayout)
    layout._rect = rl.Rectangle(300, 0, 1860, 1080)
    layout.last_refresh = 0
    layout.update_available = False
    layout.alert_count = 0
    layout.current_state = big_home.HomeLayoutState.HOME
    layout._version_text = "StarPilot 7.1.2"
    layout._model_text = ""
    layout.update_notif_rect = rl.Rectangle(0, 0, 200, 70)
    layout.alert_notif_rect = rl.Rectangle(0, 0, 220, 70)
    layout.params = Mock(get=Mock(return_value="7.1.2"))
    layout.update_alert = Mock(refresh=Mock(return_value=False))
    layout.offroad_alert = Mock(refresh=Mock(return_value=0))
    layout._prev_update_available = False
    layout._prev_alerts_present = False
    layout._prime_widget = Mock()
    layout._exp_mode_button = Mock()
    layout._setup_widget = Mock()

    with patch.object(big_home, "active_driving_model_name", return_value=DEFAULT_DRIVING_MODEL_NAME):
      layout._update_state()

    self.assertEqual(layout._model_text, f"Driving model: {DEFAULT_DRIVING_MODEL_NAME}")
    self.assertEqual(layout.model_label_rect.height, big_home.MODEL_LABEL_HEIGHT)
    self.assertGreater(layout.model_label_rect.y, layout.content_rect.y + layout.content_rect.height)
    self.assertLessEqual(layout.model_label_rect.y + layout.model_label_rect.height, 1080 - big_home.CONTENT_MARGIN)

    with patch.object(big_home, "gui_label") as draw_label, patch.object(layout, "_render_notifs", return_value=0.0):
      layout._render(layout._rect)

    draw_label.assert_any_call(
      layout.model_label_rect,
      f"Driving model: {DEFAULT_DRIVING_MODEL_NAME}",
      big_home.MODEL_LABEL_FONT_SIZE,
      big_home.MODEL_LABEL_COLOR,
      alignment=big_home.TextAlignment.RIGHT,
    )


if __name__ == "__main__":
  unittest.main()
