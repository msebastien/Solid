"""Solid, the Qt6 + Kirigami frontend of the libsolid 3D model viewer.

This package imports no Qt: the modules that need it (``bootstrap``, ``application``,
``backend``) are imported explicitly, so that the toolkit-free logic (``preferences``, ``input``,
``shortcuts``) is unit-tested by an interpreter that has no PySide6.
"""

from __future__ import annotations
