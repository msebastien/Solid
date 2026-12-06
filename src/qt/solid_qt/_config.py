"""Build-time configuration.

This copy holds the defaults used when the package runs straight from the source tree (type
checking, unit tests). The build stages a generated ``_config.py`` (from ``_config.py.in``) over
it. Keep the names and types of both files identical.
"""

from __future__ import annotations

APP_ID = "io.github.msebastien.Solid"
"""Reverse-DNS application identifier (desktop file, icon, single-instance socket)."""

VERSION = "0.1.0"
"""Application version."""

QML_DIR: str | None = None
"""Directory holding ``Main.qml`` and the other QML files, or ``None`` outside a build."""

QML_IMPORT_PATHS: tuple[str, ...] = ()
"""Directories added to the QML import path: the one of the ``Solid.Viewer`` plugin (an install adds
the one of the QML files too)."""

LOCALE_DIR: str | None = None
"""Directory holding ``<language>/LC_MESSAGES/solid.mo``, or ``None`` for the system default."""

ICON_FILE: str | None = None
"""The application icon (SVG), or ``None`` to rely on the icon theme."""

DEFAULT_SETTINGS_FILE: str | None = None
"""``default-settings.json`` of the application data, or ``None`` for the defaults of the code."""

GETTEXT_DOMAIN = "solid"
"""Name of the message catalog."""
