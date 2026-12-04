"""The 3D view: a ``Gtk.GLArea`` that draws a libsolid ``Viewer`` and turns input into camera moves.

Lifecycle (verified by tests/window/gtk_window.py): graphics are attached in ``realize``, frames
are presented in ``render`` and graphics are released in ``unrealize``, always with the GL context
current. GTK destroys the context right after the ``unrealize`` handlers, so releasing later
would leak OpenGL objects.

libsolid loads and draws on a thread of its own: ``render`` only copies the newest finished frame,
and neither it nor the release waits. The window queues a render when the viewer notifies that a
new frame is ready.

Importing this module registers the ``SolidGLArea`` GType that ``window.ui`` refers to, so it
must be imported before the window template is instantiated.

The area asks for desktop OpenGL only, which relies on ``opengl.disable_opengl_es()`` having run
before GTK was initialized.
"""

from __future__ import annotations

import ctypes
import functools
from typing import Any

import gi

gi.require_version("Gtk", "4.0")
gi.require_version("Gdk", "4.0")

from gi.repository import Gdk, GLib, GObject, Gtk  # noqa: E402

import libsolid  # noqa: E402

from . import gestures  # noqa: E402

_GL_SCISSOR_TEST = 0x0C11
_GL_COLOR_BUFFER_BIT = 0x4000


@functools.cache
def _gl_library() -> ctypes.CDLL:
    """Return the OpenGL library (GLVND's, else the classic one), with typed entry points."""
    try:
        library = ctypes.CDLL("libOpenGL.so.0")
    except OSError:
        library = ctypes.CDLL("libGL.so.1")
    library.glDisable.argtypes = [ctypes.c_uint]
    library.glColorMask.argtypes = [ctypes.c_ubyte] * 4
    library.glClearColor.argtypes = [ctypes.c_float] * 4
    library.glClear.argtypes = [ctypes.c_uint]
    for name in ("glDisable", "glColorMask", "glClearColor", "glClear"):
        getattr(library, name).restype = None
    return library


def _clear_transparent() -> None:
    """Make the bound framebuffer transparent, so that the window behind the area shows.

    Until the viewer has a frame, the framebuffer of the area holds nothing defined. The context of
    the area must be current.
    """
    gl = _gl_library()
    gl.glDisable(_GL_SCISSOR_TEST)
    gl.glColorMask(1, 1, 1, 1)
    gl.glClearColor(0.0, 0.0, 0.0, 0.0)
    gl.glClear(_GL_COLOR_BUFFER_BIT)


