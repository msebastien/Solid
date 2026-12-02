"""Process preparation shared by the entry point and the tests.

Translations are bound and the GResource bundle is registered **before** any module that loads
a ``.ui`` template is imported: ``Gtk.Template(resource_path=...)`` is resolved when its class
is defined.
"""

from __future__ import annotations

import gi

gi.require_version("Gtk", "4.0")
gi.require_version("Gdk", "4.0")
gi.require_version("Adw", "1")

from gi.repository import Gio  # noqa: E402

from . import i18n  # noqa: E402
from ._config import RESOURCE_FILE  # noqa: E402

_prepared = False


def prepare() -> None:
    """Bind the translation domain and register the resources. Idempotent.

    Raises:
        RuntimeError: If the package was not built (no resource bundle).
    """
    global _prepared
    if _prepared:
        return
    if RESOURCE_FILE is None:
        raise RuntimeError("Solid is not built: start it with the launcher of the build tree.")
    i18n.setup()
    Gio.Resource.load(RESOURCE_FILE)._register()
    _prepared = True
