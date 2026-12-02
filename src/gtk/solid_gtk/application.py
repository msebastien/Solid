"""The application: shared preferences, window management, app-level actions.

One process serves every window (``Gio.Application`` single instance). Files given on a second
launch are opened in the active window, as an image viewer does. The preferences are shared by all
windows and kept in ``settings.json`` after a short delay, so that dragging a slider writes once.
"""

from __future__ import annotations

import sys
from pathlib import Path
from typing import Any

import gi

gi.require_version("Gtk", "4.0")
gi.require_version("Adw", "1")

from gi.repository import Adw, Gio, GLib, Gtk  # noqa: E402

import libsolid  # noqa: E402
from solid_common import (  # noqa: E402
    FileFilter,
    UiState,
    build_file_filter,
    load_settings,
    load_ui_state,
    save_settings,
    save_ui_state,
)

from ._config import APP_ID, RESOURCE_PREFIX, VERSION  # noqa: E402
from .i18n import _  # noqa: E402
from .preferences import SolidPreferencesDialog  # noqa: E402
from .window import SolidWindow  # noqa: E402

SAVE_DELAY_MS = 500
"""Quiet time after a change before the preferences are written."""

APP_ACCELERATORS: dict[str, list[str]] = {
    # Only combinations with a modifier: application accelerators run in the capture phase and
    # would take the plain keys from text fields. The plain keys are in data/ui/window.ui.
    "app.quit": ["<Control>q"],
    "app.new-window": ["<Control>n"],
    "app.preferences": ["<Control>comma"],
    "app.shortcuts": ["<Control>question", "<Control><Shift>slash"],
    "win.open": ["<Control>o"],
    "win.close": ["<Control>w"],
    "win.reset-view": ["<Control>0"],
    "win.fullscreen": ["F11"],
    "win.view('back')": ["<Control>1"],
    "win.view('left')": ["<Control>3"],
    "win.view('bottom')": ["<Control>7"],
}


