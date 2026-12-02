"""User messages for the failures reported by libsolid."""

from __future__ import annotations

from collections.abc import Callable
from pathlib import Path

from libsolid import LoadError, LoadErrorKind


def describe_load_failure(
    path: Path, error: LoadError, translate: Callable[[str], str] = lambda text: text
) -> str:
    """Return the sentence shown to the user when a model cannot be loaded.

    Args:
        path: The file that was requested.
        error: The failure reported by the viewer.
        translate: The gettext function of the frontend. It is applied to the fixed texts only.

    Returns:
        A short sentence naming the file. Reader details are kept out of it, because they are
        technical and not translated.
    """
    name = path.name
    match error.kind:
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
