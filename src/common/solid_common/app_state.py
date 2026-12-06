"""The preferences and window state shared by every window, and their delayed saving.

Both frontends keep one ``ViewerSettings`` (render preferences, shared by all windows) and one
``UiState`` (window size, last folder). Changes are written after a short quiet time, so that
dragging a slider writes once. This module holds that logic without any toolkit: the frontend
supplies a :class:`Scheduler` (a ``GLib`` timeout, a ``QTimer``) and a callback that shows save
failures to the user.
"""

from __future__ import annotations

from collections.abc import Callable
from pathlib import Path
from typing import Any, Protocol

from libsolid import ViewerSettings

from .settings_store import (
    UiState,
    load_default_settings,
    load_settings,
    load_ui_state,
    save_settings,
    save_ui_state,
)

__all__ = ["AppState", "SAVE_DELAY_MS", "Scheduler"]

SAVE_DELAY_MS = 500
"""Quiet time after a change before the files are written."""


class Scheduler(Protocol):
    """A one-shot timer of the toolkit main loop."""

    def schedule(self, delay_ms: int, callback: Callable[[], None]) -> object:
        """Run ``callback`` once, after ``delay_ms``, on the GUI thread.

        Returns:
            A handle for :meth:`cancel`.
        """

    def cancel(self, handle: object) -> None:
        """Cancel a callback that has not run yet (never called for one that already ran)."""


class AppState:
    """Preferences and window state, with debounced saving.

    Not thread-safe: every call is made on the GUI thread.
    """

    def __init__(
        self,
        scheduler: Scheduler,
        report_save_error: Callable[[OSError], None],
        settings_path: Path | None = None,
        state_path: Path | None = None,
        *,
        default_settings_path: Path | None = None,
    ) -> None:
        """Create the state with the default values. Nothing is read before :meth:`load`.

        Args:
            scheduler: The toolkit timer used for the delayed save.
            report_save_error: Called for each file that could not be written. The file stays
                pending: the next change or :meth:`flush` retries it.
            settings_path: Overrides the preferences file (tests).
            state_path: Overrides the window state file (tests).
            default_settings_path: The default settings that the build ships, or ``None`` for the
                defaults of the code (a source tree).
        """
        self._scheduler = scheduler
        self._report_save_error = report_save_error
        self._settings_path = settings_path
        self._state_path = state_path
        self._default_settings_path = default_settings_path
        self._default_settings = ViewerSettings()
        self._settings = ViewerSettings()
        self._ui_state = UiState()
        self._startup_error: str | None = None
        self._timer: object | None = None
        self._dirty_settings = False
        self._dirty_state = False

    @property
    def settings(self) -> ViewerSettings:
        """The render preferences shared by every window."""
        return self._settings

    @property
    def default_settings(self) -> ViewerSettings:
        """The preferences of a user who changed nothing, as shipped (a copy).

        They are the initial preferences when there is no preferences file, and what "Restore
        Defaults" goes back to. They are read once, by :meth:`load`.
        """
        return self._default_settings.model_copy()

    @property
    def ui_state(self) -> UiState:
        """The window state restored at the next start."""
        return self._ui_state

    @property
    def last_folder(self) -> Path | None:
        """Folder of the last opened model."""
        return self._ui_state.last_folder

    def load(self) -> None:
        """Read the three files. A missing, unreadable or invalid one gives the defaults.

        The shipped default settings come first: they are the defaults of the preferences file.
        If they are bad, the defaults of the code apply. The reasons are kept for
        :meth:`take_startup_error`. A bad user file stays in place until the next save replaces
        it.
        """
        loaded_defaults = load_default_settings(self._default_settings_path)
        loaded_settings = load_settings(self._settings_path, loaded_defaults.value)
        loaded_state = load_ui_state(self._state_path)
        self._default_settings = loaded_defaults.value
        self._settings = loaded_settings.value
        self._ui_state = loaded_state.value
        errors = [
            error
            for error in (loaded_defaults.error, loaded_settings.error, loaded_state.error)
            if error
        ]
        self._startup_error = "\n".join(errors) or None

    def take_startup_error(self) -> str | None:
        """Return the load error once, then ``None``: only the first window shows it."""
        error, self._startup_error = self._startup_error, None
        return error

    def update_settings(self, settings: ViewerSettings) -> set[str]:
        """Adopt new preferences and schedule their saving.

        Args:
            settings: The new preferences.

        Returns:
            The names of the engine options whose value changed, to send to every window.
        """
        before = self._settings.to_options()
        after = settings.to_options()
        changed = {name for name, value in after.items() if before.get(name) != value}
        self._settings = settings
        self._dirty_settings = True
        self._schedule_save()
        return changed

    def remember_open(self, path: Path) -> None:
        """Record the folder of the model that was just requested."""
        folder = path.parent
        if folder != self._ui_state.last_folder:
            self._ui_state = self._ui_state.model_copy(update={"last_folder": folder})
            self._dirty_state = True
            self._schedule_save()

    def remember_window(
        self, width: int, height: int, maximized: bool, fullscreen: bool = False
    ) -> None:
        """Record the window geometry.

        The normal size is kept while the window is maximized, and nothing is recorded in
        fullscreen (the size of the screen is not the size of the window). A size outside the
        accepted range is ignored.

        Args:
            width: Window width in logical pixels.
            height: Window height in logical pixels.
            maximized: Whether the window is maximized.
            fullscreen: Whether the window is fullscreen.
        """
        if fullscreen:
            return
        update: dict[str, Any] = {"maximized": maximized}
        if not maximized and width > 0 and height > 0:
            update.update(width=width, height=height)
        try:
            self._ui_state = UiState.model_validate({**self._ui_state.model_dump(), **update})
        except ValueError:
            return
        self._dirty_state = True
        self._schedule_save()

    def flush(self) -> None:
        """Write what is pending now (shutdown): cancels the timer first."""
        if self._timer is not None:
            self._scheduler.cancel(self._timer)
            self._timer = None
        self._save_now()

    # -- saving -----------------------------------------------------------------------------

    def _schedule_save(self) -> None:
        if self._timer is not None:
            self._scheduler.cancel(self._timer)
        self._timer = self._scheduler.schedule(SAVE_DELAY_MS, self._on_timer)

    def _on_timer(self) -> None:
        self._timer = None
        self._save_now()

    def _save_now(self) -> None:
        errors: list[OSError] = []
        if self._dirty_settings:
            try:
                save_settings(self._settings, self._settings_path, self._default_settings)
                self._dirty_settings = False
            except OSError as error:
                errors.append(error)
        if self._dirty_state:
            try:
                save_ui_state(self._ui_state, self._state_path)
                self._dirty_state = False
            except OSError as error:
                errors.append(error)
        for failure in errors:  # the flags stay set: the next change or the shutdown retries
            self._report_save_error(failure)
