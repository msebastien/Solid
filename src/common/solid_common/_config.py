"""Build-time configuration.

This copy holds the defaults used when the package runs straight from the source tree (type
checking, unit tests). The build stages a generated ``_config.py`` (from ``_config.py.in``) over
it. Keep the names and types of both files identical.
"""

from __future__ import annotations

APP_ID = "io.github.msebastien.Solid"
"""Reverse-DNS application identifier (names of the configuration and state directories)."""
