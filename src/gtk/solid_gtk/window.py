"""The main window: owns one libsolid ``Viewer``, routes its events to the interface.

The layout is in ``data/ui/window.ui``. This module holds the behavior only: actions, the
notifier that drains viewer events on the GUI thread, drag and drop, and the teardown order.

Threading: the viewer notifier may run on any thread (mostly the render thread of libsolid) and
only schedules ``_drain`` on the GUI thread with ``GLib.idle_add``. It is called for events, for
each new frame and when a release of the graphics completes; ``_drain`` queues a render when a frame
is waiting. Requests are applied by libsolid as they are made, so nothing here waits for them, and
closing a window does not wait for a load in progress.

Loading: the spinner and "Loading…" follow ``Viewer.is_loading``, never a flag of their own. It is
read after the events are drained (and before they are handled), and after every request, attach
and release made from here or from the GL area, as not all of those call the notifier.
"""

from __future__ import annotations

import locale
from pathlib import Path
from typing import Any, Protocol

import gi

gi.require_version("Gtk", "4.0")
gi.require_version("Gdk", "4.0")
gi.require_version("Adw", "1")

from gi.repository import Adw, Gdk, Gio, GLib, Gtk  # noqa: E402

import libsolid  # noqa: E402
from solid_common import FileFilter, describe_load_failure, host_path  # noqa: E402

from ._config import RESOURCE_PREFIX  # noqa: E402
from .i18n import _  # noqa: E402
from .view import SolidGLArea  # noqa: E402

__all__ = ["SolidWindow", "WindowHost"]

CONTROLS_HIDE_MS = 2500
"""How long the previous and next buttons stay after the pointer stopped moving."""

STANDARD_VIEWS = {
    "front": libsolid.StandardView.FRONT,
    "back": libsolid.StandardView.BACK,
    "left": libsolid.StandardView.LEFT,
    "right": libsolid.StandardView.RIGHT,
    "top": libsolid.StandardView.TOP,
    "bottom": libsolid.StandardView.BOTTOM,
    "isometric": libsolid.StandardView.ISOMETRIC,
}


class WindowHost(Protocol):
    """What a window needs from the application: shared preferences and persistence."""

    @property
    def settings(self) -> libsolid.ViewerSettings:
        """The render preferences shared by every window."""

    @property
    def file_filter(self) -> FileFilter:
        """The supported model formats."""

    @property
    def last_folder(self) -> Path | None:
        """Folder of the last opened model."""

    def update_settings(self, settings: libsolid.ViewerSettings) -> None:
        """Adopt new preferences: apply them to every window and keep them."""

    def remember_open(self, path: Path) -> None:
        """Record the folder of the model that was just requested."""

    def remember_window(
        self, width: int, height: int, maximized: bool, fullscreen: bool = False
    ) -> None:
        """Record the window geometry (nothing is kept in fullscreen)."""


def _number(value: int) -> str:
    """Format an integer with the digit grouping of the locale."""
    return locale.format_string("%d", value, grouping=True)