class SolidApplication(Adw.Application):  # type: ignore[misc]
    """The Solid application. It is the host of its windows and of the preferences dialog."""

    def __init__(self) -> None:
        """Create the application. Nothing is loaded before ``startup``."""
        super().__init__(
            application_id=APP_ID,
            flags=Gio.ApplicationFlags.HANDLES_OPEN,
            resource_base_path=RESOURCE_PREFIX,
        )
        self._settings = libsolid.ViewerSettings()
        self._ui_state = UiState()
        self._file_filter = FileFilter((), ())
        self._startup_error: str | None = None
        self._save_source = 0
        self._dirty_settings = False
        self._dirty_state = False

    # -- WindowHost / PreferencesHost -------------------------------------------------------

    @property
    def settings(self) -> libsolid.ViewerSettings:
        """The render preferences shared by every window."""
        return self._settings

    @property
    def file_filter(self) -> FileFilter:
        """The supported model formats."""
        return self._file_filter

    @property
    def last_folder(self) -> Path | None:
        """Folder of the last opened model."""
        return self._ui_state.last_folder

    def update_settings(self, settings: libsolid.ViewerSettings) -> None:
        """Adopt new preferences: apply them to every window and keep them.

        Args:
            settings: The new preferences.
        """
        before = self._settings.to_options()
        after = settings.to_options()
        changed = {name for name, value in after.items() if before.get(name) != value}
        self._settings = settings
        for window in self._windows():
            window.apply_settings(settings, changed)
        self._dirty_settings = True
        self._schedule_save()

    def remember_open(self, path: Path) -> None:
        """Record the folder of the model that was just requested."""
        folder = path.parent
        if folder != self._ui_state.last_folder:
            self._ui_state = self._ui_state.model_copy(update={"last_folder": folder})
            self._dirty_state = True
            self._schedule_save()

    def remember_window(self, width: int, height: int, maximized: bool) -> None:
        """Record the window geometry, keeping the normal size while maximized."""
        update: dict[str, Any] = {"maximized": maximized}
        if not maximized and width > 0 and height > 0:
            update.update(width=width, height=height)
        try:
            self._ui_state = UiState.model_validate({**self._ui_state.model_dump(), **update})
        except ValueError:
            return
        self._dirty_state = True
        self._schedule_save()

    # -- saving -----------------------------------------------------------------------------

    def _schedule_save(self) -> None:
        if self._save_source:
            GLib.source_remove(self._save_source)
        self._save_source = GLib.timeout_add(SAVE_DELAY_MS, self._save_now)

    def _save_now(self) -> bool:
        self._save_source = 0
        errors: list[OSError] = []
        if self._dirty_settings:
            try:
                save_settings(self._settings)
                self._dirty_settings = False
            except OSError as error:
                errors.append(error)
        if self._dirty_state:
            try:
                save_ui_state(self._ui_state)
                self._dirty_state = False
            except OSError as error:
                errors.append(error)
        for failure in errors:  # the flags stay set: the next change or the shutdown retries
            self._report_save_failure(failure)
        return GLib.SOURCE_REMOVE

    def _report_save_failure(self, error: OSError) -> None:
        window = self.get_active_window()
        if isinstance(window, SolidWindow):
            window.show_toast(_("Preferences could not be saved: {error}").format(error=error))
        else:
            print(f"solid: cannot save preferences: {error}", file=sys.stderr)

    # -- life cycle -------------------------------------------------------------------------

    def do_startup(self) -> None:
        """Initialize libsolid, load the preferences and set up the actions."""
        Adw.Application.do_startup(self)
        libsolid.Runtime.initialize()
        self._file_filter = build_file_filter(
            libsolid.Runtime.supported_formats(),
            lambda extension: libsolid.Runtime.is_navigable_file_name(f"model.{extension}"),
        )
        loaded_settings = load_settings()
        loaded_state = load_ui_state()
        self._settings = loaded_settings.value
        self._ui_state = loaded_state.value
        errors = [error for error in (loaded_settings.error, loaded_state.error) if error]
        self._startup_error = "\n".join(errors) or None
        self._create_actions()
        for action, accelerators in APP_ACCELERATORS.items():
            self.set_accels_for_action(action, accelerators)

    def do_activate(self) -> None:
        """Show a window (the active one if there is one)."""
        self._present_window()

    def do_open(self, files: list[Gio.File], n_files: int, hint: str) -> None:
        """Open the first file given on the command line or by the desktop."""
        window = self._present_window()
        if files:
            window.open_file(files[0])

    def do_shutdown(self) -> None:
        """Destroy the windows still open, write the pending preferences, then quit.

        Destroying them here covers every way out that skips ``app.quit`` (Ctrl+C in a terminal
        calls ``quit()`` directly): their engines are released with the context current.
        """
        for window in self._windows():
            window.shutdown()
        if self._save_source:
            GLib.source_remove(self._save_source)
            self._save_now()
        Adw.Application.do_shutdown(self)

    # -- windows ----------------------------------------------------------------------------

    def _windows(self) -> list[SolidWindow]:
        return [window for window in self.get_windows() if isinstance(window, SolidWindow)]

    def _present_window(self) -> SolidWindow:
        active = self.get_active_window()
        window = active if isinstance(active, SolidWindow) else None
        if window is None:
            window = self._new_window()
        window.present()
        return window

    def _new_window(self) -> SolidWindow:
        window = SolidWindow(self, self)
        window.set_default_size(self._ui_state.width, self._ui_state.height)
        if self._ui_state.maximized:
            window.maximize()
        if self._startup_error is not None:
            window.show_toast(self._startup_error)
            self._startup_error = None
        return window

    # -- app actions ------------------------------------------------------------------------

    def _create_actions(self) -> None:
        handlers: dict[str, Any] = {
            "quit": self._on_quit,
            "new-window": lambda *_args: self._new_window().present(),
            "preferences": self._on_preferences,
            "shortcuts": self._on_shortcuts,
            "about": self._on_about,
        }
        for name, callback in handlers.items():
            action = Gio.SimpleAction.new(name, None)
            action.connect("activate", callback)
            self.add_action(action)

    def _on_quit(self, *_args: Any) -> None:
        """Destroy the windows, then quit.

        ``Gio.Application.quit()`` alone leaves the windows alive, so their GL areas never
        unrealize and every engine would be leaked. Destroying them releases the graphics with
        the context current.
        """
        for window in self._windows():
            window.shutdown()
        self.quit()

    def _on_preferences(self, *_args: Any) -> None:
        SolidPreferencesDialog(self).present(self.get_active_window())

    def _on_shortcuts(self, *_args: Any) -> None:
        builder = Gtk.Builder.new_from_resource(f"{RESOURCE_PREFIX}/ui/shortcuts-dialog.ui")
        builder.get_object("shortcuts_dialog").present(self.get_active_window())

    def _on_about(self, *_args: Any) -> None:
        info = libsolid.Runtime.library_info()
        failed = libsolid.Runtime.failed_plugins()
        debug = (
            f"libsolid {info.solid_version}\nf3d {info.f3d_version}\nVTK {info.vtk_version}\n"
            f"Plugins: {', '.join(info.plugins) or 'none'}\n"
            f"Failed plugins: {', '.join(failed) or 'none'}"
        )
        about = Adw.AboutDialog(
            application_name="Solid",
            application_icon=APP_ID,
            developer_name="Sébastien M.",
            version=VERSION,
            comments=_("A native 3D model viewer"),
            license_type=Gtk.License.MIT_X11,
            copyright="© 2026 Sébastien M.",
            website="https://github.com/msebastien/Solid",
            issue_url="https://github.com/msebastien/Solid/issues",
            debug_info=debug,
            debug_info_filename="solid-debug-info.txt",
        )
        about.present(self.get_active_window())
