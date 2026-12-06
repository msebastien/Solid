"""Build-time configuration.

This copy holds the defaults used when the package runs straight from the source tree (type
checking, unit tests). The build stages a generated ``_config.py`` (from ``_config.py.in``) over
it. Keep the names and types of both files identical.
"""

from __future__ import annotations

APP_ID = "io.github.msebastien.Solid"
"""Reverse-DNS application identifier (GApplication, desktop file, icon, D-Bus name)."""

RESOURCE_PREFIX = "/" + APP_ID.replace(".", "/")
"""Base path of the application resources inside the GResource bundle."""

VERSION = "0.1.0"
"""Application version."""

RESOURCE_FILE: str | None = None
"""Compiled GResource bundle, or ``None`` to use the source tree (``data/``) directly."""

LOCALE_DIR: str | None = None
"""Directory holding ``<language>/LC_MESSAGES/solid.mo``, or ``None`` for the system default."""

DEFAULT_SETTINGS_FILE: str | None = None
"""``default-settings.json`` of the application data, or ``None`` for the defaults of the code."""

GETTEXT_DOMAIN = "solid"
"""Name of the message catalog."""
