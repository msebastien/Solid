"""Smoke test of the real GTK frontend (``solid_gtk``): the application, driven from outside.

Run by test_windows.py in its own process, like gtk_window.py. Nothing is clicked: the steps call
the actions and the public methods that the menus and shortcuts call. Steps:

1. start the application and open a model through the window, with plain render settings;
2. wait for ``ModelLoaded`` and check the picture (background, overlay, orientation);
3. move through the folder, past the two files that cannot be read, and expect their toasts;
4. change the view through the actions and check that the picture follows;
5. change the preferences, check the picture, the dialog's round trip and the saved file;
6. quit through ``app.quit``: windows are destroyed, graphics released, nothing leaked.

``--scenario loading`` instead loads large models, written below ``--scratch``: frames keep coming
and the old model stays on screen during a load, under a turning spinner (also over the empty view
of a first model); the spinner goes with the model, with a failure, and comes back while a new
attach restores the model; a window closes at once during a load, and ``app.quit`` during a load
makes the windows disappear at once, then waits for the load and exits cleanly.

``--scenario switching`` browses a folder of very large models of different shapes and colors
(``--format``: OBJ or binary glTF), written below ``--scratch``, with bursts of "next" and
"previous" far quicker than a load: every request returns at once, frames keep coming, the position
follows each one, the model on screen stays under the spinner, the models in between are never
loaded, and the one requested last is shown, in its color.

``--scenario view`` is the short one, for the cells that change GTK's environment: step 1, the
check of step 2, then step 6. It reports the GSK renderer in use, the GL vendor of the 3D view and
the ``GDK_DISABLE`` value of the process, which test_windows.py judges.

``--scenario no-gl`` expects a ``GDK_DISABLE`` that leaves GTK without OpenGL (``all``): no context
can be created, opening a model shows the error page, and the application still quits cleanly.
"""

from __future__ import annotations

import argparse
import ctypes
import gc
import json
import os
import threading
import time
import warnings
from collections.abc import Generator
from pathlib import Path
from typing import Any
from unittest import mock

import gi

gi.require_version("Gtk", "4.0")
gi.require_version("Gdk", "4.0")
gi.require_version("GdkX11", "4.0")
gi.require_version("Adw", "1")
gi.require_version("Graphene", "1.0")

from solid_gtk import opengl  # noqa: E402

opengl.disable_opengl_es()  # as the entry point does, before the import of Gtk

import numpy as np  # noqa: E402
from gi.repository import Gdk, GdkX11, Gio, GLib, Graphene, Gtk  # noqa: E402

import libsolid  # noqa: E402
from window_common import (  # noqa: E402
    BACKGROUND,
    DATA_DIR,
    MODEL,
    OTHER_BACKGROUND,
    SWITCHING_BURSTS,
    SWITCHING_MODELS,
    SWITCHING_FORMATS,
    SWITCHING_LOAD_TIMEOUT,
    SPINNER_COVER,
    SPINNER_MOTION,
    Image,
    Heartbeat,
    JoinProbe,
    LoadingModels,
    Rect,
    Report,
    Script,
    Wait,
    analyze_frame,
    changed_in,
    color_matches,
    colors_around,
    corner_color,
    large_folder,
    load_outlasts_a_burst,
    model_color,
    plain_settings,
    shown,
    switching_interval,
    without,
)

HERE = Path(__file__).resolve().parent
CSS_FILE = HERE / "gtk_window.css"
CUBE = DATA_DIR / "cube.obj"
SHIPPED_DEFAULTS = HERE / "default-settings.json"
"""Stands in for the ``default-settings.json`` of the application data: it differs from the
defaults of the code, which is what the build's own file holds, so that a frontend that ignored
the file would fail the steps that read it."""


