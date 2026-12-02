"""Loading and saving of the persistent preferences, never raising on bad data.

Both frontends keep the render preferences as ``ViewerSettings`` JSON and the window state as
``UiState`` JSON. A missing file is normal (first start). A file that cannot be read or does not
validate gives the defaults and an error text that the frontend shows to the user; the bad file
is left in place until the next save replaces it atomically.
"""

from __future__ import annotations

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


def _load[M: BaseModel](kind: type[M], path: Path) -> Loaded[M]:
    """Read and validate one JSON file.

    Args:
        kind: The pydantic model to validate against.
        path: The file to read.

    Returns:
        The model, or ``kind()`` with an error text when the file is unreadable or invalid.
    """
    try:
        text = path.read_text(encoding="utf-8")
    except FileNotFoundError:
        return Loaded(kind())
    except (OSError, UnicodeDecodeError) as error:
        return Loaded(kind(), f"Cannot read {path}: {error}")
    try:
        return Loaded(kind.model_validate_json(text))
    except ValidationError as error:
        first = error.errors()[0]
        where = ".".join(str(part) for part in first["loc"]) or "document"
        return Loaded(kind(), f"Invalid preferences file {path} ({where}: {first['msg']})")


def _save(model: BaseModel, path: Path) -> None:
    """Write a model as JSON, atomically.

    The data goes to a temporary file in the same directory, which then replaces the target, so
    that a crash never leaves a truncated file.

    Args:
        model: The model to write.
        path: The target file. Its directory is created when missing.

    Raises:
        OSError: If the file cannot be written.
    """
    path.parent.mkdir(parents=True, exist_ok=True)
    descriptor, temporary = tempfile.mkstemp(
        dir=path.parent, prefix=f".{path.name}.", suffix=".tmp"
    )
    try:
        with os.fdopen(descriptor, "w", encoding="utf-8") as handle:
            handle.write(model.model_dump_json(indent=2))
            handle.write("\n")
            handle.flush()
            os.fsync(handle.fileno())
        os.replace(temporary, path)
    except BaseException:
        Path(temporary).unlink(missing_ok=True)
        raise


def load_settings(path: Path | None = None) -> Loaded[ViewerSettings]:
    """Load the render preferences.

    Args:
        path: The file to read. Defaults to :func:`~solid_common.paths.settings_file`.

    Returns:
        The preferences, or the defaults with an error text.
    """
    return _load(ViewerSettings, settings_file() if path is None else path)


def save_settings(settings: ViewerSettings, path: Path | None = None) -> None:
    """Save the render preferences atomically.

    Args:
        settings: The preferences to keep.
        path: The target file. Defaults to :func:`~solid_common.paths.settings_file`.

    Raises:
        OSError: If the file cannot be written.
    """
    _save(settings, settings_file() if path is None else path)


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
