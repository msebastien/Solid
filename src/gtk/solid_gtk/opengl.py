"""Keep GTK on desktop OpenGL, which the 3D view needs.

Every ``Gdk.GLContext`` shares with the GL context of the display. Since GTK 4.14 that context is
OpenGL ES, and NVIDIA refuses to create a desktop OpenGL context that shares with it, so the
``Gtk.GLArea`` of the 3D view gets no context (Mesa accepts the share). GTK has no public API to
choose the API of the display context, so OpenGL ES is disabled for the whole process with
``GDK_DISABLE=gles-api``.

GTK reads the variable when it initializes, which PyGObject does as soon as ``Gtk`` is imported.
GTK does not guarantee that its environment variables stay stable: the window tests check the API
of the display context and would catch a change. Child processes inherit the variable.

This module imports no ``gi``, so that it can run first.
"""

from __future__ import annotations

import os
import re
import sys
from collections.abc import MutableMapping

_FEATURE = "gles-api"


def merged_gdk_disable(value: str | None) -> str:
    """Return a ``GDK_DISABLE`` value that also disables OpenGL ES.

    Args:
        value: The current value of the variable, if it is set.

    Returns:
        The value with ``gles-api`` added. It is returned unchanged if it already names
        ``gles-api``, or if it contains ``all``, which inverts the list: adding a feature there
        would enable it.
    """
    # GDK's separators. Empty tokens are dropped, because GDK warns about them.
    tokens = [token for token in re.split(r"[:;, \t]", value or "") if token]
    names = {token.lower() for token in tokens}
    if value is not None and ("all" in names or _FEATURE in names):
        return value
    return ":".join([*tokens, _FEATURE])


def disable_opengl_es(environ: MutableMapping[str, str] = os.environ) -> None:
    """Disable OpenGL ES in GTK. Must be called before ``Gtk`` is imported.

    Writing ``os.environ`` is not thread safe: call it before any thread exists.

    Args:
        environ: The environment to change.

    Raises:
        RuntimeError: If ``Gtk`` is already imported, so the variable would be ignored.
    """
    if "gi.repository.Gtk" in sys.modules:
        raise RuntimeError("OpenGL ES must be disabled before Gtk is imported")
    environ["GDK_DISABLE"] = merged_gdk_disable(environ.get("GDK_DISABLE"))
