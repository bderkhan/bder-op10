from pathlib import Path

from openpilot.selfdrive.modeld.helpers import chestnut_present
from openpilot.starpilot.models.catalog import BY_ID, DEFAULT_SMALL, model_entries
from openpilot.starpilot.models.manager import ROOT, requested_runtime_id
from openpilot.starpilot.ui.models_state import model_display_text

DEFAULT_DRIVING_MODEL_NAME = model_display_text(BY_ID[DEFAULT_SMALL].name)


def active_driving_model_name(*, chestnut_available: bool | None = None, root: Path = ROOT) -> str:
  """Return the friendly display name of the currently active driving model."""
  try:
    use_big = chestnut_present() if chestnut_available is None else chestnut_available
    model_id = requested_runtime_id(use_big, root=root)
    entry = model_entries(root).get(model_id)
    if entry is not None and entry.name:
      return model_display_text(entry.name)
    if model_id:
      return model_display_text(model_id)
  except Exception:
    pass
  return DEFAULT_DRIVING_MODEL_NAME


def format_driving_model_label(model_name: str | None = None) -> str:
  name = model_name.strip() if isinstance(model_name, str) and model_name.strip() else DEFAULT_DRIVING_MODEL_NAME
  return f"Driving model: {name}"
