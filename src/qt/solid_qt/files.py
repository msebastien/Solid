"""File dialog filters of the Qt frontend, free of Qt.

The file dialog of a desktop portal matches globs with case, so ``*.glb`` would hide
``MODEL.GLB``. Every letter of an extension is written as a character class (``[gG][lL][bB]``),
which every dialog (portal, KDE, Qt's own) understands.
"""

from __future__ import annotations

from collections.abc import Callable, Iterable

__all__ = ["case_insensitive_glob", "hdri_name_filters", "name_filters"]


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
