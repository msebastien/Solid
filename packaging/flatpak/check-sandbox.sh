#!/bin/sh
# Runs inside the installed application, to check that its libraries are all there:
#
#   flatpak run --command=sh io.github.msebastien.Solid.Qt "$PWD/packaging/flatpak/check-sandbox.sh"
#
# It runs on the Platform and not on the SDK (which has more libraries than a user's system), with
# what the launcher sets: the lines of the launcher before its `exec`. Then it imports what the
# application imports and asks libsolid for its formats, which loads libf3d, VTK and every plugin.
# `solid --help` proves nothing: the Qt frontend answers it before it imports anything. The toolkit
# of the frontend (PySide6 or GTK and libadwaita) is imported too. No display or GPU is needed.
# The application can read this file because it may read the host (host:ro).
set -eu

# The loader of a Flatpak application searches /app/lib and not /app/lib64: a library that lands
# there is built, then missing when the application runs.
if [ -e /app/lib64 ]; then
    echo "error: /app/lib64 exists: some module installed its libraries there instead of /app/lib" >&2
    find /app/lib64 -maxdepth 1 | head -n 20 >&2
    exit 1
fi

launcher=${1:-/app/bin/solid}
# shellcheck disable=SC2016 # `$d` is the sed command "delete to the end of the file"
eval "$(sed '/^exec /,$d' "$launcher")"

exec python3 -P - <<'PY'
import os

import libsolid
import numpy
import pydantic

formats = libsolid.Runtime.supported_formats()
assert formats, "libf3d reports no format"

# The toolkit of the frontend: imported, not started (no display is needed).
if os.environ.get("FLATPAK_ID", "").endswith(".Qt"):
    from PySide6 import QtCore, QtQml, QtQuick  # the imports are the check

    toolkit = "Qt " + QtCore.qVersion()
else:
    import gi

    gi.require_version("Gtk", "4.0")
    gi.require_version("Adw", "1")
    from gi.repository import Adw, Gtk

    toolkit = f"GTK {Gtk.get_minor_version()}, libadwaita {Adw.get_minor_version()}"

print(len(formats), "formats; numpy", numpy.__version__, "pydantic", pydantic.__version__, toolkit)
PY
