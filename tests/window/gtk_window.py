"""GTK4 window test: libsolid rendering from Python into a Gtk.GLArea, then self-closing.

Run by test_windows.py in its own process. The layout is in gtk_window.ui and gtk_window.css.
Steps (see spikes/PLAN.md, "Window tests"):

1. create the GL context (desktop GL 3.2+, depth buffer) and attach graphics in ``realize``;
2. wire the notifier to ``GLib.idle_add`` and ask for the asymmetric model;
3. receive ``ModelLoaded`` on the GUI thread without any user input, and see a frame presented
   after it;
4. capture the composited window with a native overlay widget over the 3D view;
5. check the background, the overlay and the model orientation in the pixels;
6. resize the window and check the new frame;
7. release the graphics, recreate the view and check that the model comes back;
8. close with the context current in ``release_graphics``; the release completes, the render
   threads are joined while the display exists; exit status 0.

Extra step: ``ViewerSettings.to_options()`` applied with ``Viewer.request_set_option``, the same
settings as the Qt app applies with ``SolidView.setOption``.
"""

from __future__ import annotations

import argparse
import gc
import os
import threading
from collections.abc import Generator
from pathlib import Path

import gi

gi.require_version("Gtk", "4.0")
gi.require_version("Gdk", "4.0")
gi.require_version("Graphene", "1.0")

# NVIDIA needs GTK's display context to be desktop GL. Set before the import of Gtk, which
# initializes GTK. Inline: this script also runs in builds without solid_gtk.
os.environ["GDK_DISABLE"] = "gles-api"

import numpy as np  # noqa: E402
from gi.repository import Gdk, GLib, Graphene, Gtk  # noqa: E402

import libsolid  # noqa: E402
from window_common import (  # noqa: E402
    BACKGROUND,
    MODEL,
    OTHER_BACKGROUND,
    Image,
    Rect,
    Report,
    Script,
    Wait,
    analyze_frame,
    color_matches,
    corner_color,
    current_gl_backend,
    plain_settings,
    shown,
)

HERE = Path(__file__).resolve().parent
UI_FILE = HERE / "gtk_window.ui"
CSS_FILE = HERE / "gtk_window.css"
RESIZED = (520, 380)


class SolidGLArea(Gtk.GLArea):  # type: ignore[misc]
    """A GLArea drawing a libsolid Viewer. Its properties are set in gtk_window.ui."""

    __gtype_name__ = "SolidGLArea"

    def __init__(self) -> None:
        super().__init__()
        self.set_required_version(3, 2)
        self.viewer: libsolid.Viewer | None = None
        self.frames = 0
        self.presented = 0  # renders that showed a frame of the viewer
        self.pixel_size = (0, 0)
        self.attach_error: str | None = None
        self.release_context_current: bool | None = None
        self.gl_version: tuple[int, int] = (0, 0)
        self.backend = "none"
        self.connect("realize", self._on_realize)
        self.connect("unrealize", self._on_unrealize)
        self.connect("resize", self._on_resize)
        self.connect("render", self._on_render)

    def _on_realize(self, area: Gtk.GLArea) -> None:
        area.make_current()
        error = area.get_error()
        if error is not None:
            self.attach_error = f"GL context error: {error.message}"
            return
        context = area.get_context()
        self.gl_version = tuple(context.get_version())  # type: ignore[assignment]
        self.backend = current_gl_backend()
        viewer = self.viewer
        assert viewer is not None
        if viewer.graphics_error is not None:
            self.attach_error = f"graphics failed: {viewer.graphics_error}"
            return
        if viewer.has_graphics and not viewer.release_requested:
            return
        try:
            viewer.attach_graphics(libsolid.GlBackend.AUTO)
        except libsolid.Error as error:
            self.attach_error = f"attach_graphics: {error}"

    def _on_resize(self, area: Gtk.GLArea, width: int, height: int) -> None:
        # The signal reports device pixels, scale factor included.
        self.pixel_size = (width, height)
        assert self.viewer is not None
        self.viewer.request_resize(width, height)

    def _on_render(self, area: Gtk.GLArea, context: Gdk.GLContext) -> bool:
        assert self.viewer is not None
        if self.viewer.present_frame():
            self.presented += 1
        self.frames += 1
        if self.viewer.needs_redraw:
            area.queue_render()
        return True

    def _on_unrealize(self, area: Gtk.GLArea) -> None:
        # The class handler destroys the context after this one: make it current first.
        area.make_current()
        self.release_context_current = Gdk.GLContext.get_current() is not None
        if self.viewer is not None:
            self.viewer.release_graphics()  # does nothing without graphics