class SolidGLArea(Gtk.GLArea):  # type: ignore[misc]
    """Draws a libsolid viewer. The viewer is set with :attr:`viewer` before the first realize."""

    __gtype_name__ = "SolidGLArea"

    __gsignals__ = {
        # Graphics could not be attached: the message says why (no OpenGL 3.2, no EGL, ...).
        "graphics-failed": (GObject.SignalFlags.RUN_LAST, None, (str,)),
    }

    def __init__(self) -> None:
        """Create the area. Its layout properties come from ``window.ui``."""
        super().__init__()
        self.viewer: libsolid.Viewer | None = None
        self.pixel_size = (0, 0)
        self.frames = 0  # renders of the area: tests wait for it
        self.presented = 0  # renders that showed a frame of the viewer
        self._dragging = False
        self._drag_start = (0.0, 0.0)
        self._pinch = gestures.PinchTracker()
        self._twist = gestures.TwistTracker()
        self.set_required_version(3, 2)  # desktop OpenGL only (allowed-apis is set in the .ui)
        self.connect("realize", self._on_realize)
        self.connect("unrealize", self._on_unrealize)
        self.connect("resize", self._on_resize)
        self.connect("render", self._on_render)
        self._add_controllers()

    # -- GL lifecycle -----------------------------------------------------------------------

    def _fail(self, message: str) -> None:
        """Report that graphics are unavailable, outside the current signal emission."""
        GLib.idle_add(self.emit, "graphics-failed", message)

    def _on_realize(self, area: Gtk.GLArea) -> None:
        area.make_current()
        error = area.get_error()
        if error is not None:
            self._fail(error.message)
            return
        viewer = self.viewer
        if viewer is None or viewer.graphics_error is not None:
            return
        # Also while the graphics of an earlier realization are still being released.
        if viewer.has_graphics and not viewer.release_requested:
            return
        try:
            viewer.attach_graphics(libsolid.GlBackend.AUTO)
        except libsolid.Error as error_:
            self._fail(str(error_))

    def _on_resize(self, area: Gtk.GLArea, width: int, height: int) -> None:
        # GTK gives device pixels, the scale factor included.
        self.pixel_size = (width, height)
        if self.viewer is not None:
            self.viewer.request_resize(width, height)

    def _on_render(self, area: Gtk.GLArea, context: Gdk.GLContext) -> bool:
        viewer = self.viewer
        if viewer is None:
            return True
        if viewer.present_frame():
            self.presented += 1
        else:
            _clear_transparent()  # no frame yet, or no graphics
        self.frames += 1
        if viewer.needs_redraw:
            area.queue_render()  # a newer frame was published meanwhile
        return True

    def _on_unrealize(self, area: Gtk.GLArea) -> None:
        # The class handler destroys the context after this one: make it current first.
        area.make_current()
        viewer = self.viewer
        # Not only when has_graphics: a session whose thread has ended still holds the objects of
        # this context. Without graphics, or with a release under way, this does nothing.
        if viewer is not None:
            viewer.release_graphics()

    # -- input ------------------------------------------------------------------------------

    def _add_controllers(self) -> None:
        drag = Gtk.GestureDrag()
        drag.set_button(0)  # every button; the handler picks the gesture
        drag.connect("drag-begin", self._on_drag_begin)
        drag.connect("drag-update", self._on_drag_update)
        drag.connect("drag-end", self._on_drag_end)
        drag.connect("cancel", self._on_drag_end_at_cancel)
        self.add_controller(drag)
        self._drag = drag

        click = Gtk.GestureClick()
        click.set_button(Gdk.BUTTON_PRIMARY)
        click.connect("pressed", self._on_click)
        self.add_controller(click)

        scroll = Gtk.EventControllerScroll.new(Gtk.EventControllerScrollFlags.VERTICAL)
        scroll.connect("scroll", self._on_scroll)
        self.add_controller(scroll)

        zoom = Gtk.GestureZoom()
        zoom.connect("begin", self._on_multi_touch_begin)
        zoom.connect("scale-changed", self._on_scale_changed)
        self.add_controller(zoom)
        self._zoom = zoom

        rotate = Gtk.GestureRotate()
        rotate.connect("begin", self._on_multi_touch_begin)
        rotate.connect("angle-changed", self._on_angle_changed)
        self.add_controller(rotate)
        self._rotate = rotate

    @staticmethod
    def _has_event(controller: Gtk.EventController) -> bool:
        """Whether a real event is being handled: the gesture queries need one."""
        return controller.get_current_event() is not None

    def _device(self, x: float, y: float) -> tuple[float, float]:
        """Convert a position in logical pixels to device pixels."""
        ratio_x = gestures.device_ratio(self.pixel_size[0], self.get_width())
        ratio_y = gestures.device_ratio(self.pixel_size[1], self.get_height())
        return x * ratio_x, y * ratio_y

    def _on_drag_begin(self, gesture: Gtk.GestureDrag, start_x: float, start_y: float) -> None:
        viewer = self.viewer
        if viewer is None:
            return
        # Without a current event (a synthetic emission) the queries below would warn.
        has_event = self._has_event(gesture)
        state = gesture.get_current_event_state() if has_event else 0
        kind = gestures.drag_kind(
            gesture.get_current_button() if has_event else Gdk.BUTTON_PRIMARY,
            shift=bool(state & Gdk.ModifierType.SHIFT_MASK),
            control=bool(state & Gdk.ModifierType.CONTROL_MASK),
        )
        viewer.begin_gesture(kind, *self._device(start_x, start_y))
        self._drag_start = (start_x, start_y)
        self._dragging = True
        self.grab_focus()

    def _on_drag_update(self, gesture: Gtk.GestureDrag, offset_x: float, offset_y: float) -> None:
        viewer = self.viewer
        if viewer is None or not self._dragging:
            return
        if self._multi_touch_recognized():
            self._end_drag()
            return
        start_x, start_y = self._drag_start
        viewer.update_gesture(*self._device(start_x + offset_x, start_y + offset_y))
        self.queue_render()

    def _on_drag_end(self, gesture: Gtk.GestureDrag, offset_x: float, offset_y: float) -> None:
        self._end_drag()

    def _on_drag_end_at_cancel(self, gesture: Gtk.GestureDrag, sequence: Any) -> None:
        self._end_drag()

    def _end_drag(self) -> None:
        if self._dragging and self.viewer is not None:
            self.viewer.end_gesture()
        self._dragging = False

    def _on_click(self, gesture: Gtk.GestureClick, n_press: int, x: float, y: float) -> None:
        if n_press == 2 and self.viewer is not None:
            self.viewer.reset_view()
            self.queue_render()

    def _on_scroll(self, controller: Gtk.EventControllerScroll, dx: float, dy: float) -> bool:
        if self.viewer is None:
            return False
        wheel = not self._has_event(controller) or controller.get_unit() == Gdk.ScrollUnit.WHEEL
        steps = gestures.scroll_steps(dy, wheel=wheel)
        if steps:
            self.viewer.scroll(steps)
            self.queue_render()
        return True

    def _on_multi_touch_begin(self, gesture: Gtk.Gesture, sequence: Any) -> None:
        """Two fingers are down: they pinch or twist, they must not also orbit.

        GTK reports the end of a pinch when the first finger lifts, so no state is kept across
        gestures: the trackers restart here, and the drag is dropped now and ignored while a
        multi-touch gesture is recognized (see ``_on_drag_update``).
        """
        self._pinch.begin()
        self._twist.begin()
        self._end_drag()

    def _multi_touch_recognized(self) -> bool:
        return bool(self._zoom.is_recognized() or self._rotate.is_recognized())

    def _on_scale_changed(self, gesture: Gtk.GestureZoom, scale: float) -> None:
        viewer = self.viewer
        factor = self._pinch.update(scale)
        if viewer is None or factor is None:
            return
        ok, x, y = gesture.get_bounding_box_center() if self._has_event(gesture) else (False, 0, 0)
        if not ok:  # no touch points (a synthetic emission): pinch about the middle of the view
            x, y = self.get_width() / 2, self.get_height() / 2
        viewer.pinch(factor, *self._device(x, y))
        self.queue_render()

    def _on_angle_changed(self, gesture: Gtk.GestureRotate, angle: float, delta: float) -> None:
        # GTK documents the second value as the difference with the starting angle.
        degrees = self._twist.update(delta)
        if self.viewer is None or degrees is None:
            return
        self.viewer.rotate(degrees)
        self.queue_render()
