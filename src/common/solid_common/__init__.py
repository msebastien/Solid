"""Toolkit-independent parts of the Solid frontends.

Nothing here imports GTK or Qt, so the GTK4 and the Qt6 frontends share the same preferences
files, the same file filters and the same user messages. Only libsolid is required.
"""

from __future__ import annotations

from .app_state import AppState, Scheduler
from .formats import FileFilter, build_file_filter
from .load_errors import describe_kind, describe_load_failure, kind_from_int
from .paths import config_dir, settings_file, state_dir, state_file
from .portal_paths import host_path
from .settings_store import (
    Loaded,
    UiState,
    load_default_settings,
    load_settings,
    load_ui_state,
    save_settings,
    save_ui_state,
)

__all__ = [
    "AppState",
    "FileFilter",
    "Loaded",
    "Scheduler",
    "UiState",
    "build_file_filter",
    "config_dir",
    "describe_kind",
    "describe_load_failure",
    "host_path",
    "kind_from_int",
    "load_default_settings",
    "load_settings",
    "load_ui_state",
    "save_settings",
    "save_ui_state",
    "settings_file",
    "state_dir",
    "state_file",
]
