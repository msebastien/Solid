"""Loading and saving of the persistent preferences, never raising on bad data.

Both frontends keep the render preferences as ``ViewerSettings`` JSON and the window state as
``UiState`` JSON. A missing file is normal (first start). A file that cannot be read or does not
validate gives the defaults and an error text that the frontend shows to the user; the bad file
is left in place until the next save replaces it atomically.

The defaults of the preferences are the ``default-settings.json`` that the build ships in the
application data (see :func:`load_default_settings`), or the ones of the code without it. The
preferences file only holds what the user changed: :func:`save_settings` leaves out every value
that equals the default, and :func:`load_settings` reads a file over the defaults, so that a key
it lacks takes the default of the moment. A default that a new version changes therefore reaches
every user who did not change that preference. A file saved without defaults is complete and
pins every value.
"""

from __future__ import annotations

import errno
import json
import os
import tempfile
from dataclasses import dataclass
from pathlib import Path

from pydantic import BaseModel, ConfigDict, Field, ValidationError

from libsolid import ViewerSettings

from .paths import settings_file, state_file

__all__ = [
    "Loaded",
    "UiState",
    "load_default_settings",
    "load_settings",
    "load_ui_state",
    "save_settings",
    "save_ui_state",
]


class UiState(BaseModel):
    """Window state restored at the next start.

    Attributes:
        width: Window width in logical pixels.
        height: Window height in logical pixels.
        maximized: Whether the window was maximized.
        last_folder: Folder of the last opened model, to start the file dialog there.
    """

    model_config = ConfigDict(extra="ignore", validate_assignment=True)

    width: int = Field(default=960, ge=200, le=16384)
    height: int = Field(default=680, ge=150, le=16384)
    maximized: bool = False
    last_folder: Path | None = None


@dataclass(frozen=True)
class Loaded[T]:
    """Outcome of a load: always a usable value.

    Attributes:
        value: The loaded model, or the defaults if the file was missing or invalid.
        error: What went wrong, in English, or ``None``. A missing file is not an error.
    """

    value: T
    error: str | None = None


def _over_defaults(text: str, defaults: BaseModel | None) -> str:
    """Read a JSON document over the defaults: a key that it lacks keeps the default's value.

    Args:
        text: The content of the file.
        defaults: The values to start from, or ``None`` to read the file alone.

    Returns:
        The document with the missing keys filled in. Text that is not a JSON object is returned
        as it is: the validation that follows reports it.
    """
    if defaults is None:
        return text
    try:
        document = json.loads(text)
    except (ValueError, RecursionError):  # not JSON, or nested too deeply for Python
        return text
    if not isinstance(document, dict):
        return text
    return json.dumps({**defaults.model_dump(mode="json"), **document})


def _load[M: BaseModel](kind: type[M], path: Path, fallback: M | None = None) -> Loaded[M]:
    """Read and validate one JSON file.

    Args:
        kind: The pydantic model to validate against.
        path: The file to read.
        fallback: The value for a missing or bad file. Defaults to ``kind()``. A copy is returned,
            so that the result never shares an object with it. A file that holds a JSON object is
            read over it: a key that the file lacks keeps the value of the fallback.

    Returns:
        The model, or the fallback with an error text when the file is unreadable or invalid.
    """

    def default() -> M:
        return kind() if fallback is None else fallback.model_copy()

    try:
        text = path.read_text(encoding="utf-8")
    except FileNotFoundError:
        return Loaded(default())
    except (OSError, UnicodeDecodeError) as error:
        return Loaded(default(), f"Cannot read {path}: {error}")
    try:
        return Loaded(kind.model_validate_json(_over_defaults(text, fallback)))
    except ValidationError as error:
        first = error.errors()[0]
        where = ".".join(str(part) for part in first["loc"]) or "document"
        return Loaded(default(), f"Invalid preferences file {path} ({where}: {first['msg']})")


