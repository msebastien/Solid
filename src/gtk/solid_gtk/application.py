"""The application: shared preferences, window management, app-level actions.

One process serves every window (``Gio.Application`` single instance). Files given on a second
launch are opened in the active window, as an image viewer does. The preferences are shared by all
windows and kept in ``settings.json`` after a short delay, so that dragging a slider writes once.
"""

from __future__ import annotations

import sys
from collections.abc import Callable
from pathlib import Path
from typing import Any

import gi

gi.require_version("Gtk", "4.0")
gi.require_version("Gdk", "4.0")
gi.require_version("Adw", "1")

from gi.repository import Adw, Gdk, Gio, GLib, Gtk  # noqa: E402

import libsolid  # noqa: E402
from solid_common import AppState, FileFilter, build_file_filter  # noqa: E402

from . import _config  # noqa: E402
from ._config import APP_ID, RESOURCE_PREFIX, VERSION  # noqa: E402
from .i18n import _  # noqa: E402
from .preferences import SolidPreferencesDialog  # noqa: E402
from .window import SolidWindow  # noqa: E402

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


class _GlibScheduler:
    """The delayed save of ``AppState`` on the GLib main loop."""

    def schedule(self, delay_ms: int, callback: Callable[[], None]) -> object:
        def run() -> bool:
            callback()
            return bool(GLib.SOURCE_REMOVE)

        return GLib.timeout_add(delay_ms, run)

    def cancel(self, handle: object) -> None:
        GLib.source_remove(handle)


class SolidApplication(Adw.Application):  # type: ignore[misc]
    """The Solid application. It is the host of its windows and of the preferences dialog."""

    def __init__(self) -> None:
        """Create the application. Nothing is loaded before ``startup``."""
        super().__init__(
            application_id=APP_ID,
            flags=Gio.ApplicationFlags.HANDLES_OPEN,
            resource_base_path=RESOURCE_PREFIX,
        )
        # Read now, not at import: the window tests point the module at their own file.
        shipped = _config.DEFAULT_SETTINGS_FILE
        self._state = AppState(
            _GlibScheduler(),
            self._report_save_failure,
            default_settings_path=None if shipped is None else Path(shipped),
        )
        self._file_filter = FileFilter((), ())

    # -- WindowHost / PreferencesHost -------------------------------------------------------

    @property
    def settings(self) -> libsolid.ViewerSettings:
        """The render preferences shared by every window."""
        return self._state.settings

    @property
    def default_settings(self) -> libsolid.ViewerSettings:
        """The default preferences: what "Restore Defaults" goes back to."""
        return self._state.default_settings

    @property
    def file_filter(self) -> FileFilter:
        """The supported model formats."""
        return self._file_filter

    @property
    def last_folder(self) -> Path | None:
        """Folder of the last opened model."""
        return self._state.last_folder

    def update_settings(self, settings: libsolid.ViewerSettings) -> None:
        """Adopt new preferences: apply them to every window and keep them.

        Args:
            settings: The new preferences.
        """
        changed = self._state.update_settings(settings)
        for window in self._windows():
            window.apply_settings(settings, changed)

    def remember_open(self, path: Path) -> None:
        """Record the folder of the model that was just requested."""
        self._state.remember_open(path)

    def remember_window(
        self, width: int, height: int, maximized: bool, fullscreen: bool = False
    ) -> None:
        """Record the window geometry, keeping the normal size while maximized."""
        self._state.remember_window(width, height, maximized, fullscreen)

    # -- saving -----------------------------------------------------------------------------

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
        self._state.load()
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
        calls ``quit()`` directly): their graphics are released with the context current.

        The render threads of libsolid must end while the display exists. A load in progress is
        waited for, so the display is flushed first: the windows disappear at once.
        """
        for window in self._windows():
            window.shutdown()
        self._state.flush()
        display = Gdk.Display.get_default()
        if display is not None:
            display.flush()
        libsolid.Runtime.join_render_threads()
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
        state = self._state.ui_state
        window.set_default_size(state.width, state.height)
        if state.maximized:
            window.maximize()
        startup_error = self._state.take_startup_error()
        if startup_error is not None:
            window.show_toast(startup_error)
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