@Gtk.Template(resource_path=f"{RESOURCE_PREFIX}/ui/window.ui")
class SolidWindow(Adw.ApplicationWindow):  # type: ignore[misc]
    """A window showing one model, with the other models of its folder one step away."""

    __gtype_name__ = "SolidWindow"

    toasts = Gtk.Template.Child()
    window_title = Gtk.Template.Child()
    toolbar_view = Gtk.Template.Child()
    stack = Gtk.Template.Child()
    gl_area = Gtk.Template.Child()
    view_overlay = Gtk.Template.Child()
    loading_box = Gtk.Template.Child()
    loading_spinner = Gtk.Template.Child()
    previous_revealer = Gtk.Template.Child()
    next_revealer = Gtk.Template.Child()
    error_page = Gtk.Template.Child()
    info_button = Gtk.Template.Child()
    info_popover = Gtk.Template.Child()
    info_name = Gtk.Template.Child()
    info_folder = Gtk.Template.Child()
    info_points = Gtk.Template.Child()
    info_cells = Gtk.Template.Child()
    info_actors = Gtk.Template.Child()
    info_files = Gtk.Template.Child()

    def __init__(self, application: Adw.Application, host: WindowHost) -> None:
        """Create the window and its viewer.

        Args:
            application: The application the window belongs to.
            host: Preferences and persistence, shared with the other windows.
        """
        super().__init__(application=application)
        self._host = host
        self._viewer = libsolid.Viewer()
        self._closing = False
        self._graphics_failed = False
        self._has_model = False
        self._loading = False
        self._controls_source = 0
        self._actions: dict[str, Gio.SimpleAction] = {}

        self.gl_area.viewer = self._viewer
        self.gl_area.connect("graphics-failed", self._on_graphics_failed)
        # The area attaches in "realize" and releases in "unrealize": read the state after it.
        for signal in ("realize", "unrealize"):
            self.gl_area.connect_after(signal, lambda *_args: self._refresh_loading())
        self._viewer.set_notifier(self._notify)
        self.apply_settings(host.settings, None)

        self._create_actions()
        self._add_controllers()
        self.connect("close-request", self._on_close_request)
        # After the class handler: it unrealizes the children first, so the GL area has released
        # its graphics (with its context current) before the viewer is closed.
        self.connect_after("unrealize", self._on_unrealize)
        self.connect("notify::fullscreened", self._on_fullscreened)
        self._show_navigation(self._viewer.navigator_state)

    @property
    def viewer(self) -> libsolid.Viewer:
        """The viewer of this window."""
        return self._viewer

    @property
    def has_model(self) -> bool:
        """Whether a model is displayed."""
        return self._has_model

    # -- actions ----------------------------------------------------------------------------

    def _create_actions(self) -> None:
        simple: dict[str, Any] = {
            "open": self._on_open,
            "close": lambda *_args: self.close(),
            "next": lambda *_args: self._navigate(next_model=True),
            "previous": lambda *_args: self._navigate(next_model=False),
            "reset-view": self._on_reset_view,
            "leave-fullscreen": lambda *_args: self.set_fullscreened(False),
            "info": lambda *_args: self.info_button.popup(),
        }
        for name, callback in simple.items():
            self._add_action(name, callback)
        self._add_action("view", self._on_standard_view, parameter="s")
        self._add_toggle("orthographic", False, self._on_orthographic)
        self._add_toggle("grid", self._host.settings.grid, self._on_grid)
        self._add_toggle("edges", bool(self._host.settings.edges), self._on_edges)
        self._add_toggle("fullscreen", False, self._on_fullscreen_request)
        self._actions["leave-fullscreen"].set_enabled(False)
        self._set_model_actions(False)

    def _add_action(self, name: str, callback: Any, parameter: str | None = None) -> None:
        action = Gio.SimpleAction.new(
            name, None if parameter is None else GLib.VariantType(parameter)
        )
        action.connect("activate", callback)
        self.add_action(action)
        self._actions[name] = action

    def _add_toggle(self, name: str, state: bool, callback: Any) -> None:
        action = Gio.SimpleAction.new_stateful(name, None, GLib.Variant.new_boolean(state))
        action.connect("change-state", callback)
        self.add_action(action)
        self._actions[name] = action

    def _set_model_actions(self, enabled: bool) -> None:
        """Enable the actions that need a model on screen."""
        for name in ("reset-view", "view", "orthographic", "info"):
            self._actions[name].set_enabled(enabled)
        self.info_button.set_sensitive(enabled)

    # -- opening ----------------------------------------------------------------------------

    def open_path(self, path: Path) -> None:
        """Show a model. The result comes back as a ``ModelLoaded`` or ``LoadFailed`` event.

        Args:
            path: The model file. Its folder becomes the browsed folder. A file given by the
                document portal (a sandboxed Solid) is replaced by its real path, whose folder
                holds the neighbouring models.
        """
        if self._closing or self._graphics_failed:
            return
        path = host_path(path)
        self.stack.set_visible_child_name("view")
        try:
            self._viewer.request_open(path)
        except libsolid.Error as error:
            self.show_toast(str(error))
            return
        self._refresh_loading()
        self._host.remember_open(path)
        self.gl_area.queue_render()

    def _on_open(self, *_args: Any) -> None:
        dialog = Gtk.FileDialog()
        dialog.set_title(_("Open 3D Model"))
        dialog.set_modal(True)
        filters = Gio.ListStore.new(Gtk.FileFilter)
        models = Gtk.FileFilter()
        models.set_name(_("3D Models"))
        for extension in self._host.file_filter.extensions:
            models.add_suffix(extension)
        everything = Gtk.FileFilter()
        everything.set_name(_("All Files"))
        everything.add_pattern("*")
        filters.append(models)
        filters.append(everything)
        dialog.set_filters(filters)
        dialog.set_default_filter(models)
        folder = self._host.last_folder
        if folder is not None and folder.is_dir():
            dialog.set_initial_folder(Gio.File.new_for_path(str(folder)))
        dialog.open(self, None, self._on_open_finished)

    def _on_open_finished(self, dialog: Gtk.FileDialog, result: Gio.AsyncResult) -> None:
        try:
            file = dialog.open_finish(result)
        except GLib.Error as error:
            if not error.matches(Gtk.DialogError.quark(), Gtk.DialogError.DISMISSED):
                self.show_toast(error.message)
            return
        self.open_file(file)

    def open_file(self, file: Gio.File) -> None:
        """Show the model of a ``Gio.File``, which must be local.

        Args:
            file: The file chosen by the user or given by the desktop.
        """
        path = file.get_path()
        if path is None:
            self.show_toast(_("Only files on this computer can be opened."))
            return
        self.open_path(Path(path))

    def _add_controllers(self) -> None:
        drop = Gtk.DropTarget.new(Gdk.FileList, Gdk.DragAction.COPY)
        drop.connect("drop", self._on_drop)
        self.add_controller(drop)
        motion = Gtk.EventControllerMotion()
        motion.connect("motion", self._on_pointer_motion)
        self.view_overlay.add_controller(motion)

    def _on_drop(self, target: Gtk.DropTarget, value: Gdk.FileList, x: float, y: float) -> bool:
        files = value.get_files()
        if not files:
            return False
        self.open_file(files[0])
        return True

    # -- view actions -----------------------------------------------------------------------

    def _navigate(self, *, next_model: bool) -> None:
        if self._closing or self._dialog_open() or self._graphics_failed:
            return
        self.stack.set_visible_child_name("view")  # a hidden GL area never renders
        try:
            if next_model:
                self._viewer.request_next()
            else:
                self._viewer.request_previous()
        except libsolid.Error as error:
            self.show_toast(str(error))
            return
        self._refresh_loading()
        self.gl_area.queue_render()

    def _refresh_loading(self) -> None:
        """Show the spinner and "Loading…" for as long as libsolid is loading."""
        if self._closing:
            return
        # After a failure nothing is shown any more, whatever the viewer still has queued (the
        # GL area can fail before it ever asks the viewer to attach).
        self._loading = not self._graphics_failed and self._viewer.is_loading
        self.loading_box.set_visible(self._loading)
        self._show_subtitle(self._viewer.navigator_state)

    def _dialog_open(self) -> bool:
        """Whether a dialog is showing: the single-key shortcuts must not steal its typing."""
        return self.get_visible_dialog() is not None

    def _on_reset_view(self, *_args: Any) -> None:
        if self._dialog_open():
            return
        self._viewer.reset_view()
        self.gl_area.queue_render()

    def _on_standard_view(self, action: Gio.SimpleAction, parameter: GLib.Variant) -> None:
        view = STANDARD_VIEWS.get(parameter.get_string())
        if view is not None and not self._dialog_open():
            self._viewer.set_standard_view(view)
            self.gl_area.queue_render()

    def _on_orthographic(self, action: Gio.SimpleAction, value: GLib.Variant) -> None:
        if self._dialog_open():
            return
        action.set_state(value)
        self._viewer.set_orthographic(value.get_boolean())
        self.gl_area.queue_render()

    def _on_grid(self, action: Gio.SimpleAction, value: GLib.Variant) -> None:
        if self._dialog_open():
            return
        settings = self._host.settings.model_copy(update={"grid": value.get_boolean()})
        self._host.update_settings(settings)

    def _on_edges(self, action: Gio.SimpleAction, value: GLib.Variant) -> None:
        if self._dialog_open():
            return
        # Off lets the model decide, as the default does: it does not force edges off.
        edges = True if value.get_boolean() else None
        self._host.update_settings(self._host.settings.model_copy(update={"edges": edges}))

    def _on_fullscreen_request(self, action: Gio.SimpleAction, value: GLib.Variant) -> None:
        self.set_fullscreened(value.get_boolean())

    def _on_fullscreened(self, *_args: Any) -> None:
        if self._closing:
            return
        fullscreen = self.is_fullscreen()
        self._actions["fullscreen"].set_state(GLib.Variant.new_boolean(fullscreen))
        self._actions["leave-fullscreen"].set_enabled(fullscreen)
        self.toolbar_view.set_reveal_top_bars(not fullscreen)

    # -- preferences ------------------------------------------------------------------------

    def apply_settings(self, settings: libsolid.ViewerSettings, changed: set[str] | None) -> None:
        """Send the render preferences to the viewer.

        Args:
            settings: The new preferences.
            changed: The option names to send, or ``None`` to send every option.
        """
        options = settings.to_options()
        for name, value in options.items():
            if changed is None or name in changed:
                self._viewer.request_set_option(name, value)
        if "grid" in self._actions:
            self._actions["grid"].set_state(GLib.Variant.new_boolean(settings.grid))
            self._actions["edges"].set_state(GLib.Variant.new_boolean(bool(settings.edges)))
        self.gl_area.queue_render()

    # -- events -----------------------------------------------------------------------------

    def _notify(self) -> None:
        """Viewer notifier. Any thread: it only schedules the drain on the GUI thread."""
        GLib.idle_add(self._drain)

    def _drain(self) -> bool:
        if self._closing:
            return GLib.SOURCE_REMOVE
        # Drained BEFORE the state is read: the outcome of a load that ends in between waits for
        # the next call, so no handler of an outcome still shows that load as running.
        events = self._viewer.drain_events()
        self._refresh_loading()
        for event in events:
            self._handle_event(event)
        if self._viewer.needs_redraw:
            self.gl_area.queue_render()
        return GLib.SOURCE_REMOVE

    def _handle_event(self, event: libsolid.ViewerEvent) -> None:
        match event:
            case libsolid.ModelLoaded():
                self._on_model_loaded(event.info)
            case libsolid.LoadFailed():
                self._on_load_failed(event.path, event.error)
            case libsolid.NavigatorChanged():
                self._show_navigation(event.state)
            case libsolid.OperationFailed():
                self.show_toast(event.message)
            case libsolid.GraphicsFailed():
                self._on_graphics_failed(self.gl_area, event.message)

    def _on_model_loaded(self, info: libsolid.ModelInfo) -> None:
        # Also after a new attach, which loads the model again: nothing here may be done twice
        # (the folder is remembered, and toasts are shown, elsewhere).
        self._has_model = True
        if not self._graphics_failed:
            # An earlier failure of this drain may have left the empty page up.
            self.stack.set_visible_child_name("view")
        self._set_model_actions(True)
        name = info.path.name
        self.window_title.set_title(name)
        self.set_title(f"{name} — Solid")
        self.info_name.set_subtitle(name)
        self.info_folder.set_subtitle(str(info.path.parent))
        self.info_points.set_subtitle(_number(info.number_of_points))
        self.info_cells.set_subtitle(_number(info.number_of_cells))
        self.info_actors.set_subtitle(_number(info.number_of_actors))
        self.info_files.set_subtitle(_number(info.number_of_files))
        self._show_navigation(self._viewer.navigator_state)

    def _on_load_failed(self, path: Path, error: libsolid.LoadError) -> None:
        self.show_toast(describe_load_failure(path, error, _))
        if error.kind == libsolid.LoadErrorKind.MODEL_CLEARED:
            self._has_model = False
        if not self._has_model:
            if not self._loading:  # else the view stays, with its spinner, for the next model
                self.stack.set_visible_child_name("empty")
            self.window_title.set_title("Solid")
            self.set_title("Solid")
            self._set_model_actions(False)
        self._show_navigation(self._viewer.navigator_state)

    def _show_navigation(self, state: libsolid.NavigatorState) -> None:
        """Show the position in the folder and enable the previous and next buttons."""
        several = state.count > 1
        for name in ("next", "previous"):
            self._actions[name].set_enabled(several)
        self._show_subtitle(state)
        if several:
            self._show_controls()
        else:
            self.previous_revealer.set_reveal_child(False)
            self.next_revealer.set_reveal_child(False)

    def _show_subtitle(self, state: libsolid.NavigatorState) -> None:
        """Show "Loading…", else the position of the model in its folder."""
        if self._loading:
            self.window_title.set_subtitle(_("Loading…"))
        elif state.count > 1 and self._has_model:
            self.window_title.set_subtitle(f"{state.index + 1} / {state.count}")
        else:
            self.window_title.set_subtitle("")

    def _on_graphics_failed(self, area: SolidGLArea, message: str) -> None:
        self._graphics_failed = True
        self._refresh_loading()
        self.error_page.set_description(message)
        self.stack.set_visible_child_name("error")
        self._set_model_actions(False)

    def show_toast(self, message: str) -> None:
        """Show a short message over the window.

        Args:
            message: Plain text (not markup).
        """
        toast = Adw.Toast.new(message)
        toast.set_use_markup(False)
        self.toasts.add_toast(toast)

    # -- overlay buttons --------------------------------------------------------------------

    def _on_pointer_motion(self, controller: Gtk.EventControllerMotion, x: float, y: float) -> None:
        if self._viewer.navigator_state.count > 1:
            self._show_controls()

    def _show_controls(self) -> None:
        self.previous_revealer.set_reveal_child(True)
        self.next_revealer.set_reveal_child(True)
        if self._controls_source:
            GLib.source_remove(self._controls_source)
        self._controls_source = GLib.timeout_add(CONTROLS_HIDE_MS, self._hide_controls)

    def _hide_controls(self) -> bool:
        self._controls_source = 0
        self.previous_revealer.set_reveal_child(False)
        self.next_revealer.set_reveal_child(False)
        return GLib.SOURCE_REMOVE

    # -- teardown ---------------------------------------------------------------------------

    def _on_close_request(self, window: Gtk.Window) -> bool:
        self._remember_geometry()
        return False

    def _remember_geometry(self) -> None:
        self._host.remember_window(
            self.get_width(), self.get_height(), self.is_maximized(), self.is_fullscreen()
        )

    def shutdown(self) -> None:
        """Destroy the window now, releasing the graphics (the application is quitting)."""
        self._remember_geometry()
        self.destroy()

    def _on_unrealize(self, window: Gtk.Window) -> None:
        """Last step of the closing: the GL area has already released its graphics."""
        if self._closing:
            return
        self._closing = True
        if self._controls_source:
            GLib.source_remove(self._controls_source)
            self._controls_source = 0
        self._viewer.set_notifier(None)
        self._viewer.close()
        self.gl_area.viewer = None
        self._actions.clear()
        # The Python wrapper of a GTK window can outlive its destruction (the signal closures
        # keep it alive): do not let it keep a libsolid object, which nanobind reports as leaked.
        del self._viewer
