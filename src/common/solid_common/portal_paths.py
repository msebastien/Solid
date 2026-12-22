"""Real location of the files that a desktop portal hands to a sandboxed application.

A sandboxed Solid (Flatpak) receives the file picked in a file chooser through the document
portal: the file shows up as ``$XDG_RUNTIME_DIR/doc/<id>/<name>`` (also visible as
``/run/flatpak/doc/<id>/<name>``), in a folder that holds that one file and nothing else. The
models next to it, which Solid browses with the arrow keys, are invisible there.

The portal records the real location in the extended attribute ``user.document-portal.host-path``
of the file. Where the application can read that location (``--filesystem=host:ro``), opening it
instead shows the same file together with its neighbours.
"""

from __future__ import annotations

import os
from pathlib import Path

__all__ = ["host_path"]

HOST_PATH_ATTRIBUTE = "user.document-portal.host-path"
"""Extended attribute in which the document portal publishes the real path of a file."""

_FLATPAK_DOCUMENT_ROOT = "/run/flatpak/doc"
"""Fixed mount point of the document portal in a Flatpak sandbox."""


def _document_roots() -> tuple[str, ...]:
    """Return the folders under which the document portal mounts its files (not touched)."""
    roots: list[str] = []
    runtime = os.environ.get("XDG_RUNTIME_DIR", "")
    if runtime and os.path.isabs(runtime):
        roots.append(os.path.join(os.path.normpath(runtime), "doc"))
    roots.append(_FLATPAK_DOCUMENT_ROOT)
    return tuple(roots)


def _under(path: str, root: str) -> bool:
    """Tell whether the normalised ``path`` is inside ``root`` (and is not ``root`` itself)."""
    return path.startswith(root.rstrip("/") + "/")


def host_path(path: Path) -> Path:
    """Return the real location of a file that the document portal exposes, if it is readable.

    The neighbours of a document-portal file are invisible (its folder holds that file alone), so
    browsing the models of a folder needs the real path. Only a path that lies, lexically, under
    ``$XDG_RUNTIME_DIR/doc/`` (when that variable is an absolute path) or ``/run/flatpak/doc/``
    is looked at. It is normalised without following symbolic links, and nothing on the file
    system is consulted to decide whether it is a portal path.

    A portal path costs a few system calls (the attribute, ``access`` and two ``stat`` calls),
    answered by the document portal and by the file system of the real file: a hung network mount
    blocks the caller, as opening the file would. Other paths cost none.

    Never raises. ``path`` is returned unchanged whenever the real path cannot be used: ``path``
    is not under the document portal, the file has no ``user.document-portal.host-path``
    attribute (an unsupported file system, a file that is not a portal document), the attribute
    is empty, relative or invalid, or the real file is not readable by this process or is not
    the same file (its size differs: this process sees another file at that path).

    Args:
        path: A path given by a file chooser, the command line, a drop or the desktop.

    Returns:
        The absolute real path of the file, or ``path`` itself (the very same object) if it is
        not a readable document-portal file.
    """
    getxattr = getattr(os, "getxattr", None)  # Linux only
    if getxattr is None:
        return path
    try:
        portal_file = os.path.normpath(os.fspath(path))
        if not any(_under(portal_file, root) for root in _document_roots()):
            return path
        raw: bytes = getxattr(portal_file, HOST_PATH_ATTRIBUTE).rstrip(b"\0")
        host = os.path.normpath(os.fsdecode(raw)) if raw else ""
        if not host or "\0" in host or not os.path.isabs(host):
            return path
        if not os.access(host, os.R_OK):
            return path
        # The sandbox shows only part of the host (not /usr or /etc, for example): another file
        # of the runtime may sit at that path. The portal passes the size of the real file through.
        if os.stat(portal_file).st_size != os.stat(host).st_size:
            return path
        return Path(host)
    except (OSError, ValueError, TypeError):
        return path
