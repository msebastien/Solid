"""User messages for the failures reported by libsolid."""

from __future__ import annotations

from collections.abc import Callable
from pathlib import Path

from libsolid import LoadError, LoadErrorKind

__all__ = ["QT_LOAD_ERROR_KINDS", "describe_kind", "describe_load_failure", "kind_from_int"]

QT_LOAD_ERROR_KINDS: tuple[LoadErrorKind, ...] = (
    LoadErrorKind.NOT_FOUND,
    LoadErrorKind.UNSUPPORTED_FORMAT,
    LoadErrorKind.UNSUPPORTED_CONTENT,
    LoadErrorKind.READER_FAILED,
    LoadErrorKind.MODEL_CLEARED,
)
"""The kinds in the order of ``SolidView.LoadErrorKind`` (src/qt/plugin/solid_view.hpp).

The Qt item reports a kind as an ``int`` (PySide6 cannot pass the enumeration), so the order is a
contract between the plugin and this tuple. It is written out, and not derived from the values of
the Python enumeration, so that a reordering of either side fails a test instead of silently
mislabeling an error.
"""


def kind_from_int(value: int) -> LoadErrorKind:
    """Return the kind that the Qt plugin reports as ``value``.

    Args:
        value: A ``SolidView.LoadErrorKind`` enumerator.

    Returns:
        The kind, or ``READER_FAILED`` (the generic failure) for an unknown number.
    """
    if 0 <= value < len(QT_LOAD_ERROR_KINDS):
        return QT_LOAD_ERROR_KINDS[value]
    return LoadErrorKind.READER_FAILED


def describe_kind(
    name: str, kind: LoadErrorKind, translate: Callable[[str], str] = lambda text: text
) -> str:
    """Return the sentence shown to the user when a model cannot be loaded.

    Args:
        name: The file name that was requested.
        kind: Why the load failed.
        translate: The gettext function of the frontend. It is applied to the fixed texts only.

    Returns:
        A short sentence naming the file. Reader details are kept out of it, because they are
        technical and not translated.
    """
    match kind:
        case LoadErrorKind.NOT_FOUND:
            template = translate("“{name}” was not found.")
        case LoadErrorKind.UNSUPPORTED_FORMAT:
            template = translate("“{name}” is not a supported 3D format.")
        case LoadErrorKind.UNSUPPORTED_CONTENT:
            template = translate("“{name}” has no content that can be displayed.")
        case LoadErrorKind.READER_FAILED:
            template = translate("“{name}” could not be read. The previous model is shown.")
        case LoadErrorKind.MODEL_CLEARED:
            template = translate("“{name}” could not be read and nothing could be restored.")
        case _:
            template = translate("“{name}” could not be loaded.")
    return template.format(name=name)


def describe_load_failure(
    path: Path, error: LoadError, translate: Callable[[str], str] = lambda text: text
) -> str:
    """Return the sentence shown to the user when a model cannot be loaded.

    Args:
        path: The file that was requested.
        error: The failure reported by the viewer.
        translate: The gettext function of the frontend. It is applied to the fixed texts only.

    Returns:
        A short sentence naming the file (see :func:`describe_kind`).
    """
    return describe_kind(path.name, error.kind, translate)