def _save(model: BaseModel, path: Path, defaults: BaseModel | None = None) -> None:
    """Write a model as JSON, atomically.

    The data goes to a temporary file in the same directory, which then replaces the target, so
    that a crash never leaves a truncated file.

    Args:
        model: The model to write.
        path: The target file. Its directory is created when missing.
        defaults: The values that a reader starts from (see :func:`_load`). Fields equal to them
            are left out. ``None`` writes every field.

    Raises:
        OSError: If the file cannot be written, or holds a text that is not valid UTF-8 (a path of
            the file system that is not): JSON could not carry it, and the file would be refused
            as a whole at the next start.
    """
    document = model.model_dump(mode="json")
    if defaults is not None:
        baseline = defaults.model_dump(mode="json")
        document = {key: value for key, value in document.items() if baseline.get(key) != value}
    try:
        data = (json.dumps(document, indent=2, ensure_ascii=False) + "\n").encode("utf-8")
    except UnicodeEncodeError as error:
        raise OSError(errno.EILSEQ, f"{path.name} cannot hold a text that is not UTF-8") from error
    path.parent.mkdir(parents=True, exist_ok=True)
    descriptor, temporary = tempfile.mkstemp(
        dir=path.parent, prefix=f".{path.name}.", suffix=".tmp"
    )
    try:
        with os.fdopen(descriptor, "wb") as handle:
            handle.write(data)
            handle.flush()
            os.fsync(handle.fileno())
        os.replace(temporary, path)
    except BaseException:
        Path(temporary).unlink(missing_ok=True)
        raise


def load_default_settings(path: Path | None) -> Loaded[ViewerSettings]:
    """Load the default preferences that the build ships.

    The file is application data, written at build time from ``ViewerSettings()`` and loaded
    strictly like any preferences file. Without it (no path, or a missing file) the defaults of
    the code apply, which is what a source tree runs with.

    Args:
        path: The shipped file, or ``None`` when there is none (a source tree).

    Returns:
        The defaults, or ``ViewerSettings()`` with an error text when the file is unreadable or
        invalid.
    """
    if path is None:
        return Loaded(ViewerSettings())
    return _load(ViewerSettings, path)


def load_settings(
    path: Path | None = None, defaults: ViewerSettings | None = None
) -> Loaded[ViewerSettings]:
    """Load the render preferences.

    Args:
        path: The file to read. Defaults to :func:`~solid_common.paths.settings_file`.
        defaults: The preferences of a user who changed nothing, from
            :func:`load_default_settings`. Defaults to ``ViewerSettings()``.

    Returns:
        The preferences, or (a copy of) ``defaults`` when the file is missing, and with an error
        text when it is unreadable or invalid.
    """
    return _load(ViewerSettings, settings_file() if path is None else path, defaults)


def save_settings(
    settings: ViewerSettings, path: Path | None = None, defaults: ViewerSettings | None = None
) -> None:
    """Save the render preferences atomically.

    Args:
        settings: The preferences to keep.
        path: The target file. Defaults to :func:`~solid_common.paths.settings_file`.
        defaults: The defaults that :func:`load_settings` will be given. Only the preferences that
            differ from them are written, so that a later change of a default reaches the user
            for every other one. ``None`` writes them all, which pins every value.

    Raises:
        OSError: If the file cannot be written.
    """
    _save(settings, settings_file() if path is None else path, defaults)


def load_ui_state(path: Path | None = None) -> Loaded[UiState]:
    """Load the window state.

    Args:
        path: The file to read. Defaults to :func:`~solid_common.paths.state_file`.

    Returns:
        The state, or the defaults with an error text.
    """
    return _load(UiState, state_file() if path is None else path)


def save_ui_state(state: UiState, path: Path | None = None) -> None:
    """Save the window state atomically.

    Args:
        state: The state to keep.
        path: The target file. Defaults to :func:`~solid_common.paths.state_file`.

    Raises:
        OSError: If the file cannot be written.
    """
    _save(state, state_file() if path is None else path)
