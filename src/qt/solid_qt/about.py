"""Texts of the About page, free of Qt.

The same facts as the About dialog of the GTK frontend (``solid_gtk/application.py``): the debug
information lists the libraries libsolid runs on, as ``libsolid.Runtime.library_info()`` and
``libsolid.Runtime.failed_plugins()`` report them. It is not translated, so that it can be pasted
in a bug report whatever the language.
"""

from __future__ import annotations

from collections.abc import Sequence
from typing import Protocol

DEVELOPER = "Sébastien M."
COPYRIGHT = "© 2026 Sébastien M."
WEBSITE = "https://github.com/msebastien/Solid"
ISSUES = "https://github.com/msebastien/Solid/issues"
LICENSE_NAME = "MIT License"
LICENSE_SPDX = "MIT"
LICENSE_TEXT = """MIT License

Copyright (c) 2026 Sébastien M.

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
"""


class LibraryInfo(Protocol):
    """The part of ``libsolid.LibraryInfo`` that the debug information reads."""

    @property
    def solid_version(self) -> str:
        """Version of libsolid."""

    @property
    def f3d_version(self) -> str:
        """Version of libf3d."""

    @property
    def vtk_version(self) -> str:
        """Version of VTK."""

    @property
    def plugins(self) -> Sequence[str]:
        """Names of the loaded f3d plugins."""


def debug_info(info: LibraryInfo, failed_plugins: Sequence[str]) -> str:
    """Return the debug information shown in the About page.

    Args:
        info: What the engine reports about the libraries.
        failed_plugins: Names of the plugins that could not be loaded.

    Returns:
        Five lines: libsolid, f3d and VTK versions, loaded and failed plugins.
    """
    return (
        f"libsolid {info.solid_version}\nf3d {info.f3d_version}\nVTK {info.vtk_version}\n"
        f"Plugins: {', '.join(info.plugins) or 'none'}\n"
        f"Failed plugins: {', '.join(failed_plugins) or 'none'}"
    )
