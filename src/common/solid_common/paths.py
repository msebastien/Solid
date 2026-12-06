"""Locations of the files that Solid keeps between two sessions (XDG base directories).

The configuration and state directories are ``$XDG_CONFIG_HOME/<APP_ID>`` and
``$XDG_STATE_HOME/<APP_ID>``, named after the application ID of the build.
"""

from __future__ import annotations

import os
from pathlib import Path

from ._config import APP_ID

APP_DIRECTORY = APP_ID
"""Name of the per-application directory (the application ID), shared by the GTK and the Qt
frontends."""


def _xdg(variable: str, fallback: str) -> Path:
    """Resolve an XDG base directory.

    Args:
        variable: Name of the environment variable, e.g. ``XDG_CONFIG_HOME``.
        fallback: Path relative to the home directory, used when the variable is unset, empty or
            relative (the specification requires absolute paths).

    Returns:
        The base directory (not created).
    """
    value = os.environ.get(variable, "")
    if value and os.path.isabs(value):
        return Path(value)
    return Path.home() / fallback


def config_dir() -> Path:
    """Return the directory of the user preferences (not created)."""
    return _xdg("XDG_CONFIG_HOME", ".config") / APP_DIRECTORY


def state_dir() -> Path:
    """Return the directory of the window state and other session data (not created)."""
    return _xdg("XDG_STATE_HOME", ".local/state") / APP_DIRECTORY


def settings_file() -> Path:
    """Return the file holding the ``ViewerSettings`` JSON."""
    return config_dir() / "settings.json"


def state_file() -> Path:
    """Return the file holding the ``UiState`` JSON."""
    return state_dir() / "state.json"
