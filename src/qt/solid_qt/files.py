"""Files of the Qt frontend, free of Qt: the command line, and the filters of the file dialog.

The command line is read as GLib reads it (``g_file_new_for_commandline_arg``), which is what the
GTK frontend gets: a relative path is relative to the working directory and is not resolved
through symbolic links, and ``file:`` URIs are accepted.

The file dialog of a desktop portal matches globs with case, so ``*.glb`` would hide
``MODEL.GLB``. Every letter of an extension is written as a character class (``[gG][lL][bB]``),
which every dialog (portal, KDE, Qt's own) understands.

Two shapes of the same filters exist. The portal (``FileChooserPortal``) takes the name apart
from the patterns, and its backends show the name alone. The fallback (``Qt.labs.platform``'s
``FileDialog``) takes one string per filter, and shows its name alone because the QML sets
``HideNameFilterDetails``. Qt Quick's own ``FileDialog`` shows that string whole, patterns
included, which is why it is not used.
"""

from __future__ import annotations

import os
import re
from collections.abc import Callable, Iterable, Sequence
from dataclasses import dataclass
from pathlib import Path
from urllib.parse import unquote_to_bytes

__all__ = [
    "CommandLineFiles",
    "case_insensitive_glob",
    "command_line_files",
    "command_line_path",
    "hdri_name_filters",
    "hdri_portal_filters",
    "name_filters",
    "portal_filters",
]

LOCAL_HOSTS = ("", "localhost")
"""Hosts of a ``file:`` URI that name this computer."""

_SCHEME = re.compile(r"[A-Za-z][A-Za-z0-9+.-]*:")
"""What GLib takes for the start of a URI (an absolute path is tested before)."""


@dataclass(frozen=True)
class CommandLineFiles:
    """The files that the command line asks to open.

    Attributes:
        paths: Absolute paths of the models on this computer (the first one is shown). Empty if
            the first argument is not on this computer.
        not_local: The first argument is a URI of another computer (or of a scheme that is no
            file on this one): nothing is opened and the user is told so, as the GTK frontend
            does.
    """

    paths: tuple[Path, ...] = ()
    not_local: bool = False


def command_line_path(argument: str, cwd: str | None = None) -> Path | None:
    """Return the local path that a command line argument names.

    Args:
        argument: A path (absolute, or relative to ``cwd``) or a ``file:`` URI. A path is made
            absolute and normalised (``.``, ``..``, ``//``) without looking at the file system,
            so a symbolic link is kept, as ``os.path.abspath`` does.
        cwd: The working directory; the current one by default.

    Returns:
        The absolute path, or ``None`` if the argument does not name a file of this computer: a
        URI whose host is another computer, a scheme other than ``file``, or an invalid URI.
    """
    if os.path.isabs(argument) or not _SCHEME.match(argument):
        return Path(
            os.path.normpath(os.path.join(cwd if cwd is not None else os.getcwd(), argument))
        )
    return _file_uri_path(argument)


def _file_uri_path(uri: str) -> Path | None:
    if uri[:5].lower() != "file:":
        return None
    rest = uri[5:]
    host = ""
    if rest.startswith("//"):
        host, slash, tail = rest[2:].partition("/")
        rest = slash + tail
    if host.lower() not in LOCAL_HOSTS or not rest.startswith("/"):
        return None
    data = unquote_to_bytes(rest)
    if b"\0" in data:
        return None
    return Path(os.path.normpath(os.fsdecode(data)))


def command_line_files(arguments: Sequence[str], cwd: str | None = None) -> CommandLineFiles:
    """Return what the command line asks to open.

    A file of the document portal (a sandboxed Solid) is replaced by its real path, whose folder
    holds the neighbouring models: ``command_line_path`` stays purely lexical, the conversion is
    applied to its result. The paths of a second launch are converted here too, before they are
    sent to the running Solid.

    Args:
        arguments: The ``FILE`` arguments, in order. Only the first one is shown, as in the GTK
            frontend; the others are carried along.
        cwd: The working directory; the current one by default.
    """
    # Imported here: the package loads libsolid, and `--help` needs neither it nor a display.
    from solid_common import host_path

    converted = [command_line_path(argument, cwd) for argument in arguments]
    if converted and converted[0] is None:
        return CommandLineFiles(not_local=True)
    return CommandLineFiles(tuple(host_path(path) for path in converted if path is not None))


def case_insensitive_glob(extension: str) -> str:
    """Return the glob that matches ``extension`` whatever its case.

    Args:
        extension: An extension without the dot, such as ``glb``.

    Returns:
        ``*.[gG][lL][bB]``. Characters that have no case (digits) are kept as they are.
    """
    parts = [
        f"[{char.lower()}{char.upper()}]" if char.lower() != char.upper() else char
        for char in extension
    ]
    return "*." + "".join(parts)


def name_filters(
    extensions: Iterable[str], translate: Callable[[str], str] = lambda text: text
) -> list[str]:
    """Return the name filters of the open dialog.

    Args:
        extensions: Extensions of the supported models, without the dot.
        translate: The gettext function; it is applied to the fixed texts only.

    Returns:
        ``["3D Models (*.[gG]...)", "All Files (*)"]`` in the syntax of ``FileDialog.nameFilters``.
        The first one is the default.
    """
    globs = " ".join(case_insensitive_glob(extension) for extension in extensions) or "*"
    models = f"{translate('3D Models')} ({globs})"
    return [models, f"{translate('All Files')} (*)"]


def hdri_name_filters(
    suffixes: Iterable[str], translate: Callable[[str], str] = lambda text: text
) -> list[str]:
    """Return the name filters of the dialog that picks an HDRI image (images only, as GTK).

    Args:
        suffixes: Extensions of the images, without the dot.
        translate: The gettext function; it is applied to the fixed text only.

    Returns:
        One filter, ``"HDRI Images (*.[hH][dD][rR] ...)"``.
    """
    globs = " ".join(case_insensitive_glob(suffix) for suffix in suffixes)
    return [f"{translate('HDRI Images')} ({globs})"]


def portal_filters(
    extensions: Iterable[str], translate: Callable[[str], str] = lambda text: text
) -> list[dict[str, object]]:
    """Return the filters of the open dialog, in the shape ``FileChooserPortal.filters`` takes.

    Args:
        extensions: Extensions of the supported models, without the dot.
        translate: The gettext function; it is applied to the fixed texts only.

    Returns:
        ``[{"name": "3D Models", "patterns": ["*.[gG]..."]}, {"name": "All Files", "patterns":
        ["*"]}]``. The first one is the default. The name is all that the user sees.
    """
    globs = [case_insensitive_glob(extension) for extension in extensions] or ["*"]
    return [
        {"name": translate("3D Models"), "patterns": globs},
        {"name": translate("All Files"), "patterns": ["*"]},
    ]


def hdri_portal_filters(
    suffixes: Iterable[str], translate: Callable[[str], str] = lambda text: text
) -> list[dict[str, object]]:
    """Return the filters of the dialog that picks an HDRI image, for ``FileChooserPortal``.

    Args:
        suffixes: Extensions of the images, without the dot.
        translate: The gettext function; it is applied to the fixed text only.

    Returns:
        One filter, ``{"name": "HDRI Images", "patterns": ["*.[hH][dD][rR]", ...]}``.
    """
    return [
        {
            "name": translate("HDRI Images"),
            "patterns": [case_insensitive_glob(suffix) for suffix in suffixes],
        }
    ]