class App:
    """Drives the window through the steps and records the results."""

    def __init__(self, timeout: float) -> None:
        self.report = Report("gtk")
        self.timeout = timeout
        self.main_thread = threading.get_ident()
        self.loop = GLib.MainLoop()
        self.viewer = libsolid.Viewer()
        self.events: list[libsolid.ViewerEvent] = []
        self.loaded: list[libsolid.ModelLoaded] = []
        self.loaded_threads: list[tuple[bool, bool]] = []
        self.presented_at_load = 0
        self.closing_area: SolidGLArea | None = None
        self._destroyed = False
        self._sources: list[int] = []

        provider = Gtk.CssProvider()
        provider.load_from_string(CSS_FILE.read_text(encoding="utf-8"))
        # Registered once the display exists: Gtk.init() has run on import of Gtk4.
        display = Gdk.Display.get_default()
        if display is None:
            raise RuntimeError("no display")
        Gtk.StyleContext.add_provider_for_display(
            display, provider, Gtk.STYLE_PROVIDER_PRIORITY_APPLICATION
        )

        builder = Gtk.Builder()
        builder.add_objects_from_file(str(UI_FILE), ["window"])
        self.window: Gtk.Window = builder.get_object("window")
        self.overlay: Gtk.Overlay = builder.get_object("overlay")
        self.marker: Gtk.Widget = builder.get_object("marker")
        self.area: SolidGLArea | None = builder.get_object("gl_area")
        assert self.area is not None
        self.area.viewer = self.viewer
        # GTK4 emits "destroy" only when the last reference is dropped; "unrealize" tells that
        # the window (and the GLArea inside, first) is gone.
        self._unrealize_handler = self.window.connect("unrealize", self._on_window_unrealized)

        self._script = Script(self.script(), self.report)
        self._finished = False

    def _on_window_unrealized(self, _window: Gtk.Window) -> None:
        self._destroyed = True
        GLib.idle_add(self._quit)

    # -- notifier ---------------------------------------------------------------------------

    def notify(self) -> None:
        """Viewer notifier: any thread; only schedules the draining on the GUI thread."""
        GLib.idle_add(self._drain)

    def _drain(self) -> bool:
        on_gui = GLib.MainContext.default().is_owner() and threading.get_ident() == self.main_thread
        for event in self.viewer.drain_events():
            self.events.append(event)
            if isinstance(event, libsolid.ModelLoaded):
                self.loaded.append(event)
                self.loaded_threads.append((on_gui, True))
                if self.area is not None:
                    self.presented_at_load = self.area.presented
                    self.area.queue_render()
        if self.viewer.needs_redraw and self.area is not None:
            self.area.queue_render()
        return GLib.SOURCE_REMOVE

    # -- capture ----------------------------------------------------------------------------

    def _rect(self, widget: Gtk.Widget) -> Rect:
        scale = self.window.get_scale_factor()
        found, bounds = widget.compute_bounds(self.overlay)
        assert found
        return (
            round(bounds.get_x() * scale),
            round(bounds.get_y() * scale),
            round((bounds.get_x() + bounds.get_width()) * scale),
            round((bounds.get_y() + bounds.get_height()) * scale),
        )

    def capture(self) -> tuple[Image, Rect, Rect]:
        """Render the window content (GLArea and overlay) as the compositor would draw it."""
        scale = self.window.get_scale_factor()
        width, height = self.overlay.get_width(), self.overlay.get_height()
        paintable = Gtk.WidgetPaintable.new(self.overlay)
        snapshot = Gtk.Snapshot()
        snapshot.scale(scale, scale)
        paintable.snapshot(snapshot, width, height)
        node = snapshot.to_node()
        assert node is not None
        viewport = Graphene.Rect().init(0, 0, width * scale, height * scale)
        renderer = self.window.get_native().get_renderer()
        texture = renderer.render_texture(node, viewport)
        downloader = Gdk.TextureDownloader.new(texture)
        downloader.set_format(Gdk.MemoryFormat.R8G8B8A8)
        data, stride = downloader.download_bytes()
        rows = np.frombuffer(data.get_data(), dtype=np.uint8).reshape(texture.get_height(), stride)
        image = rows[:, : texture.get_width() * 4].reshape(texture.get_height(), -1, 4)
        assert self.area is not None
        return image.copy(), self._rect(self.area), self._rect(self.marker)

    def check_frame(self, name: str) -> None:
        """Capture and run the pixel checks, also verifying device pixel sizing."""
        image, view, marker = self.capture()
        scale = self.window.get_scale_factor()
        assert self.area is not None
        expected = (self.overlay.get_width() * scale, self.overlay.get_height() * scale)
        self.report.step(
            f"{name}.device_pixels",
            image.shape[1::-1] == expected
            and self.area.pixel_size == (view[2] - view[0], view[3] - view[1]),
            capture=image.shape[1::-1],
            expected=expected,
            gl_area=self.area.pixel_size,
            view=view,
            scale=scale,
        )
        self.report.frame(name, analyze_frame(image, view, marker))

    # -- the script -------------------------------------------------------------------------

    def script(self) -> Generator[Wait, None, None]:
        """The 8 steps, written linearly: every ``yield`` waits for the main loop."""
        area = self.area
        assert area is not None
        report = self.report
        viewer = self.viewer

        # 1-2. The context exists (attached in "realize"); notifier and requests.
        viewer.set_notifier(self.notify)
        viewer.request_set_option("render.background.color", list(BACKGROUND))
        viewer.request_set_option("render.effect.tone_mapping", False)
        viewer.request_set_option("render.effect.antialiasing.mode", "none")
        viewer.request_open(MODEL)
        self.window.present()
        yield Wait(lambda: area.get_realized() or area.attach_error is not None, "realize")
        report.step(
            "1.context",
            area.attach_error is None
            and viewer.has_graphics
            and area.get_api() == Gdk.GLAPI.GL
            and area.gl_version >= (3, 2)
            and area.backend == "egl",
            error=area.attach_error,
            api=str(area.get_api()),
            version=area.gl_version,
            backend=area.backend,
            scale=self.window.get_scale_factor(),
        )
        # An unrestricted context takes the API of GTK's display context, which every context shares
        # with. It must be desktop GL: NVIDIA refuses a desktop GL area sharing with a GLES one.
        # Mesa accepts that share, so only this check sees the problem there.
        probe = self.window.get_display().create_gl_context()
        probe.realize()
        report.step(
            "1.display_context_is_desktop_gl",
            probe.get_api() == Gdk.GLAPI.GL,
            api=str(probe.get_api()),
        )
        if not report.ok:
            return

        # 3. ModelLoaded reaches the GUI thread with no input of any kind.
        yield Wait(
            lambda: bool(self.loaded) and area.presented > self.presented_at_load, "ModelLoaded"
        )
        loaded = self.loaded[0]
        report.step(
            "3.model_loaded_on_gui_thread",
            all(self.loaded_threads[0]) and loaded.info.path == MODEL.resolve(),
            on_gui_thread=self.loaded_threads[0][0],
            info=repr(loaded.info),
            events=[type(event).__name__ for event in self.events],
        )

        # 4-5. Composited capture with the overlay, then pixel checks.
        yield Wait(lambda: True, "settle")
        self.check_frame("5.frame")

        # 6. Resize.
        before = area.frames
        self.window.set_default_size(*RESIZED)
        yield Wait(lambda: area.get_width() == RESIZED[0] and area.frames > before, "resize")
        yield self.frames_later(2)  # a frame drawn at the new size, not the old one scaled
        self.check_frame("6.resized")

        # 7. Release the graphics (the area is destroyed) and recreate the view.
        loads = len(self.loaded)
        old = area
        self.overlay.set_child(None)
        yield Wait(lambda: not viewer.has_graphics, "release")
        report.step(
            "7.released",
            not viewer.has_graphics and old.release_context_current is True,
            context_current=old.release_context_current,
        )
        self.area = None
        builder = Gtk.Builder()
        builder.add_objects_from_file(str(UI_FILE), ["spare_view"])
        new: SolidGLArea = builder.get_object("spare_view")
        new.viewer = viewer
        self.area = new
        self.overlay.set_child(new)
        yield Wait(
            lambda: len(self.loaded) > loads and new.presented > self.presented_at_load, "reload"
        )
        report.step("7.attached_again", new.attach_error is None and viewer.has_graphics)
        self.check_frame("7.recreated")

        # Extra. The settings of the Qt path also work through Viewer.request_set_option.
        yield from self.settings_step()

        # 8. Close: unrealize releases with the context current (checked in run()).
        self.closing_area = new
        self.window.close()

    def frames_later(self, count: int) -> Wait:
        """Wait until the last requests are on screen, then for a few more frames."""
        assert self.area is not None
        return shown(self.viewer, self.area, count)

    def settings_step(self) -> Generator[Wait, None, None]:
        """Apply ViewerSettings.to_options() option by option, and check that it is rendered."""
        report = self.report
        assert self.area is not None
        for name, value in plain_settings(OTHER_BACKGROUND).to_options().items():
            self.viewer.request_set_option(name, value)
        yield self.frames_later(3)
        image, view, _marker = self.capture()
        expected = tuple(round(channel * 255) for channel in OTHER_BACKGROUND)
        found = corner_color(image, view)
        failures = [e for e in self.events if isinstance(e, libsolid.OperationFailed)]
        report.step(
            "settings.applied_through_request_set_option",
            color_matches(found, (expected[0], expected[1], expected[2])) and not failures,
            expected=expected,
            found=found,
            failures=[repr(event) for event in failures],
        )
        # Back to the colors of the other checks, with the same options.
        for name, value in plain_settings(BACKGROUND).to_options().items():
            self.viewer.request_set_option(name, value)
        yield self.frames_later(3)
        self.check_frame("settings.restored")

    # -- driver -----------------------------------------------------------------------------

    def _tick(self) -> bool:
        if self._finished:
            return GLib.SOURCE_REMOVE
        if self._script.tick():
            return GLib.SOURCE_CONTINUE
        self.finish()
        return GLib.SOURCE_REMOVE

    def finish(self) -> None:
        """Close the window if needed and leave the main loop."""
        if self._finished:
            return
        self._finished = True
        if not self._destroyed:
            self.window.close()
        self._sources.append(GLib.timeout_add(500, self._quit))

    def _quit(self) -> bool:
        self.loop.quit()
        return GLib.SOURCE_REMOVE

    def run(self) -> int:
        """Run until the window is gone and return the process exit status."""
        self._sources.append(GLib.timeout_add(20, self._tick))
        self._sources.append(GLib.timeout_add_seconds(int(self.timeout), self._on_timeout))
        self.loop.run()
        # The release asked by the closing completes on the render thread.
        self.viewer.wait_until_idle(10)
        last = self.closing_area
        self.report.step(
            "8.clean_close",
            self._destroyed
            and last is not None
            and last.release_context_current is True
            and not self.viewer.has_graphics,
            destroyed=self._destroyed,
            context_current=None if last is None else last.release_context_current,
            has_graphics=self.viewer.has_graphics,
        )
        self.viewer.close()
        self.report.step("8.viewer_closed", self.viewer.closed)
        # While the display exists, as the application does.
        display = Gdk.Display.get_default()
        if display is not None:
            display.flush()
        libsolid.Runtime.join_render_threads()
        return self.report.emit()

    def _on_timeout(self) -> bool:
        if not self._finished:
            self.report.step("global_timeout", False, seconds=self.timeout)
            self.finish()
        return GLib.SOURCE_REMOVE

    def dispose(self) -> None:
        """Drop every reference to libsolid objects and break the reference cycles.

        nanobind reports the objects still alive at interpreter exit as leaks.
        """
        self.viewer.set_notifier(None)
        context = GLib.MainContext.default()
        for identifier in self._sources:
            source = context.find_source_by_id(identifier)
            if source is not None:
                source.destroy()
        self.window.disconnect(self._unrealize_handler)
        for area in (self.area, self.closing_area):
            if area is not None:
                area.viewer = None
        self.area = self.closing_area = None
        # The notifier may have queued a drain after the main loop quit. GLib holds it, and
        # through it this object and the viewer: run what is pending.
        while context.iteration(False):
            pass
        self.events.clear()
        self.loaded.clear()
        self._script.close()


def main() -> int:
    """Entry point."""
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0] if __doc__ else None)
    parser.add_argument("--timeout", type=float, default=40.0, help="seconds before giving up")
    arguments = parser.parse_args()
    Gtk.init()
    libsolid.Runtime.initialize()
    app = App(arguments.timeout)
    status = app.run()
    app.dispose()
    del app
    gc.collect()
    return status


if __name__ == "__main__":
    raise SystemExit(main())