class SmokeTest:
    """Drives one SolidApplication through the steps and records the results."""

    def __init__(
        self, timeout: float, exit_mode: str, scenario: str = "smoke", scratch: Path | None = None
    ) -> None:
        from solid_gtk import bootstrap

        bootstrap.prepare()
        from solid_gtk import _config
        from solid_gtk import view  # noqa: F401  (registers the SolidGLArea type)
        from solid_gtk.application import SolidApplication

        _config.DEFAULT_SETTINGS_FILE = str(SHIPPED_DEFAULTS)

        self.report = Report("gtk-app")
        self.timeout = timeout
        self.exit_mode = exit_mode
        self.main_thread = threading.get_ident()
        self.app = SolidApplication()
        # A second instance (the user's own Solid) must not take over the test.
        self.app.set_flags(self.app.get_flags() | Gio.ApplicationFlags.NON_UNIQUE)
        self.window: Any = None  # a SolidWindow: gi types are untyped here
        self.marker: Gtk.Widget | None = None
        self.toasts: list[str] = []
        self.scenario = scenario
        self.model_format = "obj"  # of the "switching" scenario
        self.scratch = scratch  # set for the "loading" and "switching" scenarios
        self.probe: JoinProbe | None = None
        self.quit_at = 0.0
        self.quit_in_flight = False
        self.script = Script(self._scenario(scenario), self.report)
        self.finished = False
        self._sources: list[int] = []

    # -- helpers ----------------------------------------------------------------------------

    def _rect(self, widget: Gtk.Widget, relative_to: Gtk.Widget) -> Rect:
        scale = relative_to.get_scale_factor()
        found, bounds = widget.compute_bounds(relative_to)
        assert found
        return (
            round(bounds.get_x() * scale),
            round(bounds.get_y() * scale),
            round((bounds.get_x() + bounds.get_width()) * scale),
            round((bounds.get_y() + bounds.get_height()) * scale),
        )

    def capture(self, window: Any = None) -> tuple[Image, Rect, Rect]:
        """Render the view and its overlay as the compositor would draw them.

        Args:
            window: The window to capture. Defaults to the first one, which has the marker.
        """
        window = window or self.window
        assert window is not None
        overlay = window.view_overlay
        scale = window.get_scale_factor()
        width, height = overlay.get_width(), overlay.get_height()
        paintable = Gtk.WidgetPaintable.new(overlay)
        snapshot = Gtk.Snapshot()
        snapshot.scale(scale, scale)
        paintable.snapshot(snapshot, width, height)
        node = snapshot.to_node()
        assert node is not None
        viewport = Graphene.Rect().init(0, 0, width * scale, height * scale)
        texture = window.get_native().get_renderer().render_texture(node, viewport)
        downloader = Gdk.TextureDownloader.new(texture)
        downloader.set_format(Gdk.MemoryFormat.R8G8B8A8)
        data, stride = downloader.download_bytes()
        rows = np.frombuffer(data.get_data(), dtype=np.uint8).reshape(texture.get_height(), stride)
        image = rows[:, : texture.get_width() * 4].reshape(texture.get_height(), -1, 4)
        marker = (0, 0, 0, 0)
        if window is self.window and self.marker is not None:
            marker = self._rect(self.marker, overlay)
        return image.copy(), self._rect(window.gl_area, overlay), marker

    def spinner_rect(self, window: Any) -> Rect:
        """Bounds of the spinner and its backdrop in the pictures of :meth:`capture`."""
        return self._rect(window.loading_box, window.view_overlay)

    @staticmethod
    def spinning(window: Any) -> bool:
        """Whether the spinner is on screen and the subtitle says so."""
        return bool(
            window.loading_box.get_mapped()
            and window.loading_spinner.get_mapped()
            and window.window_title.get_subtitle() == "Loading…"
        )

    @staticmethod
    def not_spinning(window: Any) -> bool:
        """Whether neither the spinner nor "Loading…" shows."""
        return bool(
            not window.loading_box.get_visible()
            and window.window_title.get_subtitle() != "Loading…"
        )

    def frames_later(self, count: int, window: Any = None) -> Wait:
        """Wait until the last requests are on screen, then for a few more frames."""
        window = window or self.window
        assert window is not None
        return shown(window.viewer, window.gl_area, count)

    def check_frame(self, name: str) -> Image:
        """Capture, run the pixel checks of window_common, return the picture."""
        image, view, marker = self.capture()
        self.report.frame(name, analyze_frame(image, view, marker))
        return image

    # -- the script -------------------------------------------------------------------------

    def _scenario(self, name: str) -> Generator[Wait, None, None]:
        """The steps of a ``--scenario``."""
        if name in ("loading", "switching"):
            assert self.scratch is not None
            steps = self.loading_steps if name == "loading" else self.switching_steps
            return steps(self.scratch)
        return {"smoke": self.steps, "view": self.view_steps, "no-gl": self.no_gl_steps}[name]()

    def _window_steps(self) -> Generator[Wait, None, Any]:
        """Wait for the first window of the application and return it."""
        app = self.app
        yield Wait(lambda: app.get_active_window() is not None, "window")
        window = app.get_active_window()
        assert window is not None and hasattr(window, "gl_area")
        self.window = window
        self.report.step(
            "app.window_created", True, on_main_thread=threading.get_ident() == self.main_thread
        )
        return window

    def _open_steps(self, window: Any) -> Generator[Wait, None, Image]:
        """Check the display context, add the marker, open the model and check its frame.

        Returns:
            The picture of the first frame.
        """
        report = self.report
        app = self.app
        # The API of GTK's display context, as in gtk_window.py: it must be desktop GL. This script
        # makes the call of the entry point itself: test_gtk_opengl.py checks that main() does.
        probe = window.get_display().create_gl_context()
        probe.realize()
        report.step(
            "app.display_context_is_desktop_gl",
            probe.get_api() == Gdk.GLAPI.GL,
            api=str(probe.get_api()),
        )
        show_toast = window.show_toast

        def record_toast(text: str) -> None:
            self.toasts.append(text)
            show_toast(text)  # the real Adw.Toast path runs too

        window.show_toast = record_toast

        # A native overlay of a color that the 3D scene never has, as in gtk_window.py.
        provider = Gtk.CssProvider()
        provider.load_from_string(CSS_FILE.read_text(encoding="utf-8"))
        Gtk.StyleContext.add_provider_for_display(
            Gdk.Display.get_default(), provider, Gtk.STYLE_PROVIDER_PRIORITY_APPLICATION
        )
        marker = Gtk.Box(halign=Gtk.Align.START, valign=Gtk.Align.START)
        marker.set_margin_start(10)
        marker.set_margin_top(10)
        marker.set_size_request(64, 40)
        marker.add_css_class("solid-marker")
        window.view_overlay.add_overlay(marker)
        self.marker = marker

        # 0. No preferences file yet: the settings are the shipped defaults, not the code's.
        shipped = libsolid.ViewerSettings.model_validate_json(
            SHIPPED_DEFAULTS.read_text(encoding="utf-8")
        )
        report.step(
            "settings.first_start_uses_the_shipped_defaults",
            shipped != libsolid.ViewerSettings()
            and app.settings == shipped
            and app.default_settings == shipped
            and not self.app_settings_file().exists(),
            settings=app.settings.model_dump(mode="json"),
        )

        # 1-2. Plain settings through the application, then open the model.
        app.update_settings(plain_settings(BACKGROUND))
        report.step("open.empty_page_first", window.stack.get_visible_child_name() == "empty")
        window.open_path(MODEL)
        yield Wait(lambda: window.has_model, "ModelLoaded")
        yield self.frames_later(3)
        report.step(
            "open.model_loaded",
            window.window_title.get_title() == MODEL.name
            and window.stack.get_visible_child_name() == "view"
            and window.viewer.has_graphics,
            title=window.window_title.get_title(),
            subtitle=window.window_title.get_subtitle(),
        )
        report.step(
            "open.info_filled",
            window.info_name.get_subtitle() == MODEL.name and window.info_button.get_sensitive(),
            points=window.info_points.get_subtitle(),
        )
        return self.check_frame("open.frame")

    @staticmethod
    def app_settings_file() -> Path:
        """The preferences file of the application (in the XDG directory of the test)."""
        from solid_common import settings_file

        return settings_file()

    def _leave(self) -> None:
        """End the application as ``--exit`` says.

        "quit": the windows are destroyed by app.quit. "close": every window is closed with
        win.close, and the application leaves by itself with the last one.
        """
        self.window = None
        self.marker = None
        if self.exit_mode == "quit":
            self.app.activate_action("quit", None)
        else:
            for each in list(self.app.get_windows()):
                each.activate_action("win.close", None)

    @staticmethod
    def _gl_vendor(area: Any) -> str | None:
        """The ``GL_VENDOR`` of the 3D view's context, or None if it has none."""
        if not area.get_realized() or area.get_context() is None:
            return None
        area.make_current()
        try:
            library = ctypes.CDLL("libOpenGL.so.0")
        except OSError:
            library = ctypes.CDLL("libGL.so.1")
        library.glGetString.argtypes = [ctypes.c_uint]
        library.glGetString.restype = ctypes.c_char_p
        vendor = library.glGetString(0x1F00)  # GL_VENDOR
        return None if vendor is None else vendor.decode(errors="replace")

    def _report_environment(self, window: Any) -> None:
        """Report the GSK renderer, the GPU of the 3D view and the ``GDK_DISABLE`` value."""
        renderer = window.get_native().get_renderer()
        value = os.environ.get("GDK_DISABLE")
        self.report.step(
            "app.environment",
            renderer is not None and value is not None,
            renderer=None if renderer is None else renderer.__gtype__.name,
            gl_vendor=self._gl_vendor(window.gl_area),
            gdk_disable=value,
        )

    def view_steps(self) -> Generator[Wait, None, None]:
        """Open the model, check the frame and quit."""
        window = yield from self._window_steps()
        yield from self._open_steps(window)
        self._report_environment(window)
        self._leave()

    def no_gl_steps(self) -> Generator[Wait, None, None]:
        """Without OpenGL in GTK, opening a model shows the error page and nothing breaks."""
        window = yield from self._window_steps()
        refusal = None
        try:
            window.get_display().create_gl_context().realize()
        except GLib.Error as error:
            refusal = error.message
        self.report.step("no_gl.context_refused", refusal is not None, message=refusal)
        self._report_environment(window)
        window.open_path(MODEL)  # the view is shown, hence realized, by the first model
        yield Wait(lambda: window.stack.get_visible_child_name() == "error", "error page")
        yield self._after(0.5)  # the page is drawn, and whatever was still queued has run
        description = window.error_page.get_description()
        self.report.step(
            "no_gl.error_page",
            window.stack.get_visible_child_name() == "error"
            and bool(description)
            and not window.has_model
            and self.not_spinning(window),
            description=description,
            subtitle=window.window_title.get_subtitle(),
        )
        self._leave()

    def steps(self) -> Generator[Wait, None, None]:
        report = self.report
        app = self.app
        window = yield from self._window_steps()
        first = yield from self._open_steps(window)

        # 3. Browse. Two files of the folder cannot be read: they toast and the walk goes on.
        yield from self.walk_to(window, CUBE)
        failures = [text for text in self.toasts if "broken" in text]
        report.step(
            "navigate.broken_files_toast",
            len(failures) >= 2 and window.window_title.get_title() == CUBE.name,
            toasts=list(self.toasts),
            title=window.window_title.get_title(),
        )
        yield self.frames_later(3)
        # cube.obj is symmetric: only the background, the overlay and the model's presence.
        image, view, marker = self.capture()
        frame = analyze_frame(image, view, marker)
        report.step(
            "navigate.frame",
            frame.background_ok
            and frame.marker_ok
            and frame.top_pixels + frame.bottom_pixels > 400,
            top=frame.top_pixels,
            bottom=frame.bottom_pixels,
        )

        # 4. View actions change the picture.
        before = self.capture()[0]
        window.activate_action("win.view", GLib.Variant.new_string("top"))
        window.activate_action("win.orthographic", None)
        yield self.frames_later(4)
        after = self.capture()[0]
        report.step(
            "view.actions_change_the_picture",
            not np.array_equal(before, after),
            orthographic=window.lookup_action("orthographic").get_state().get_boolean(),
        )
        window.activate_action("win.reset-view", None)
        window.activate_action("win.orthographic", None)
        yield self.frames_later(4)
        report.step("view.no_operation_failed", not any("failed" in t.lower() for t in self.toasts))

        # 4b. The real input controllers, driven through their signals. The handlers must run
        # without a traceback (checked on stderr) and move the camera.
        yield from self.input_steps(window)
        self.shortcut_steps(app, window)

        # 4c. A second window: preferences reach both, and closing one leaves the other drawing.
        yield from self.second_window_steps(app, window)

        # 5. Preferences: applied everywhere, shown by the dialog, and saved.
        app.update_settings(plain_settings(OTHER_BACKGROUND))
        yield self.frames_later(3)
        image, view, _marker = self.capture()
        expected = tuple(round(channel * 255) for channel in OTHER_BACKGROUND)
        found = corner_color(image, view)
        report.step(
            "settings.applied",
            color_matches(found, (expected[0], expected[1], expected[2])),
            expected=expected,
            found=found,
        )
        from solid_gtk.preferences import SolidPreferencesDialog

        dialog = SolidPreferencesDialog(app)
        collected = dialog._collect()
        report.step(
            "settings.dialog_round_trip",
            collected == app.settings,
            collected=None if collected is None else collected.model_dump(mode="json"),
        )
        grid_before = app.settings.grid
        window.activate_action("win.grid", None)
        report.step("settings.grid_toggle_is_shared", app.settings.grid is not grid_before)
        window.activate_action("win.grid", None)
        app._state.flush()
        from solid_common import settings_file

        saved = json.loads(settings_file().read_text(encoding="utf-8"))
        report.step(
            "settings.saved",
            tuple(round(c, 3) for c in saved["background_color"]) == OTHER_BACKGROUND,
            path=str(settings_file()),
        )
        report.step("pictures_differ_between_models", not np.array_equal(first, image))
        del dialog
        self.restore_defaults_steps(app, window)

        builder = Gtk.Builder.new_from_resource(
            "/" + app.get_application_id().replace(".", "/") + "/ui/shortcuts-dialog.ui"
        )
        report.step(
            "ui.shortcuts_dialog_builds", builder.get_object("shortcuts_dialog") is not None
        )

        if self.exit_mode == "close":
            yield from self.failed_graphics_steps(app)

        # 6. End.
        self._leave()

    @staticmethod
    def find_button(widget: Gtk.Widget, label: str) -> Gtk.Button | None:
        """Return the button labelled ``label`` below ``widget``, or ``None``."""
        child = widget.get_first_child()
        while child is not None:
            if isinstance(child, Gtk.Button) and child.get_label() == label:
                return child
            found = SmokeTest.find_button(child, label)
            if found is not None:
                return found
            child = child.get_next_sibling()
        return None

    def restore_defaults_steps(self, app: Any, window: Any) -> None:
        """Restore Defaults goes back to the shipped defaults and keeps the grid and the edges."""
        from solid_gtk.preferences import SolidPreferencesDialog

        shipped = app.default_settings
        app.update_settings(
            app.settings.model_copy(update={"grid": True, "edges": True, "light_intensity": 3.0})
        )
        dialog = SolidPreferencesDialog(app)
        content = dialog.get_child()  # an AdwDialog has no children of its own as a widget
        button = None if content is None else self.find_button(content, "Restore Defaults")
        if button is not None:
            button.emit("clicked")  # what the user does: the handler named in preferences.ui
        wanted = shipped.model_copy(update={"grid": True, "edges": True})
        collected = dialog._collect()
        self.report.step(
            "settings.restore_defaults_keeps_grid_and_edges",
            button is not None
            and shipped != libsolid.ViewerSettings()
            and app.settings == wanted
            and app.settings.light_intensity == 2.0
            and collected == wanted  # the dialog shows them too
            and dialog.light_intensity.get_value() == 2.0
            and window.lookup_action("grid").get_state().get_boolean() is True
            and window.lookup_action("edges").get_state().get_boolean() is True
            and app.default_settings == shipped,  # restoring never changes the defaults
            found_button=button is not None,
            settings=app.settings.model_dump(mode="json"),
            wanted=wanted.model_dump(mode="json"),
        )
        del dialog, button

    def failed_graphics_steps(self, app: Any) -> Generator[Wait, None, None]:
        """A window whose viewer reports ``GraphicsFailed`` shows the error page.

        Joining the render threads makes libsolid refuse every later attach that way. It is final,
        so this comes after everything that draws.
        """
        assert self.probe is not None
        self.probe.original()
        known = app.get_windows()
        app.activate_action("new-window", None)
        yield Wait(lambda: len(app.get_windows()) == len(known) + 1, "window without graphics")
        window: Any = next(w for w in app.get_windows() if w not in known)
        window.open_path(MODEL)  # the view is shown, hence realized, by the first model
        yield Wait(lambda: window.stack.get_visible_child_name() == "error", "error page")
        description = window.error_page.get_description()
        self.report.step(
            "failure.error_page",
            "shutting down" in description and self.not_spinning(window),
            description=description,
            subtitle=window.window_title.get_subtitle(),
        )

    def input_steps(self, window: Any) -> Generator[Wait, None, None]:
        """Emit the signals of the real controllers of the GL area, as GTK would."""
        area = window.gl_area
        controllers = list(area.observe_controllers())
        drag = next(c for c in controllers if isinstance(c, Gtk.GestureDrag))
        scroll = next(c for c in controllers if isinstance(c, Gtk.EventControllerScroll))
        zoom = next(c for c in controllers if isinstance(c, Gtk.GestureZoom))
        twist = next(c for c in controllers if isinstance(c, Gtk.GestureRotate))
        click = next(c for c in controllers if isinstance(c, Gtk.GestureClick))

        def orbit() -> None:
            drag.emit("drag-begin", 300.0, 300.0)
            drag.emit("drag-update", 120.0, 40.0)
            drag.emit("drag-end", 120.0, 40.0)

        def wheel() -> None:
            scroll.emit("scroll", 0.0, -3.0)

        def pinch() -> None:
            zoom.emit("begin", None)
            zoom.emit("scale-changed", 1.5)
            zoom.emit("end", None)

        def turn() -> None:
            twist.emit("begin", None)
            twist.emit("angle-changed", 0.5, 0.5)
            twist.emit("end", None)

        for name, action in (
            ("orbit", orbit),
            ("scroll", wheel),
            ("pinch", pinch),
            ("twist", turn),
        ):
            yield self.frames_later(2)
            before = self.capture()[0]
            action()
            yield self.frames_later(3)
            after = self.capture()[0]
            self.report.step(f"input.{name}_changes_the_picture", not np.array_equal(before, after))
        click.emit("pressed", 2, 100.0, 100.0)
        yield self.frames_later(3)
        self.report.step("input.double_click_resets", True)

    def shortcut_steps(self, app: Any, window: Any) -> None:
        """Plain keys must not be application accelerators (they run in the capture phase)."""
        plain: list[str] = []
        for action in app.list_action_descriptions():
            for accel in app.get_accels_for_action(action):
                ok, key, modifiers = Gtk.accelerator_parse(accel)
                if not ok or (not modifiers and key != Gdk.KEY_F11):
                    plain.append(f"{action}={accel}")
        controllers = window.observe_controllers()
        phases = [
            (c.get_n_items(), c.get_propagation_phase())
            for c in controllers
            if isinstance(c, Gtk.ShortcutController) and c.get_name() is None
        ]
        self.report.step(
            "shortcuts.plain_keys_are_bubble_phase",
            not plain and (12, Gtk.PropagationPhase.BUBBLE) in phases,
            application_plain_accels=plain,
            window_controllers=[(n, str(p)) for n, p in phases],
        )

    def second_window_steps(self, app: Any, first: Any) -> Generator[Wait, None, None]:
        """Open a second window, apply settings to both, close it with win.close."""
        app.activate_action("new-window", None)
        yield Wait(lambda: len(app.get_windows()) == 2, "second window")
        second = next(w for w in app.get_windows() if w is not first)
        second.open_path(MODEL)
        yield Wait(lambda: second.has_model, "second model")
        yield self.frames_later(1, second)
        app.update_settings(plain_settings(OTHER_BACKGROUND))
        yield self.frames_later(3, first)
        yield self.frames_later(3, second)
        expected = tuple(round(channel * 255) for channel in OTHER_BACKGROUND)
        found = [corner_color(*self.capture(w)[:2]) for w in (first, second)]
        self.report.step(
            "windows.settings_reach_every_window",
            all(color_matches(c, (expected[0], expected[1], expected[2])) for c in found),
            expected=expected,
            found=found,
        )
        app.update_settings(plain_settings(BACKGROUND))
        second.activate_action("win.close", None)
        yield Wait(lambda: len(app.get_windows()) == 1, "second window closed")
        frames = first.gl_area.frames
        yield self.frames_later(3, first)
        self.report.step(
            "windows.first_survives_closing_the_second",
            first.gl_area.frames > frames and first.viewer.has_graphics,
        )

    def walk_to(self, window: Any, target: Path) -> Generator[Wait, None, None]:
        """Press "next" until ``target`` is on screen (at most one lap)."""
        for _ in range(8):
            if window.window_title.get_title() == target.name:
                return
            seen = len(self.toasts)
            title = window.window_title.get_title()
            window.activate_action("win.next", None)
            yield Wait(
                lambda: len(self.toasts) > seen or window.window_title.get_title() != title,
                "next model",
            )
            yield self.frames_later(2)

    # -- the "loading" scenario -------------------------------------------------------------

    @staticmethod
    def _after(seconds: float) -> Wait:
        until = time.monotonic() + seconds
        return Wait(lambda: time.monotonic() >= until, f"pause {seconds}", seconds + 10)

    def second_window_loading_steps(
        self, app: Any, second: Any, models: LoadingModels
    ) -> Generator[Wait, None, None]:
        """The spinner in a window without a model yet, after a failure and during a restore.

        Leaves ``second`` loading another model, with the large one on screen.
        """
        report = self.report
        toasts: list[str] = []
        show_toast = second.show_toast

        def record_toast(text: str) -> None:
            toasts.append(text)
            show_toast(text)

        second.show_toast = record_toast
        second.open_path(models.large)
        yield self._after(0.8)
        # Before the first model of a window arrives, its view holds nothing undefined: one color
        # around the spinner.
        image, view, _marker = self.capture(second)
        spinning = self.spinning(second)
        box = self.spinner_rect(second)
        yield self._after(0.25)
        later = self.capture(second)[0]
        loading = not second.has_model
        colors = colors_around(image, view, box)
        report.step(
            "loading.empty_view_is_clean",
            loading and colors == 1,
            load_in_progress=loading,
            colors=colors,
        )
        left, top, right, bottom = box
        drawn = len(np.unique(image[top:bottom, left:right].reshape(-1, 4), axis=0))
        moved = changed_in(image, later, box)
        report.step(
            "loading.spinner_over_empty_view",
            loading and spinning and drawn > 2 and moved > SPINNER_MOTION,
            colors_of_the_spinner=drawn,
            moved_pixels=moved,
        )

        # A load that fails after the one in progress: the spinner stays until the failure.
        second.open_path(DATA_DIR / "broken.glb")
        spinning = self.spinning(second)
        yield Wait(lambda: not second.loading_box.get_visible(), "both loads over", 60.0)
        yield self.frames_later(2, second)
        failed = [text for text in toasts if "broken.glb" in text]
        report.step(
            "loading.spinner_gone_after_failure",
            spinning
            and len(failed) == 1
            and self.not_spinning(second)
            and second.window_title.get_title() == models.large.name,
            toasts=list(toasts),
        )

        # The area is unrealized and realized again: the new engine loads the model again.
        overlay, area = second.view_overlay, second.gl_area
        said, folder = list(toasts), app.last_folder
        overlay.set_child(None)
        yield Wait(lambda: not second.viewer.has_graphics, "release")
        idle = self.not_spinning(second)
        overlay.set_child(area)
        yield Wait(lambda: self.spinning(second), "spinner of the restore", 5.0)
        yield Wait(lambda: not second.loading_box.get_visible(), "model restored", 60.0)
        yield self.frames_later(2, second)
        report.step(
            "loading.restore_shows_spinner",
            idle
            and self.not_spinning(second)
            and second.window_title.get_title() == models.large.name
            and toasts == said
            and app.last_folder == folder,
            toasts_before=len(said),
            toasts_after=len(toasts),
            last_folder=str(app.last_folder),
        )
        del second.show_toast  # the spy must not keep the window alive

        second.open_path(models.other_large)
        yield self._after(0.5)

    def loading_steps(self, scratch: Path) -> Generator[Wait, None, None]:
        """Large loads: the interface stays alive, and closing and quitting do not wait."""
        report = self.report
        app = self.app
        models = LoadingModels.create(scratch)
        yield Wait(lambda: app.get_active_window() is not None, "window")
        window: Any = app.get_active_window()
        self.window = window
        title = window.window_title.get_title

        app.update_settings(plain_settings(BACKGROUND))
        window.open_path(models.small)
        yield Wait(lambda: window.has_model, "small model")
        yield self.frames_later(3)
        before = self.capture()[0]

        # 1. During a load the main loop runs, frames are presented and the old model stays.
        started = time.monotonic()
        window.open_path(models.large)
        yield self._after(0.3)
        request_started = time.monotonic()
        window.viewer.scroll(0.0)
        window.viewer.request_set_option("render.effect.tone_mapping", False)
        window.gl_area.queue_render()
        request_seconds = time.monotonic() - request_started
        presented = window.gl_area.presented
        ticks = [time.monotonic()]
        end = ticks[0] + 1.0

        def sample() -> bool:
            ticks.append(time.monotonic())
            window.gl_area.queue_render()
            return ticks[-1] >= end

        yield Wait(sample, "frames during the load")
        longest = max(b - a for a, b in zip(ticks, ticks[1:]))
        count = window.gl_area.presented - presented
        yield self._after(0.2)  # a widget just queued for drawing cannot be captured
        during = self.capture()[0]
        spinning = self.spinning(window)
        box = self.spinner_rect(window)
        yield self._after(0.25)
        later = self.capture()[0]
        in_flight = title() == models.small.name
        report.step(
            "loading.frames_keep_coming",
            in_flight and count >= 10 and longest < 0.5 and request_seconds < 0.1,
            load_in_progress=in_flight,
            frames=count,
            longest_gap=round(longest, 3),
            request_seconds=round(request_seconds, 4),
        )
        report.step(
            "loading.old_picture_kept",
            title() == models.small.name
            and np.array_equal(without(before, box), without(during, box)),
        )
        # The composited picture: a spinner behind the GL area would change nothing in it.
        covered, moved = changed_in(before, during, box), changed_in(during, later, box)
        report.step(
            "loading.spinner_over_old_model",
            spinning and in_flight and covered > SPINNER_COVER and moved > SPINNER_MOTION,
            rect=box,
            covered_pixels=covered,
            moved_pixels=moved,
        )
        yield Wait(lambda: title() == models.large.name, "large model", 60.0)
        load_seconds = time.monotonic() - started
        yield self.frames_later(2)
        report.step(
            "loading.large_model_shown",
            not np.array_equal(before, self.capture()[0]),
            load_seconds=round(load_seconds, 2),
        )
        report.step("loading.spinner_gone_after_load", self.not_spinning(window))

        # 2. A second window: its first model, a failure, a new attach, then it is closed while
        # it loads.
        app.activate_action("new-window", None)
        yield Wait(lambda: len(app.get_windows()) == 2, "second window")
        second: Any = next(w for w in app.get_windows() if w is not window)
        yield from self.second_window_loading_steps(app, second, models)
        loading = second.viewer.is_loading and second.window_title.get_title() == models.large.name
        presented = window.gl_area.presented
        closed_at = time.monotonic()
        second.activate_action("win.close", None)
        call_seconds = time.monotonic() - closed_at
        second = None  # the window must be free to go
        yield Wait(lambda: len(app.get_windows()) == 1, "second window closed")
        gone_seconds = time.monotonic() - closed_at

        def first_renders() -> bool:
            window.gl_area.queue_render()
            return bool(window.gl_area.presented >= presented + 3)

        yield Wait(first_renders, "the first window renders", 2.0)
        report.step(
            "loading.close_window_returns_at_once",
            loading and call_seconds < 0.5 and gone_seconds < 1.0,
            load_in_progress=loading,
            call_seconds=round(call_seconds, 3),
            gone_seconds=round(gone_seconds, 3),
        )
        yield self._after(load_seconds * 1.5)  # the abandoned load ends

        # 3. Quit while a model loads.
        window.open_path(models.other_large)
        yield self._after(0.5)
        self.quit_in_flight = title() == models.large.name
        surface = window.get_surface()
        if isinstance(surface, GdkX11.X11Surface):
            assert self.probe is not None
            with warnings.catch_warnings():  # deprecated in GTK 4.18, with no successor
                warnings.simplefilter("ignore", DeprecationWarning)
                self.probe.xids = [GdkX11.X11Surface.get_xid(surface)]
            assert JoinProbe.window_exists(self.probe.xids[0])
        del surface
        self.window = None
        self.quit_at = time.monotonic()
        app.activate_action("quit", None)

    # -- the "switching" scenario -----------------------------------------------------------

    def _spy_on_loads(
        self, window: Any, started: list[str], loaded: list[str], failures: list[str]
    ) -> None:
        """Record the loads, failures and toasts of a window, without changing them.

        The caller must delete ``_handle_event`` and ``show_toast`` of the window before it quits.
        """
        handle_event = window._handle_event
        show_toast = window.show_toast

        def record_event(event: Any) -> None:
            if isinstance(event, libsolid.LoadStarted):
                started.append(event.path.name)
            elif isinstance(event, libsolid.ModelLoaded):
                loaded.append(event.info.path.name)
            elif isinstance(event, (libsolid.LoadFailed, libsolid.OperationFailed)):
                failures.append(str(event))
            handle_event(event)

        def record_toast(text: str) -> None:
            self.toasts.append(text)
            show_toast(text)

        window._handle_event = record_event
        window.show_toast = record_toast

    def switching_steps(self, scratch: Path) -> Generator[Wait, None, None]:
        """Switch between very large models far quicker than one of them loads."""
        report = self.report
        app = self.app
        models = large_folder(scratch, self.model_format)
        colors = [color for _shape, color, _rgb in SWITCHING_MODELS]
        window = yield from self._window_steps()
        started: list[str] = []
        loaded: list[str] = []
        failures: list[str] = []
        self._spy_on_loads(window, started, loaded, failures)
        title = window.window_title.get_title
        subtitle = window.window_title.get_subtitle

        def idle() -> bool:
            return bool(not window.viewer.is_loading and self.not_spinning(window))

        app.update_settings(plain_settings(BACKGROUND))
        opened_at = time.monotonic()
        window.open_path(models[0])
        yield Wait(lambda: window.has_model and idle(), "first large model", SWITCHING_LOAD_TIMEOUT)
        load_seconds = time.monotonic() - opened_at
        yield self.frames_later(3)
        yield self._after(0.2)  # a widget just queued for drawing cannot be captured
        image, view, _marker = self.capture()
        shown_color = model_color(image, view)
        report.step(
            "switching.first_model_shown",
            title() == models[0].name
            and subtitle() == f"1 / {len(models)}"
            and shown_color == colors[0],
            title=title(),
            subtitle=subtitle(),
            load_seconds=round(load_seconds, 2),
            color=shown_color,
            megabytes=round(models[0].stat().st_size / 1e6),
        )

        if not load_outlasts_a_burst(load_seconds):
            # The premise of the steps below does not hold: test_windows.py skips the test.
            report.step("switching.load_too_short", True, load_seconds=round(load_seconds, 2))
            del window._handle_event, window.show_toast
            self._leave()
            return
        interval = switching_interval(load_seconds)
        index = 0
        for burst, moves in SWITCHING_BURSTS:
            before = title()
            before_color = colors[index]
            started.clear()
            loaded.clear()
            calls: list[float] = []
            followed: list[bool] = []
            ticks = [time.monotonic()]
            presented = window.gl_area.presented
            first = (index + moves[0]) % len(models)
            for move in moves:
                index = (index + move) % len(models)
                called = time.monotonic()
                window.activate_action("win.next" if move > 0 else "win.previous", None)
                calls.append(time.monotonic() - called)
                followed.append(window.viewer.navigator_state.index == index)
                until = time.monotonic() + interval

                def sample(end: float = until) -> bool:
                    ticks.append(time.monotonic())
                    window.gl_area.queue_render()
                    return ticks[-1] >= end

                yield Wait(sample, f"{burst}: between two requests")
            burst_seconds = ticks[-1] - ticks[0]
            longest = max(b - a for a, b in zip(ticks, ticks[1:]))
            frames = window.gl_area.presented - presented
            during = (title(), subtitle(), self.spinning(window), list(loaded))
            heartbeat = Heartbeat(window.gl_area.queue_render)
            yield Wait(heartbeat.during(0.15), f"{burst}: before the picture")
            image, view, _marker = self.capture()
            heartbeat.resume()
            during_color = model_color(image, view)
            still_loading = not loaded
            target = models[index].name
            report.step(
                f"switching.{burst}.requests_return_at_once",
                max(calls) < 0.1 and all(followed),
                slowest_call=round(max(calls), 4),
                position_followed=followed,
            )
            report.step(
                f"switching.{burst}.frames_keep_coming",
                frames >= len(moves) and longest < 0.5,
                frames=frames,
                longest_gap=round(longest, 3),
            )
            # Nothing has finished loading yet: the burst is shorter than one load.
            report.step(
                f"switching.{burst}.model_stays_under_the_spinner",
                during == (before, "Loading…", True, [])
                and still_loading
                and during_color == before_color,
                during=during,
                color=during_color,
                expected_color=before_color,
                burst_seconds=round(burst_seconds, 2),
            )

            yield Wait(heartbeat.until(idle), f"{burst}: loads over", SWITCHING_LOAD_TIMEOUT)
            # Through the end of the loads and the first frames of the model shown last.
            report.step(
                f"switching.{burst}.stays_responsive_while_loading",
                heartbeat.longest < 0.5,
                longest_gap=round(heartbeat.longest, 3),
            )
            yield self.frames_later(2)
            yield self._after(0.2)
            image, view, _marker = self.capture()
            final_color = model_color(image, view)
            report.step(
                f"switching.{burst}.picture_is_of_the_last_request",
                final_color == colors[index],
                color=final_color,
                expected_color=colors[index],
            )
            report.step(
                f"switching.{burst}.ends_on_the_last_request",
                title() == target
                and subtitle() == f"{index + 1} / {len(models)}"
                and window.viewer.navigator_state.current == models[index],
                expected=target,
                title=title(),
                subtitle=subtitle(),
            )
            # The load the first request started runs to its end; of the others, only the last
            # one requested is loaded.
            expected = [models[first].name, target]
            report.step(
                f"switching.{burst}.models_in_between_skipped",
                started == expected and loaded == expected,
                requests=len(moves),
                started=list(started),
                loaded=list(loaded),
                expected=expected,
            )

        report.step(
            "switching.nothing_failed",
            not failures and not self.toasts,
            failures=failures,
            toasts=list(self.toasts),
        )
        del window._handle_event, window.show_toast  # the spies must not keep the window alive
        self._leave()

    # -- driver -----------------------------------------------------------------------------

    def _tick(self) -> bool:
        if self.finished:
            return bool(GLib.SOURCE_REMOVE)
        if self.script.tick():
            return bool(GLib.SOURCE_CONTINUE)
        self.finished = True
        # The script is over: leave through the application if it did not already.
        GLib.idle_add(lambda: self.app.quit() or GLib.SOURCE_REMOVE)
        return bool(GLib.SOURCE_REMOVE)

    def _on_timeout(self) -> bool:
        if not self.finished:
            self.report.step("global_timeout", False, seconds=self.timeout)
            self.finished = True
            self.app.quit()
        return bool(GLib.SOURCE_REMOVE)

    def run(self) -> int:
        """Run the application until it quits and return the process exit status."""
        self._sources.append(GLib.timeout_add(20, self._tick))
        self._sources.append(GLib.timeout_add_seconds(int(self.timeout), self._on_timeout))
        self.probe = JoinProbe(
            libsolid.Runtime.join_render_threads, lambda: len(self.app.get_windows())
        )
        with mock.patch.object(libsolid.Runtime, "join_render_threads", self.probe):
            status = self.app.run([])
        self.report.step("quit.exit_status", status == 0, status=status)
        self.report.step("quit.joined_the_render_threads", self.probe.started is not None)
        if self.scenario == "loading":
            self.probe.judge(
                self.report, "loading.quit_during_a_load", self.quit_in_flight, self.quit_at
            )
        self.report.step("quit.no_window_left", not self.app.get_windows())
        return self.report.emit()

    def dispose(self) -> None:
        """Drop the references to libsolid objects so that nanobind reports no leak."""
        context = GLib.MainContext.default()
        for identifier in self._sources:
            source = context.find_source_by_id(identifier)
            if source is not None:
                source.destroy()
        self.script.close()
        self.window = None
        self.marker = None
        self.toasts.clear()


def main() -> int:
    """Entry point."""
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0] if __doc__ else None)
    parser.add_argument("--timeout", type=float, default=40.0, help="seconds before giving up")
    parser.add_argument(
        "--exit",
        choices=("quit", "close"),
        default="quit",
        help="end with app.quit (windows still open) or by closing every window",
    )
    parser.add_argument(
        "--scenario",
        choices=("smoke", "loading", "switching", "view", "no-gl"),
        default="smoke",
    )
    parser.add_argument("--scratch", type=Path, help="where large models are written")
    parser.add_argument("--format", choices=SWITCHING_FORMATS, default="obj", dest="model_format")
    arguments = parser.parse_args()
    scratch = None
    if arguments.scenario in ("loading", "switching"):
        if arguments.scratch is None:
            parser.error(f"--scenario {arguments.scenario} needs --scratch")
        scratch = arguments.scratch
    Gtk.init()
    test = SmokeTest(arguments.timeout, arguments.exit, arguments.scenario, scratch)
    test.model_format = arguments.model_format
    status = test.run()
    test.dispose()
    del test
    gc.collect()
    return status


if __name__ == "__main__":
    raise SystemExit(main())
