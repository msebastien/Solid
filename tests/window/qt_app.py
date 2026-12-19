"""Test of the real Qt frontend (``solid_qt``): the application, driven from outside.

Run by test_windows.py in its own process, like gtk_app.py, with the Python that provides PySide6.
The application is started through its real entry point (``solid_qt.__main__.main``: command line,
``QApplication``, single instance, QML engine, Kirigami windows); the test only adds a timer to
the event loop that sends real input events to the windows (key presses, mouse presses and moves,
wheel) and looks at what the user would see (``grabWindow``) and at the state behind it.
Scenarios (``--scenario``):

``app``
    Open a model given on the command line, browse past the two files that cannot be read (toast
    texts), change the view with the keys, drag with every button and modifier, wheel, double click,
    fullscreen, grid and edges reaching a second window, the preferences dialog reaching both
    windows and the saved ``settings.json``, the other pages, then quit with Ctrl+Q.
``close``
    A window closed before its view attached graphics, then every window closed: the application
    leaves by itself with status 0.
``loading``
    Large models, written below ``--scratch``: frames keep coming and the old model stays on
    screen during a load, under a turning spinner (also over the empty view of a first model); the
    spinner goes with the model, with a failure, and comes back while a new attach restores the
    model; a window closes at once during a load, and Ctrl+Q during a load makes the windows
    disappear at once, then waits for the load and exits cleanly.
``switching``
    A folder of very large models of different shapes and colors (``--format``: OBJ or binary
    glTF), written below ``--scratch``, browsed with bursts of Right and Left far quicker than a
    load: every key returns at once, frames keep coming, the position follows each one, the model
    on screen stays under the spinner, the models in between are never loaded, and the one
    requested last is shown, in its color.
``processes``
    Real processes (``python -m solid_qt``): a second launch hands its file to the first one, and
    SIGINT quits like Ctrl+Q. Needs no window of its own.

Nothing is clicked in a menu: the keys are the ones of ``solid_qt.shortcuts``. The toolkit calls
that the tests make on the windows are limited to what a user cannot do from here (read a
property, grab the picture, send an event).
"""

from __future__ import annotations

import argparse
import gc
import json
import os
import shutil
import signal
import subprocess
import sys
import tempfile
import threading
import time
from collections.abc import Callable, Generator
from pathlib import Path
from typing import Any, TextIO
from unittest import mock

import numpy as np
import shiboken6
from PySide6.QtCore import (
    QCoreApplication,
    QEvent,
    QMetaObject,
    QObject,
    QPoint,
    QPointF,
    Qt,
    QTimer,
)
from PySide6.QtGui import QColor, QGuiApplication, QImage, QMouseEvent, QWheelEvent
from PySide6.QtQuick import QQuickWindow
from PySide6.QtTest import QTest

import libsolid
from window_common import (
    BACKGROUND,
    DATA_DIR,
    MODEL,
    OTHER_BACKGROUND,
    BACKGROUND_TOLERANCE,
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
    changed_in,
    color_matches,
    colors_around,
    large_folder,
    load_outlasts_a_burst,
    model_color,
    plain_settings,
    qt_stderr_problems,
    switching_interval,
    without,
)

CUBE = DATA_DIR / "cube.obj"
SHIPPED_DEFAULTS = Path(__file__).resolve().parent / "default-settings.json"
"""Stands in for the ``default-settings.json`` of the application data: it differs from the
defaults of the code, which is what the build's own file holds, so that a frontend that ignored
the file would fail the steps that read it."""
BROKEN_NAMES = ("broken.glb", "broken.obj")
"""The two files of tests/data that cannot be read: browsing toasts about them and goes on."""

MIN_CHANGE = 300
"""Pixels of the view that must differ for a picture to count as changed."""
SAME_PICTURE = 30
"""At most this many pixels differ between two captures of an unchanged picture."""
MODEL_THRESHOLD = 60
MIN_MODEL_PIXELS = 400
OSD_SIDE = 0.12
OSD_BOTTOM = 0.10
"""Fractions of the view where the previous/next buttons and the counter float: never compared."""

# Qt enumerations through their full names (PySide6 accepts the short ones too).
KEY = Qt.Key
MOD = Qt.KeyboardModifier
LEFT, MIDDLE, RIGHT = (
    Qt.MouseButton.LeftButton,
    Qt.MouseButton.MiddleButton,
    Qt.MouseButton.RightButton,
)
NO_BUTTON = Qt.MouseButton.NoButton
NO_MOD = MOD.NoModifier

# SolidView.GestureKind, as in solid_qt.input.
ORBIT, PAN, DOLLY = 0, 1, 2


# -- windows and pictures ---------------------------------------------------------------------


def quick_windows() -> list[Any]:
    """Every visible Qt Quick window: the Solid windows and the dialog layers."""
    return [
        w for w in QGuiApplication.allWindows() if isinstance(w, QQuickWindow) and w.isVisible()
    ]


def solid_windows() -> list[Any]:
    """The visible windows of ``SolidWindow.qml`` (they have a ``view``)."""
    return [w for w in quick_windows() if w.property("view") is not None]


def dialog_windows() -> list[Any]:
    """The visible dialog layers (preferences, shortcuts, about): windows of their own."""
    return [w for w in quick_windows() if w.property("view") is None]


def view_of(window: Any) -> Any:
    """The ``SolidView`` of a window."""
    view = window.property("view")
    assert view is not None
    return view


def item_rect(window: Any, item: Any) -> Rect:
    """Bounds of an item in device pixels of the picture ``grabWindow`` returns."""
    ratio = window.devicePixelRatio()
    origin = item.mapToScene(QPointF(0, 0))
    return (
        round(origin.x() * ratio),
        round(origin.y() * ratio),
        round((origin.x() + item.width()) * ratio),
        round((origin.y() + item.height()) * ratio),
    )


def view_rect(window: Any) -> Rect:
    """Bounds of the 3D view in device pixels of the picture ``grabWindow`` returns."""
    return item_rect(window, view_of(window))


def spinner_of(window: Any) -> Any:
    """The spinner of a window with its backdrop."""
    item = window.findChild(QObject, "loadingBox")
    assert item is not None
    return item


def spinning(window: Any) -> bool:
    """Whether the spinner is on screen, turning, and the subtitle says so."""
    indicator = window.findChild(QObject, "busyIndicator")
    return bool(
        spinner_of(window).isVisible()
        and indicator.property("running")
        and window.property("subtitle") == "Loading…"
    )


def not_spinning(window: Any) -> bool:
    """Whether neither the spinner nor "Loading…" shows."""
    return bool(not spinner_of(window).isVisible() and window.property("subtitle") != "Loading…")


def grab(window: Any) -> Image:
    """The picture of the window as it is on screen (RGBA, top row first, device pixels)."""
    image = window.grabWindow().convertToFormat(QImage.Format.Format_RGBA8888)
    flat = np.frombuffer(image.constBits(), dtype=np.uint8)
    rows = flat.reshape(image.height(), image.bytesPerLine() // 4, 4)
    pixels: Image = rows[:, : image.width(), :].copy()
    return pixels


def view_pixels(image: Image, rect: Rect) -> Image:
    """The part of the picture that shows the 3D view."""
    left, top, right, bottom = rect
    return image[top:bottom, left:right]


def osd_mask(height: int, width: int) -> Any:
    """True where the on-screen buttons and the counter may be drawn over the view."""
    mask = np.zeros((height, width), dtype=bool)
    side = round(width * OSD_SIDE)
    mask[:, :side] = True
    mask[:, width - side :] = True
    mask[height - round(height * OSD_BOTTOM) :, :] = True
    return mask


def changed_pixels(first: Image, second: Image, rect: Rect) -> int:
    """How many pixels of the view differ between two pictures (the buttons are left out)."""
    a = view_pixels(first, rect)[..., :3].astype(np.int16)
    b = view_pixels(second, rect)[..., :3].astype(np.int16)
    differs = np.abs(a - b).max(axis=-1) > BACKGROUND_TOLERANCE
    differs[osd_mask(*differs.shape)] = False
    return int(differs.sum())


def corner_color(image: Image, rect: Rect) -> tuple[int, int, int]:
    """Color of the background in the bottom right corner of the view."""
    block = view_pixels(image, rect)[-12:-2, -12:-2]
    red, green, blue = (int(v) for v in block[block.shape[0] // 2, block.shape[1] // 2, :3])
    return red, green, blue


def model_halves(image: Image, rect: Rect) -> tuple[int, int]:
    """Pixels of the model in the upper and in the lower half of the view.

    The asymmetric model has a large triangle in the upper half and a tiny one in the lower half:
    a picture that is upside down has them the other way round.
    """
    region = view_pixels(image, rect).astype(np.int_)
    background = region[-6, -6, :3]  # the corner of the view: the background, whatever it is
    is_model = np.abs(region[..., :3] - background).max(axis=-1) > MODEL_THRESHOLD
    is_model[osd_mask(*is_model.shape)] = False
    middle = is_model.shape[0] // 2
    return int(is_model[:middle].sum()), int(is_model[middle:].sum())


def expected_bytes(color: tuple[float, float, float]) -> tuple[int, int, int]:
    """The 8-bit color of a background asked from the engine."""
    return (round(color[0] * 255), round(color[1] * 255), round(color[2] * 255))


def invoke(target: Any, method: str, *arguments: Any) -> None:
    """Call a QML function or an invokable of ``target`` (the QML window has no Python class)."""
    from PySide6.QtCore import Q_ARG

    QMetaObject.invokeMethod(
        target,
        method,
        Qt.ConnectionType.DirectConnection,
        *[Q_ARG("QVariant", argument) for argument in arguments],
    )


def pause(seconds: float) -> Wait:
    """Hand control back to the event loop for a while."""
    until = time.monotonic() + seconds
    return Wait(lambda: time.monotonic() >= until, f"pause {seconds}")


def mouse_event(
    window: Any, kind: Any, position: tuple[float, float], button: Any, held: Any, modifiers: Any
) -> None:
    """Deliver a mouse event to the window, as the platform plugin would."""
    local = QPointF(*position)
    event = QMouseEvent(kind, local, local, window.mapToGlobal(local), button, held, modifiers)
    QCoreApplication.sendEvent(window, event)


def wheel_event(window: Any, position: tuple[float, float], pixel: int, angle: int) -> None:
    """Deliver a wheel event (``pixel`` is what a touchpad reports, ``angle`` a mouse wheel)."""
    local = QPointF(*position)
    event = QWheelEvent(
        local,
        window.mapToGlobal(local),
        QPoint(0, pixel),
        QPoint(0, angle),
        NO_BUTTON,
        NO_MOD,
        Qt.ScrollPhase.NoScrollPhase,
        False,
    )
    QCoreApplication.sendEvent(window, event)


def center_of(item: Any) -> QPoint:
    """The center of a Qt Quick item, in the coordinates of its window."""
    return item.mapToScene(QPointF(item.width() / 2, item.height() / 2)).toPoint()


# -- the application test ---------------------------------------------------------------------


class QtAppTest:
    """Drives the real application from a timer of its event loop and records the results."""

    def __init__(self, timeout: float, scenario: str, scratch: Path | None = None) -> None:
        self.report = Report("qt-app")
        self.timeout = timeout
        self.scenario = scenario
        self.probe = JoinProbe(
            libsolid.Runtime.join_render_threads,
            lambda: sum(window.isVisible() for window in QGuiApplication.allWindows()),
        )
        self.quit_at = 0.0
        self.quit_in_flight = False
        self.model_format = "obj"  # of the "switching" scenario, read when its steps start
        if scenario in ("loading", "switching"):
            assert scratch is not None
            large = self.steps_loading if scenario == "loading" else self.steps_switching
            steps = large(scratch)
        else:
            steps = self.steps_close() if scenario == "close" else self.steps_app()
        self.script = Script(steps, self.report, self.diagnostics)
        self.application: Any = None  # the SolidApplication
        self.toasts: list[str] = []
        self.failures: list[str] = []
        self.drags: list[tuple[int, int, int]] = []
        self.finished = False
        self.forced = False
        self.hold_saves = False
        self.wanted: Any = None  # the window the script works with: it gets the focus back
        self.asked = 0.0
        self.expected_edges: bool | None = None
        self.main_thread = threading.get_ident()
        self._timers: list[QTimer] = []

    # -- plumbing ---------------------------------------------------------------------------

    @property
    def backend(self) -> Any:
        """The ``Backend`` singleton of the QML module."""
        return self.application._backend

    @property
    def state(self) -> Any:
        """The ``AppState`` of the application."""
        return self.application.state

    def diagnostics(self) -> dict[str, Any]:
        """What a failing wait reports: the windows that exist."""
        return {
            "windows": [
                (w.title(), w.isActive(), str(w.visibility()), w.property("blocked"))
                for w in quick_windows()
            ],
            "toasts": list(self.toasts),
            "focus": getattr(QGuiApplication.focusWindow(), "title", lambda: None)(),
        }

    def start(self, application: Any) -> None:
        """Called by the patched ``SolidApplication.run``, once the event loop is about to run."""
        self.application = application
        app = QCoreApplication.instance()
        tick = QTimer(app)
        tick.setInterval(20)
        tick.timeout.connect(self._tick)
        tick.start()
        limit = QTimer(app)
        limit.setSingleShot(True)
        limit.timeout.connect(self._on_timeout)
        limit.start(round(self.timeout * 1000))
        self._timers += [tick, limit]
        if os.environ.get("SOLID_WINDOW_TRACE"):
            started = time.monotonic()
            QGuiApplication.instance().focusWindowChanged.connect(
                lambda w: print(
                    f"trace {time.monotonic() - started:6.2f}s focus -> "
                    f"{None if w is None else w.title()!r}",
                    file=sys.stderr,
                    flush=True,
                )
            )

    def _keep_focus(self) -> None:
        """Ask for the focus back when something else took it (a notification, another app).

        Shortcuts need the focus window, and a compositor that moved the focus away leaves it
        with nobody: the window we last worked with is then allowed to take it again.
        """
        wanted = self.wanted
        if wanted is not None and not shiboken6.isValid(wanted):
            self.wanted = wanted = None  # the window was closed and destroyed meanwhile
        if (
            wanted is not None
            and QGuiApplication.focusWindow() is None
            and wanted.isVisible()
            and time.monotonic() - self.asked > 0.5
        ):
            self.asked = time.monotonic()
            wanted.requestActivate()

    def _tick(self) -> None:
        if self.finished:
            return
        self._keep_focus()
        if self.script.tick():
            return
        self.finished = True
        broken = "script" in self.report.steps or any(
            name.startswith("wait.") for name in self.report.steps
        )
        if broken:
            self.forced = True
            self.application.request_quit()  # a failed script must not leave the window open
            QTimer.singleShot(10_000, self._hard_exit)
        else:
            # The script ends by itself quitting (Ctrl+Q, last window closed): wait for it.
            QTimer.singleShot(15_000, self._on_stuck)

    def _on_stuck(self) -> None:
        self.forced = True
        self.report.step("quit.application_left_by_itself", False, windows=self.diagnostics())
        self.application.request_quit()
        QTimer.singleShot(5_000, self._hard_exit)

    def _on_timeout(self) -> None:
        if not self.finished:
            self.report.step("global_timeout", False, seconds=self.timeout, **self.diagnostics())
            self.finished = True
            self.forced = True
            self.application.request_quit()
            QTimer.singleShot(5_000, self._hard_exit)

    @staticmethod
    def _hard_exit() -> None:
        QCoreApplication.exit(3)

    def after_run(self, status: int) -> None:
        """Called when the event loop is over (inside ``SolidApplication.run``)."""
        self.report.step("quit.exit_status", status == 0, status=status)
        self.report.step(
            "quit.no_window_left",
            not QGuiApplication.allWindows(),
            windows=[w.title() for w in QGuiApplication.allWindows()],
        )
        self.report.step("quit.left_by_itself", not self.forced)
        self.report.step("quit.joined_the_render_threads", self.probe.started is not None)
        if self.scenario == "loading":
            self.probe.judge(
                self.report, "loading.quit_during_a_load", self.quit_in_flight, self.quit_at
            )
        if self.expected_edges is not None:
            self.check_flushed()

    def check_flushed(self) -> None:
        """The last change, made less than the save delay before Ctrl+Q, is in the file."""
        self.report.step(
            "settings.flushed_at_quit",
            bool(self.saved_edges()) is self.expected_edges,
            saved=self.saved_edges(),
            expected=self.expected_edges,
        )

    def dispose(self) -> None:
        """Drop the references to Qt and libsolid objects so that nothing outlives the app."""
        self.script.close()
        self.application = None
        self._timers.clear()
        self.toasts.clear()

    # -- helpers for the steps --------------------------------------------------------------

    def activate(self, window: Any) -> Generator[Wait, None, None]:
        """Wait until a window has the keyboard focus (and ask for it).

        A compositor may refuse to move the focus to a window the user did not click (GNOME does
        not for synthetic input): the steps only ask for a window that has the focus already,
        that just appeared, or that gets it back when the focused one closes.
        """
        self.wanted = window
        window.raise_()
        window.requestActivate()
        yield Wait(lambda: QGuiApplication.focusWindow() is window, "focus", 8.0)

    def press(self, window: Any, key: Any, modifiers: Any = NO_MOD) -> Generator[Wait, None, None]:
        """Press and release a key in a window, once it has the focus.

        The shortcuts of the actions run as for the user, and only the focus window gets them: a
        key sent while something else has the focus (see ``_keep_focus``) would be lost.
        """
        yield Wait(lambda: QGuiApplication.focusWindow() is window, "focus for a key", 20.0)
        QTest.keyClick(window, key, modifiers)

    def settled(self, window: Any) -> Generator[Wait, None, Image]:
        """Wait until the picture of the window stops changing, then return it."""
        rect = view_rect(window)
        last = grab(window)
        calm = 0
        deadline = time.monotonic() + 10.0
        while calm < 3:
            yield pause(0.1)
            current = grab(window)
            if changed_pixels(last, current, rect) <= SAME_PICTURE:
                calm += 1
            else:
                calm = 0
                assert time.monotonic() < deadline, "the picture never settles"
            last = current
        return last

    def settle_all(self, windows: tuple[Any, ...]) -> Generator[Wait, None, dict[int, Image]]:
        """Settled pictures of several windows, by ``id`` of the window."""
        pictures: dict[int, Image] = {}
        for window in windows:
            pictures[id(window)] = yield from self.settled(window)
        return pictures

    def changes(self, window: Any, before: Image) -> Generator[Wait, None, tuple[int, Image]]:
        """Wait for the picture to differ from ``before`` (or give up), then for it to settle.

        Returns:
            How many pixels differ, and the settled picture.
        """
        rect = view_rect(window)
        deadline = time.monotonic() + 6.0
        while time.monotonic() < deadline:
            yield pause(0.1)
            if changed_pixels(before, grab(window), rect) > MIN_CHANGE:
                break
        after = yield from self.settled(window)
        return changed_pixels(before, after, rect), after

    def frame(self, name: str, window: Any, image: Image) -> bool:
        """The checks of one picture: the model is right way up and large enough.

        The background is judged apart (``background_is``): what is behind the model is the
        color the picture has in the corner, whatever it is.
        """
        rect = view_rect(window)
        top, bottom = model_halves(image, rect)
        return self.report.step(
            name,
            top >= MIN_MODEL_PIXELS and top > 10 * bottom,
            background=corner_color(image, rect),
            top_pixels=top,
            bottom_pixels=bottom,
            view=rect,
            size=(image.shape[1], image.shape[0]),
        )

    def background_is(self, name: str, window: Any, image: Image, color: Any) -> bool:
        """Whether the background of the view is the color asked from the engine."""
        found = corner_color(image, view_rect(window))
        return self.report.step(
            name,
            color_matches(found, expected_bytes(color)),
            expected=expected_bytes(color),
            found=found,
        )

    def spy_on_the_application(self) -> None:
        """Record the toasts, the failed operations and the kinds of drag, without changing them."""
        original = self.backend.toastText

        def toast_text(text: str) -> str:
            self.toasts.append(text)
            return str(original(text))

        self.backend.toastText = toast_text
        from solid_qt import input as pointer

        kind = pointer.drag_kind

        def drag_kind(buttons: int, modifiers: int) -> int:
            result: int = kind(buttons, modifiers)
            self.drags.append((int(buttons), int(modifiers), result))
            return result

        pointer.drag_kind = drag_kind

    def watch_view(self, window: Any) -> None:
        """Count the operations the engine refused in this window."""
        view_of(window).operationFailed.connect(lambda message: self.failures.append(message))

    def wait_for_windows(self, count: int) -> Generator[Wait, None, None]:
        """Wait until ``count`` Solid windows are visible."""
        yield Wait(lambda: len(solid_windows()) == count, f"{count} windows", 15.0)

    def open_window(self, known: list[Any]) -> Generator[Wait, None, Any]:
        """Return the Solid window that is not in ``known`` once it exists."""
        yield Wait(lambda: len(solid_windows()) == len(known) + 1, "new window", 15.0)
        return next(w for w in solid_windows() if all(w is not other for other in known))

    def load_model(self, window: Any, path: Path) -> Generator[Wait, None, None]:
        """Ask a window for a model (what a drop or the open dialog does) and wait for it."""
        view = view_of(window)
        invoke(window, "openPath", str(path))
        yield Wait(
            lambda: bool(view.property("hasModel"))
            and Path(view.property("currentPath")) == path
            and bool(view.property("hasGraphics")),
            f"model {path.name}",
            20.0,
        )

    # -- scenario "app" ---------------------------------------------------------------------

    def steps_app(self) -> Generator[Wait, None, None]:
        """The whole scenario, in order."""
        yield from self.step_start()
        window = solid_windows()[0]
        yield from self.step_open(window)
        yield from self.step_navigate(window)
        yield from self.step_view_actions(window)
        yield from self.step_drag(window)
        yield from self.step_wheel_and_double_click(window)
        yield from self.step_fullscreen(window)
        yield from self.step_info_dialog(window)
        second = yield from self.step_second_window(window)
        yield from self.step_view_toggles(window, second)
        yield from self.step_preferences(second, window)
        yield from self.step_other_pages(second)
        yield from self.step_close_second(window, second)
        yield from self.step_quit(window)

    def step_start(self) -> Generator[Wait, None, None]:
        """The first window comes up with the model of the command line."""
        yield from self.wait_for_windows(1)
        window = solid_windows()[0]
        self.spy_on_the_application()
        self.watch_view(window)
        view = view_of(window)
        self.report.step(
            "app.window_created",
            threading.get_ident() == self.main_thread,
            title=window.title(),
            render_on_gui_thread=bool(view.property("renderOnGuiThread")),
        )
        # No preferences file yet: the settings are the shipped defaults, not the code's.
        shipped = libsolid.ViewerSettings.model_validate_json(
            SHIPPED_DEFAULTS.read_text(encoding="utf-8")
        )
        from solid_common import settings_file

        self.report.step(
            "settings.first_start_uses_the_shipped_defaults",
            shipped != libsolid.ViewerSettings()
            and self.state.settings == shipped
            and self.state.default_settings == shipped
            and not settings_file().exists(),
            settings=self.state.settings.model_dump(mode="json"),
        )
        # Plain render settings, as in the GTK test: the pixels have known colors.
        self.backend.update_settings(plain_settings(BACKGROUND))

    def step_open(self, window: Any) -> Generator[Wait, None, None]:
        """``open.*``: the model of argv is shown, with its info, right way up."""
        view = view_of(window)
        yield Wait(
            lambda: bool(view.property("hasModel")) and bool(view.property("hasGraphics")),
            "the model of the command line",
            30.0,
        )
        yield from self.activate(window)
        image = yield from self.settled(window)
        self.report.step(
            "open.model_loaded",
            window.title() == f"{MODEL.name} — Solid"
            and bool(window.property("showView"))
            and not window.property("loading")
            and Path(view.property("currentPath")) == MODEL,
            title=window.title(),
            subtitle=window.property("subtitle"),
            last_folder=str(self.state.last_folder),
        )
        self.report.step(
            "open.remembered_folder",
            self.state.last_folder == MODEL.parent,
            last_folder=str(self.state.last_folder),
        )
        diagnostics = view.diagnostics()
        self.report.step(
            "open.context",
            bool(diagnostics["firstContext"]),
            context=diagnostics["firstContext"],
            device_pixel_ratio=window.devicePixelRatio(),
            size=(image.shape[1], image.shape[0]),
        )
        self.frame("open.frame", window, image)
        self.background_is("open.background_color", window, image, BACKGROUND)

    def walk_to(self, window: Any, target: Path, key: Any) -> Generator[Wait, None, None]:
        """Press a browsing key until ``target`` is shown (at most one lap)."""
        view = view_of(window)
        for _ in range(8):
            if Path(view.property("currentPath")) == target:
                return
            seen = len(self.toasts)
            before = view.property("currentPath")
            yield from self.press(window, key)
            yield Wait(
                lambda: len(self.toasts) > seen or view.property("currentPath") != before,
                "next model",
            )
            yield pause(0.3)

    def step_navigate(self, window: Any) -> Generator[Wait, None, None]:
        """``navigate.*``: browse forward and back past the broken files."""
        view = view_of(window)
        yield from self.walk_to(window, CUBE, KEY.Key_Right)
        forward = [t for t in self.toasts if any(name in t for name in BROKEN_NAMES)]
        self.report.step(
            "navigate.broken_files_toast",
            all(any(name in text for text in forward) for name in BROKEN_NAMES)
            and Path(view.property("currentPath")) == CUBE,
            toasts=list(self.toasts),
            current=view.property("currentPath"),
        )
        image = yield from self.settled(window)
        rect = view_rect(window)
        top, bottom = model_halves(image, rect)
        self.report.step(
            "navigate.frame",
            top + bottom > MIN_MODEL_PIXELS,
            top=top,
            bottom=bottom,
            subtitle=window.property("subtitle"),
        )
        self.toasts.clear()
        yield from self.walk_to(window, MODEL, KEY.Key_Left)
        self.report.step(
            "navigate.previous_past_broken_files",
            Path(view.property("currentPath")) == MODEL
            and all(any(name in text for text in self.toasts) for name in BROKEN_NAMES),
            toasts=list(self.toasts),
        )
        self.toasts.clear()
        yield from self.settled(window)

    def step_view_actions(self, window: Any) -> Generator[Wait, None, None]:
        """``view.*``: the standard views, orthographic projection and reset change the picture."""
        before = yield from self.settled(window)
        results: dict[str, int] = {}
        for name, key, modifiers in (
            ("top", KEY.Key_7, NO_MOD),
            ("bottom", KEY.Key_7, MOD.ControlModifier),
            ("isometric", KEY.Key_9, NO_MOD),
            ("orthographic", KEY.Key_5, NO_MOD),
        ):
            yield from self.press(window, key, modifiers)
            count, after = yield from self.changes(window, before)
            results[name] = count
            before = after
        yield from self.press(window, KEY.Key_Home)
        count, before = yield from self.changes(window, before)
        results["reset"] = count
        self.report.step(
            "view.actions_change_the_picture",
            all(count > MIN_CHANGE for count in results.values()),
            changed=results,
        )
        yield from self.press(window, KEY.Key_5)  # back to the perspective
        yield from self.changes(window, before)
        self.report.step(
            "view.no_operation_failed",
            not self.failures and not any("failed" in t.lower() for t in self.toasts),
            failures=list(self.failures),
        )

    def drag(
        self, window: Any, button: Any, modifiers: Any, expected: int
    ) -> Generator[Wait, None, tuple[bool, int]]:
        """One drag with a button and modifiers: which gesture it was, and how much it changed."""
        view = view_of(window)
        view.resetView()
        before = yield from self.settled(window)
        rect = view_rect(window)
        ratio = window.devicePixelRatio()
        x = (rect[0] + rect[2]) / 2 / ratio
        y = (rect[1] + rect[3]) / 2 / ratio
        self.drags.clear()
        mouse_event(window, QEvent.Type.MouseButtonPress, (x, y), button, button, modifiers)
        yield pause(0.03)
        for step in range(1, 11):
            moved = (x + 12 * step, y + 8 * step)
            mouse_event(window, QEvent.Type.MouseMove, moved, NO_BUTTON, button, modifiers)
            yield pause(0.03)
        release = (x + 120, y + 80)
        mouse_event(window, QEvent.Type.MouseButtonRelease, release, button, NO_BUTTON, modifiers)
        count, _after = yield from self.changes(window, before)
        right_gesture = bool(self.drags) and self.drags[0][2] == expected
        return right_gesture, count

    def step_drag(self, window: Any) -> Generator[Wait, None, None]:
        """``input.drag_*``: the gesture follows the button and the modifiers; the picture moves."""
        cases = (
            ("left_orbits", LEFT, NO_MOD, ORBIT),
            ("middle_pans", MIDDLE, NO_MOD, PAN),
            ("shift_left_pans", LEFT, MOD.ShiftModifier, PAN),
            ("ctrl_left_dollies", LEFT, MOD.ControlModifier, DOLLY),
            ("right_dollies", RIGHT, NO_MOD, DOLLY),
            ("shift_wins_over_ctrl", LEFT, MOD.ControlModifier | MOD.ShiftModifier, PAN),
            ("button_wins_over_modifier", MIDDLE, MOD.ControlModifier, PAN),
        )
        for name, button, modifiers, expected in cases:
            right_gesture, count = yield from self.drag(window, button, modifiers, expected)
            self.report.step(
                f"input.drag_{name}",
                right_gesture and count > MIN_CHANGE,
                gesture_ok=right_gesture,
                changed_pixels=count,
                calls=list(self.drags),
            )

    def step_wheel_and_double_click(self, window: Any) -> Generator[Wait, None, None]:
        """``input.wheel_*`` and ``input.double_click_resets``."""
        view_of(window).resetView()
        image = yield from self.settled(window)
        home = image
        rect = view_rect(window)
        ratio = window.devicePixelRatio()
        center = ((rect[0] + rect[2]) / 2 / ratio, (rect[1] + rect[3]) / 2 / ratio)
        for name, pixel, angle in (
            ("notch_up", 0, 120),
            ("notch_down", 0, -240),
            ("touchpad", 50, 0),
        ):
            wheel_event(window, center, pixel, angle)
            count, image = yield from self.changes(window, image)
            self.report.step(
                f"input.wheel_{name}_changes_the_picture", count > MIN_CHANGE, count=count
            )
        view_of(window).resetView()
        yield from self.settled(window)
        yield from self.drag(window, LEFT, NO_MOD, ORBIT)
        moved = yield from self.settled(window)
        for _ in range(2):
            mouse_event(window, QEvent.Type.MouseButtonPress, center, LEFT, LEFT, NO_MOD)
            yield pause(0.04)
            mouse_event(window, QEvent.Type.MouseButtonRelease, center, LEFT, NO_BUTTON, NO_MOD)
            yield pause(0.06)
        count, after = yield from self.changes(window, moved)
        self.report.step(
            "input.double_click_resets",
            count > MIN_CHANGE and changed_pixels(home, after, rect) <= SAME_PICTURE,
            moved_by_the_double_click=count,
            left_from_home=changed_pixels(home, after, rect),
        )

    def step_fullscreen(self, window: Any) -> Generator[Wait, None, None]:
        """``window.fullscreen``: F11 enters, Esc leaves; a plain Esc does nothing."""
        yield from self.press(window, KEY.Key_Escape)
        yield pause(0.3)
        self.report.step("window.esc_is_harmless_when_windowed", not window.property("fullscreen"))
        yield from self.press(window, KEY.Key_F11)
        yield Wait(lambda: bool(window.property("fullscreen")), "fullscreen", 8.0)
        yield from self.settled(window)
        entered = bool(window.property("fullscreen"))
        yield from self.press(window, KEY.Key_Escape)
        yield Wait(lambda: not window.property("fullscreen"), "leave fullscreen", 8.0)
        yield from self.settled(window)
        self.report.step(
            "window.fullscreen_and_esc",
            entered and not window.property("fullscreen") and window.isVisible(),
            visibility=str(window.visibility()),
        )

    def step_info_dialog(self, window: Any) -> Generator[Wait, None, None]:
        """``info.*``: the information dialog blocks the actions until Esc closes it."""
        grid = self.backend.property("gridEnabled")
        yield from self.press(window, KEY.Key_Return, MOD.AltModifier)
        yield Wait(lambda: bool(window.property("blocked")), "info dialog", 8.0)
        yield from self.press(window, KEY.Key_G)
        yield from self.press(window, KEY.Key_Right)
        yield pause(0.4)
        self.report.step(
            "info.dialog_blocks_the_actions",
            self.backend.property("gridEnabled") == grid
            and Path(view_of(window).property("currentPath")) == MODEL,
        )
        yield from self.press(window, KEY.Key_Escape)
        yield Wait(lambda: not window.property("blocked"), "info dialog closed", 8.0)
        self.report.step("info.esc_closes_the_dialog", not window.property("blocked"))
        yield pause(0.6)  # the popup is still fading out: its focus scope eats shortcuts

    def step_second_window(self, first: Any) -> Generator[Wait, None, Any]:
        """``windows.*``: Ctrl+N opens a second window; a model shown there."""
        yield from self.activate(first)
        yield from self.press(first, KEY.Key_N, MOD.ControlModifier)
        second = yield from self.open_window([first])
        self.watch_view(second)
        yield Wait(lambda: not second.property("showView"), "empty window", 8.0)
        self.report.step(
            "windows.new_window_is_empty",
            not second.property("hasModel") and not second.property("showView"),
            title=second.title(),
        )
        yield from self.load_model(second, MODEL)
        image = yield from self.settled(second)
        self.frame("windows.second_frame", second, image)
        return second

    def step_view_toggles(self, first: Any, second: Any) -> Generator[Wait, None, None]:
        """``view.grid_*``, ``view.edges_*``: the toggle of the focused window reaches the other."""
        for name, key, prop in (
            ("grid", KEY.Key_G, "gridEnabled"),
            ("edges", KEY.Key_E, "edgesEnabled"),
        ):
            yield from self.activate(second)
            before = yield from self.settle_all((first, second))
            was = bool(self.backend.property(prop))
            yield from self.press(second, key)
            counts = []
            for window in (first, second):
                count, _image = yield from self.changes(window, before[id(window)])
                counts.append(count)
            self.report.step(
                f"view.{name}_toggle_reaches_every_window",
                bool(self.backend.property(prop)) is not was
                and all(count > MIN_CHANGE for count in counts)
                and self.checked_action(first, name) == self.backend.property(prop),
                changed_pixels=counts,
                checked_in_first=self.checked_action(first, name),
            )

    def checked_action(self, window: Any, name: str) -> bool | None:
        """The ``checked`` state of the "Show Grid" or "Show Edges" action of a window."""
        for child in window.findChildren(QObject):
            if child.property("checkable") and name in str(child.property("text")).lower():
                return bool(child.property("checked"))
        return None

    # -- the preferences dialog -------------------------------------------------------------

    def control(self, host: Any, name: str) -> Any:
        """A control of the open preferences page, by its ``objectName``."""
        found = host.findChild(QObject, name)
        assert found is not None, f"no control named {name}"
        return found

    def open_page(self, host: Any, key: Any, modifiers: Any) -> Generator[Wait, None, Any]:
        """Press the key of a dialog page and return its window."""
        yield from self.activate(host)
        yield from self.press(host, key, modifiers)
        yield Wait(
            lambda: bool(host.property("modalOpen")) and bool(dialog_windows()), "dialog page", 10.0
        )
        yield pause(0.5)
        return dialog_windows()[0]

    def click(self, window: Any, item: Any) -> Generator[Wait, None, None]:
        """Click the center of a control, after scrolling the page so that it is on screen."""
        flick = item
        while flick is not None and not str(flick.metaObject().className()).startswith(
            "QQuickFlick"
        ):
            flick = flick.parentItem()
        for _ in range(5):
            y = center_of(item).y()
            if flick is None or 0 <= y < window.height():
                break
            top = flick.property("contentY") + y - window.height() / 2
            flick.setProperty(
                "contentY", max(0.0, min(top, flick.property("contentHeight") - flick.height()))
            )
            yield pause(0.3)
        QTest.mouseClick(window, LEFT, NO_MOD, center_of(item))

    def close_page(self, host: Any, dialog: Any) -> Generator[Wait, None, bool]:
        """Close a dialog page with Esc; whether the window is usable again."""
        yield from self.activate(dialog)
        yield from self.press(dialog, KEY.Key_Escape)
        yield Wait(lambda: not host.property("modalOpen"), "dialog page closed", 10.0)
        yield Wait(lambda: not dialog_windows(), "dialog window gone", 10.0)
        return not host.property("blocked")

    def step_preferences(self, host: Any, other: Any) -> Generator[Wait, None, None]:
        """``settings.*``: the dialog of ``host`` changes both windows and the saved file."""
        dialog = yield from self.open_page(host, KEY.Key_Comma, MOD.ControlModifier)
        self.report.step(
            "settings.dialog_opens_and_blocks",
            bool(host.property("blocked")) and not other.property("blocked"),
            dialog=dialog.title(),
        )
        self.file_portals_name_their_filters(host)
        yield from self.preference_background(host, other)
        yield from self.preference_controls(host, other, dialog)
        yield from self.preference_reload(host)
        yield from self.preference_restore(host, other, dialog)
        ok = yield from self.close_page(host, dialog)
        self.report.step("settings.dialog_closes", ok)

    def file_portals_name_their_filters(self, host: Any) -> None:
        """The open dialogs go through the FileChooser portal, which shows each filter's name."""
        models = host.findChild(QObject, "filePortal")
        images = self.control(host, "hdriPortal")
        model_names = [entry["name"] for entry in models.property("filters")] if models else []
        image_names = [entry["name"] for entry in images.property("filters")]
        self.report.step(
            "settings.file_portals_name_their_filters",
            model_names == ["3D Models", "All Files"] and image_names == ["HDRI Images"],
            models=model_names,
            images=image_names,
        )

    def preference_background(self, host: Any, other: Any) -> Generator[Wait, None, None]:
        """The background color reaches both windows and, after the delay, the saved file."""
        self.control(host, "backgroundColor").setProperty(
            "color", QColor.fromRgbF(*OTHER_BACKGROUND)
        )
        yield pause(0.5)
        pictures = yield from self.settle_all((host, other))
        for window in (host, other):
            self.background_is(
                f"settings.background_color_is_visible.{'host' if window is host else 'other'}",
                window,
                pictures[id(window)],
                OTHER_BACKGROUND,
            )
        yield pause(0.9)  # the delayed save
        from solid_common import settings_file

        saved = json.loads(settings_file().read_text(encoding="utf-8"))
        self.report.step(
            "settings.saved",
            tuple(round(c, 3) for c in saved["background_color"]) == OTHER_BACKGROUND,
            path=str(settings_file()),
        )

    def preference_controls(
        self, host: Any, other: Any, dialog: Any
    ) -> Generator[Wait, None, None]:
        """Combo boxes, switches and the slider reach the settings; a real click flips a switch."""
        before = yield from self.settle_all((host, other))
        for name, index, field in (
            ("skyboxCombo", 2, "skybox"),
            ("antialiasingCombo", 3, "antialiasing"),
            ("upAxisCombo", 1, "up_direction"),
        ):
            combo = self.control(host, name)
            old = getattr(self.state.settings, field)
            combo.setProperty("currentIndex", index)
            combo.activated.emit(index)
            yield pause(0.2)
            self.report.step(
                f"settings.{name}_reaches_the_settings",
                getattr(self.state.settings, field) != old,
                value=str(getattr(self.state.settings, field)),
            )
        slider = self.control(host, "lightIntensity")
        slider.setProperty("value", 2.3)
        slider.moved.emit()
        counts = []
        for window in (host, other):
            count, _image = yield from self.changes(window, before[id(window)])
            counts.append(count)
        self.report.step(
            "settings.applied_to_every_window",
            all(c > MIN_CHANGE for c in counts),
            changed_pixels=counts,
        )
        self.report.step(
            "settings.slider_reaches_the_settings",
            abs(self.state.settings.light_intensity - 2.3) < 1e-6,
            value=self.state.settings.light_intensity,
        )
        switch = self.control(host, "toneMapping")
        before_tone = self.state.settings.tone_mapping
        yield from self.click(dialog, switch)
        yield pause(0.4)
        self.report.step(
            "settings.a_click_on_a_switch_flips_it",
            self.state.settings.tone_mapping is not before_tone,
            before=before_tone,
            after=self.state.settings.tone_mapping,
        )

    def preference_reload(self, host: Any) -> Generator[Wait, None, None]:
        """A change made elsewhere (another window) is shown by the open dialog."""
        self.backend.setSkybox(1)
        self.backend.setUpAxis(4)
        yield pause(0.3)
        combo_skybox = self.control(host, "skyboxCombo").property("currentIndex")
        combo_up = self.control(host, "upAxisCombo").property("currentIndex")
        collected = self.backend.preferencesState()
        self.report.step(
            "settings.dialog_round_trip",
            combo_skybox == 1
            and combo_up == 4
            and collected["skybox"] == combo_skybox
            and collected["upAxis"] == combo_up,
            skybox=combo_skybox,
            up_axis=combo_up,
        )

    def preference_restore(self, host: Any, other: Any, dialog: Any) -> Generator[Wait, None, None]:
        """Restore Defaults brings the preferences back but keeps the grid and the edges."""
        yield from self.activate(dialog)
        before = self.state.settings
        shown = (before.grid, bool(before.edges))
        button = self.control(host, "restoreDefaults")
        yield from self.click(dialog, button)
        yield pause(0.9)
        settings = self.state.settings
        defaults = self.state.default_settings
        wanted = defaults.model_copy(update={"grid": before.grid, "edges": before.edges})
        self.report.step(
            "settings.restore_defaults_keeps_grid_and_edges",
            defaults != libsolid.ViewerSettings()
            and settings == wanted
            and settings.background_color == defaults.background_color
            and settings.light_intensity == defaults.light_intensity == 2.0
            and (settings.grid, bool(settings.edges)) == shown
            and shown == (True, True)
            and self.control(host, "skyboxCombo").property("currentIndex")
            == self.backend.preferencesState()["skybox"],
            grid_edges_before=shown,
            grid_edges_after=(settings.grid, bool(settings.edges)),
            background=settings.background_color,
        )

    # -- the other pages ----------------------------------------------------------------------

    def step_other_pages(self, window: Any) -> Generator[Wait, None, None]:
        """``ui.*``: the shortcuts page and the About page open, show their texts and close."""
        pages = [("shortcuts", True), ("about", False)]
        for name, by_key in pages:
            yield from self.activate(window)
            if by_key:
                yield from self.press(
                    window, KEY.Key_Slash, MOD.ControlModifier | MOD.ShiftModifier
                )
            else:
                invoke(window, "aboutRequested")
            yield Wait(lambda: bool(window.property("modalOpen")), f"{name} page", 10.0)
            yield Wait(lambda: bool(dialog_windows()), f"{name} window", 10.0)
            yield pause(0.7)
            dialog = dialog_windows()[0]
            title = dialog.title()
            image = grab(dialog)
            closed = yield from self.close_page(window, dialog)
            self.report.step(
                f"ui.{name}_page_opens_and_closes",
                closed
                and image.size > 0
                and len(set(map(tuple, image[::40, ::40].reshape(-1, 4)))) > 3,
                title=title,
            )

    # -- the end ----------------------------------------------------------------------------

    def step_close_second(self, first: Any, second: Any) -> Generator[Wait, None, None]:
        """``windows.first_survives_closing_the_second``: Ctrl+W on the second window."""
        yield from self.activate(second)
        yield from self.press(second, KEY.Key_W, MOD.ControlModifier)
        yield from self.wait_for_windows(1)
        yield from self.activate(first)
        before = yield from self.settled(first)
        yield from self.press(first, KEY.Key_G)
        count, _after = yield from self.changes(first, before)
        self.report.step(
            "windows.first_survives_closing_the_second",
            solid_windows() == [first]
            and bool(view_of(first).property("hasGraphics"))
            and count > MIN_CHANGE,
            changed_pixels=count,
        )

    def saved_edges(self) -> bool | None:
        """The ``edges`` preference in ``settings.json`` right now."""
        from solid_common import settings_file

        saved = json.loads(settings_file().read_text(encoding="utf-8"))
        # Only what differs from the defaults is written: a missing key is the default.
        edges = saved["edges"] if "edges" in saved else self.state.default_settings.edges
        return None if edges is None else bool(edges)

    def step_quit(self, window: Any) -> Generator[Wait, None, None]:
        """``quit.*``: Ctrl+Q after a change that the delayed save is not allowed to write.

        The scheduler of the application is told to wait for ten minutes from now on, so the only
        way for the change to reach the file is the flush at quit.
        """
        yield from self.activate(window)
        self.report.step("quit.windows_before", len(solid_windows()) == 1)
        yield pause(0.8)  # let the pending save of earlier changes happen
        before = bool(self.backend.property("edgesEnabled"))
        self.hold_saves = True
        yield from self.press(window, KEY.Key_E)
        yield pause(0.9)  # longer than the save delay
        self.expected_edges = not before
        self.report.step(
            "settings.not_saved_before_quit",
            bool(self.saved_edges()) is before,
            saved=self.saved_edges(),
            changed_to=not before,
        )
        yield from self.press(window, KEY.Key_Q, MOD.ControlModifier)
        yield Wait(lambda: not solid_windows(), "windows closed by Ctrl+Q", 20.0)

    # -- scenario "close" -------------------------------------------------------------------

    def steps_close(self) -> Generator[Wait, None, None]:
        """Close windows one by one: the application leaves with the last one."""
        yield from self.wait_for_windows(1)
        first = solid_windows()[0]
        self.spy_on_the_application()
        view = view_of(first)
        yield from self.activate(first)
        self.report.step(
            "close.first_window_is_empty",
            not view.property("hasModel") and not first.property("showView"),
            title=first.title(),
            has_model=view.property("hasModel"),
            has_graphics=view.property("hasGraphics"),
            show_view=first.property("showView"),
        )
        # A window that is closed before its view ever attached graphics (the first frame is
        # drawn from the event loop, so nothing has been drawn when the call returns): the
        # application has nothing to wait for and destroys it.
        known = [first]
        self.backend.requestNewWindow()
        fresh = [w for w in QGuiApplication.allWindows() if w.property("view") is not None]
        second = next(w for w in fresh if w is not first)
        graphics = bool(view_of(second).property("hasGraphics"))
        second.close()
        yield from self.wait_for_windows(1)
        yield Wait(
            lambda: not any(w is second for w in QGuiApplication.allWindows()), "destroyed", 10.0
        )
        self.report.step(
            "close.window_closed_before_its_graphics",
            solid_windows() == known and not graphics,
            windows=[w.title() for w in solid_windows()],
            had_graphics=graphics,
        )
        # A window that renders a model is closed while another stays: the focus comes back.
        yield from self.activate(first)
        yield from self.press(first, KEY.Key_N, MOD.ControlModifier)
        third = yield from self.open_window([first])
        yield from self.load_model(third, MODEL)
        yield from self.activate(third)
        yield from self.settled(third)
        yield from self.press(third, KEY.Key_W, MOD.ControlModifier)
        yield from self.wait_for_windows(1)
        self.report.step(
            "close.window_with_graphics_closed",
            solid_windows() == [first],
            windows=[w.title() for w in solid_windows()],
        )
        yield from self.activate(first)
        yield from self.press(first, KEY.Key_W, MOD.ControlModifier)
        # Nothing else is done: the application must leave by itself (checked in after_run).
        yield Wait(lambda: not solid_windows(), "last window closed", 20.0)

    # -- scenario "loading" -----------------------------------------------------------------

    def second_window_loading_steps(
        self, second: Any, models: LoadingModels
    ) -> Generator[Wait, None, None]:
        """The spinner in a window without a model yet, after a failure and during a restore.

        Leaves ``second`` loading another model, with the large one on screen.
        """
        invoke(second, "openPath", str(models.large))
        yield pause(0.8)
        # Before the first model of a window arrives, its view holds nothing undefined: one color
        # around the spinner.
        left, top, right, bottom = view_rect(second)
        # Inset: a descender of the header's "Loading…" reaches one row into the rectangle.
        top += round(4 * second.devicePixelRatio())
        image = grab(second)
        was_spinning = spinning(second)
        box = item_rect(second, spinner_of(second))
        yield pause(0.25)
        later = grab(second)
        loading = bool(second.property("loading"))
        colors = colors_around(image, (left, top, right, bottom), box)
        self.report.step(
            "loading.empty_view_is_clean",
            loading and colors == 1,
            load_in_progress=loading,
            colors=colors,
        )
        drawn = len(np.unique(image[box[1] : box[3], box[0] : box[2]].reshape(-1, 4), axis=0))
        moved = changed_in(image, later, box)
        self.report.step(
            "loading.spinner_over_empty_view",
            loading and was_spinning and drawn > 2 and moved > SPINNER_MOTION,
            colors_of_the_spinner=drawn,
            moved_pixels=moved,
        )

        # A load that fails after the one in progress: the spinner stays until the failure.
        said = len(self.toasts)
        invoke(second, "openPath", str(DATA_DIR / "broken.glb"))
        was_spinning = spinning(second)
        yield Wait(lambda: not second.property("loading"), "both loads over", 60.0)
        yield from self.settled(second)
        failed = [text for text in self.toasts[said:] if "broken.glb" in text]
        self.report.step(
            "loading.spinner_gone_after_failure",
            was_spinning
            and len(failed) == 1
            and not_spinning(second)
            and second.property("modelName") == models.large.name,
            toasts=self.toasts[said:],
        )

        # Hiding releases the graphics, showing attaches them again, which loads the model again.
        view = view_of(second)
        toasts, folder = list(self.toasts), self.state.last_folder
        second.hide()
        yield Wait(lambda: not view.property("hasGraphics"), "release", 30.0)
        idle = not view.property("loading")
        second.show()
        yield Wait(lambda: spinning(second), "spinner of the restore", 5.0)
        yield Wait(lambda: not second.property("loading"), "model restored", 60.0)
        yield from self.settled(second)
        self.report.step(
            "loading.restore_shows_spinner",
            idle
            and not_spinning(second)
            and second.property("modelName") == models.large.name
            and self.toasts == toasts
            and self.state.last_folder == folder,
            toasts_before=len(toasts),
            toasts_after=len(self.toasts),
            last_folder=str(self.state.last_folder),
        )

        invoke(second, "openPath", str(models.other_large))
        yield pause(0.5)

    def steps_loading(self, scratch: Path) -> Generator[Wait, None, None]:
        """Large loads: the interface stays alive, and closing and quitting do not wait."""
        models = LoadingModels.create(scratch)
        yield from self.wait_for_windows(1)
        window = solid_windows()[0]
        self.spy_on_the_application()
        self.watch_view(window)
        view = view_of(window)
        self.backend.update_settings(plain_settings(BACKGROUND))

        def shows(target: Any, path: Path) -> bool:
            return target.property("modelName") == path.name and not target.property("loading")

        def frames() -> int:
            return int(view.diagnostics()["frames"])

        yield from self.activate(window)
        invoke(window, "openPath", str(models.small))
        yield Wait(lambda: shows(window, models.small), "small model", 30.0)
        before = yield from self.settled(window)
        rect = view_rect(window)

        # 1. During a load the event loop runs, frames are drawn and the old model stays.
        started = time.monotonic()
        invoke(window, "openPath", str(models.large))
        yield pause(0.3)
        request_started = time.monotonic()
        view.scroll(0.0)
        view.setOption("render.effect.tone_mapping", False)
        request_seconds = time.monotonic() - request_started
        count = frames()
        ticks = [time.monotonic()]
        end = ticks[0] + 1.0

        def sample() -> bool:
            ticks.append(time.monotonic())
            view.update()
            return ticks[-1] >= end

        yield Wait(sample, "frames during the load")
        longest = max(b - a for a, b in zip(ticks, ticks[1:]))
        count = frames() - count
        during = grab(window)
        was_spinning = spinning(window)
        box = item_rect(window, spinner_of(window))
        yield pause(0.25)
        later = grab(window)
        in_flight = bool(window.property("loading"))
        self.report.step(
            "loading.frames_keep_coming",
            in_flight and count >= 10 and longest < 0.5 and request_seconds < 0.1,
            load_in_progress=in_flight,
            frames=count,
            longest_gap=round(longest, 3),
            request_seconds=round(request_seconds, 4),
        )
        changed = changed_pixels(without(before, box), without(during, box), rect)
        self.report.step(
            "loading.old_picture_kept",
            bool(window.property("loading")) and changed <= SAME_PICTURE,
            changed_pixels=changed,
        )
        # The composited picture: a spinner behind the view item would change nothing in it.
        covered, moved = changed_in(before, during, box), changed_in(during, later, box)
        self.report.step(
            "loading.spinner_over_old_model",
            was_spinning and in_flight and covered > SPINNER_COVER and moved > SPINNER_MOTION,
            rect=box,
            covered_pixels=covered,
            moved_pixels=moved,
        )
        yield Wait(lambda: shows(window, models.large), "large model", 60.0)
        load_seconds = time.monotonic() - started
        after = yield from self.settled(window)
        changed = changed_pixels(before, after, rect)
        self.report.step(
            "loading.large_model_shown",
            changed > MIN_CHANGE,
            changed_pixels=changed,
            load_seconds=round(load_seconds, 2),
        )
        self.report.step("loading.spinner_gone_after_load", not_spinning(window))

        # 2. A second window: its first model, a failure, a new attach, then it is closed while
        # it loads.
        self.backend.requestNewWindow()
        second = yield from self.open_window([window])
        yield from self.second_window_loading_steps(second, models)
        loading = bool(second.property("loading")) and (
            second.property("modelName") == models.large.name
        )
        count = frames()
        closed_at = time.monotonic()
        second.close()
        call_seconds = time.monotonic() - closed_at
        second = None  # the window must be free to go
        yield Wait(
            lambda: sum(w.property("view") is not None for w in QGuiApplication.allWindows()) == 1,
            "second window destroyed",
        )
        gone_seconds = time.monotonic() - closed_at

        def first_renders() -> bool:
            view.update()
            return frames() >= count + 3

        yield Wait(first_renders, "the first window renders", 2.0)
        self.report.step(
            "loading.close_window_returns_at_once",
            loading and call_seconds < 0.5 and gone_seconds < 1.0,
            load_in_progress=loading,
            call_seconds=round(call_seconds, 3),
            gone_seconds=round(gone_seconds, 3),
        )
        yield pause(load_seconds * 1.5)  # the abandoned load ends

        # 3. Quit while a model loads.
        yield from self.activate(window)
        invoke(window, "openPath", str(models.other_large))
        yield pause(0.5)
        yield Wait(lambda: QGuiApplication.focusWindow() is window, "focus to quit", 20.0)
        self.quit_in_flight = bool(window.property("loading")) and (
            window.property("modelName") == models.large.name
        )
        if QGuiApplication.platformName() == "xcb":
            self.probe.xids = [int(window.winId())]
            assert JoinProbe.window_exists(self.probe.xids[0])
        self.quit_at = time.monotonic()
        QTest.keyClick(window, KEY.Key_Q, MOD.ControlModifier)
        yield Wait(lambda: not solid_windows(), "windows closed by Ctrl+Q", 20.0)

    # -- scenario "switching" ---------------------------------------------------------------

    def steps_switching(self, scratch: Path) -> Generator[Wait, None, None]:
        """Switch between very large models far quicker than one of them loads."""
        report = self.report
        models = large_folder(scratch, self.model_format)
        colors = [color for _shape, color, _rgb in SWITCHING_MODELS]
        yield from self.wait_for_windows(1)
        window = solid_windows()[0]
        self.spy_on_the_application()
        self.watch_view(window)  # operationFailed goes to self.failures
        view = view_of(window)
        yield from self.activate(window)
        started: list[str] = []
        loaded: list[str] = []
        view.loadStarted.connect(lambda path: started.append(Path(path).name))
        view.modelLoaded.connect(lambda info: loaded.append(Path(info["path"]).name))
        view.loadFailed.connect(lambda path, kind, message: self.failures.append(message))

        def idle() -> bool:
            return not view.property("loading") and not_spinning(window)

        def frames() -> int:
            return int(view.diagnostics()["frames"])

        self.backend.update_settings(plain_settings(BACKGROUND))
        opened_at = time.monotonic()
        invoke(window, "openPath", str(models[0]))
        yield Wait(
            lambda: bool(view.property("hasModel")) and idle(),
            "first large model",
            SWITCHING_LOAD_TIMEOUT,
        )
        load_seconds = time.monotonic() - opened_at
        image = yield from self.settled(window)
        shown_color = model_color(image, view_rect(window))
        report.step(
            "switching.first_model_shown",
            window.property("modelName") == models[0].name
            and window.property("subtitle") == f"1 / {len(models)}"
            and shown_color == colors[0],
            title=window.property("modelName"),
            subtitle=window.property("subtitle"),
            load_seconds=round(load_seconds, 2),
            color=shown_color,
            megabytes=round(models[0].stat().st_size / 1e6),
        )

        if not load_outlasts_a_burst(load_seconds):
            # The premise of the steps below does not hold: test_windows.py skips the test.
            report.step("switching.load_too_short", True, load_seconds=round(load_seconds, 2))
            yield Wait(lambda: QGuiApplication.focusWindow() is window, "focus to quit", 20.0)
            QTest.keyClick(window, KEY.Key_Q, MOD.ControlModifier)
            yield Wait(lambda: not solid_windows(), "windows closed by Ctrl+Q", 20.0)
            return
        interval = switching_interval(load_seconds)
        index = 0
        for burst, moves in SWITCHING_BURSTS:
            yield from self.activate(window)
            before = window.property("modelName")
            before_color = colors[index]
            started.clear()
            loaded.clear()
            calls: list[float] = []
            followed: list[bool] = []
            ticks = [time.monotonic()]
            presented = frames()
            first = (index + moves[0]) % len(models)
            for move in moves:
                index = (index + move) % len(models)
                yield Wait(lambda: QGuiApplication.focusWindow() is window, "focus for a key", 20.0)
                called = time.monotonic()
                QTest.keyClick(window, KEY.Key_Right if move > 0 else KEY.Key_Left)
                calls.append(time.monotonic() - called)
                until = time.monotonic() + interval

                def sample(end: float = until) -> bool:
                    ticks.append(time.monotonic())
                    view.update()
                    return ticks[-1] >= end

                yield Wait(sample, f"{burst}: between two requests")
                followed.append(view.property("navigatorIndex") == index)
            burst_seconds = ticks[-1] - ticks[0]
            longest = max(b - a for a, b in zip(ticks, ticks[1:]))
            drawn = frames() - presented
            during = (
                window.property("modelName"),
                window.property("subtitle"),
                spinning(window),
                list(loaded),
            )
            heartbeat = Heartbeat(view.update)
            yield Wait(heartbeat.during(0.15), f"{burst}: before the picture")
            during_color = model_color(grab(window), view_rect(window))
            heartbeat.resume()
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
                drawn >= len(moves) and longest < 0.5,
                frames=drawn,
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
            image = yield from self.settled(window)
            final_color = model_color(image, view_rect(window))
            report.step(
                f"switching.{burst}.picture_is_of_the_last_request",
                final_color == colors[index],
                color=final_color,
                expected_color=colors[index],
            )
            report.step(
                f"switching.{burst}.ends_on_the_last_request",
                window.property("modelName") == target
                and window.property("subtitle") == f"{index + 1} / {len(models)}"
                and Path(view.property("currentPath")) == models[index],
                expected=target,
                title=window.property("modelName"),
                subtitle=window.property("subtitle"),
            )
            # The load the first key started runs to its end; of the others, only the last one
            # requested is loaded.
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
            not self.failures and not self.toasts,
            failures=list(self.failures),
            toasts=list(self.toasts),
        )
        yield Wait(lambda: QGuiApplication.focusWindow() is window, "focus to quit", 20.0)
        QTest.keyClick(window, KEY.Key_Q, MOD.ControlModifier)
        yield Wait(lambda: not solid_windows(), "windows closed by Ctrl+Q", 20.0)


# -- scenario "processes" ---------------------------------------------------------------------


class ProcessTest:
    """Real ``python -m solid_qt`` processes: single instance and SIGINT."""

    def __init__(self, timeout: float) -> None:
        self.report = Report("qt-app-processes")
        self.timeout = timeout
        self.scratch = Path(tempfile.mkdtemp(prefix="solid-proc-"))
        self.env = {
            name: value for name, value in os.environ.items() if name != "XDG_ACTIVATION_TOKEN"
        }
        self.processes: list[tuple[subprocess.Popen[str], TextIO]] = []

    def start(self, *arguments: str) -> tuple[subprocess.Popen[str], TextIO]:
        """Start ``python -m solid_qt``; its standard error goes to a file."""
        errors = tempfile.TemporaryFile("w+", encoding="utf-8")
        process = subprocess.Popen(
            [sys.executable, "-X", "faulthandler", "-P", "-m", "solid_qt", *arguments],
            env=self.env,
            stdin=subprocess.DEVNULL,
            stdout=subprocess.PIPE,
            stderr=errors,
            text=True,
            cwd=self.scratch,
        )
        self.processes.append((process, errors))
        return process, errors

    @staticmethod
    def wait_for(condition: Callable[[], bool], seconds: float) -> bool:
        """Poll a condition."""
        end = time.monotonic() + seconds
        while time.monotonic() < end:
            if condition():
                return True
            time.sleep(0.1)
        return False

    @staticmethod
    def finish(
        process: subprocess.Popen[str], errors: TextIO, seconds: float
    ) -> tuple[int, str, str]:
        """Wait for a process to leave: its status, standard output and standard error."""
        try:
            out, _ = process.communicate(timeout=seconds)
        except subprocess.TimeoutExpired:
            process.kill()
            out, _ = process.communicate()
            status = -9
        else:
            status = process.returncode
        errors.seek(0)
        return status, out or "", errors.read()

    @staticmethod
    def last_folder() -> str | None:
        """The folder of the last model the running instance opened (its saved window state)."""
        from solid_common import state_file

        try:
            data = json.loads(state_file().read_text(encoding="utf-8"))
        except (OSError, ValueError):
            return None
        folder = data.get("last_folder")
        return str(folder) if folder else None

    def run(self) -> int:
        """Run the scenario and return the exit status of the test."""
        try:
            self.single_instance()
        except Exception as error:  # the report must be printed whatever happened
            self.report.step("script", False, error=repr(error))
        finally:
            for process, errors in self.processes:
                if process.poll() is None:
                    process.kill()
                    process.communicate()
                errors.close()
            shutil.rmtree(self.scratch, ignore_errors=True)
        return self.report.emit()

    def single_instance(self) -> None:
        """The steps: first instance, second launches, SIGINT."""
        from solid_qt import _config, instance_message

        socket_path = Path(
            instance_message.server_name(
                _config.APP_ID, os.getuid(), self.env.get("XDG_RUNTIME_DIR")
            )
        )
        first, first_errors = self.start(str(MODEL))
        listening = self.wait_for(socket_path.exists, 40)
        self.report.step("instance.first_process_listens", listening, socket=str(socket_path))
        shows_model = self.wait_for(lambda: self.last_folder() == str(DATA_DIR), 40)
        self.report.step(
            "instance.first_process_opened_its_file", shows_model, folder=self.last_folder()
        )

        other = self.scratch / "other"
        other.mkdir()
        elsewhere = other / "elsewhere.obj"
        shutil.copy(CUBE, elsewhere)
        second, second_errors = self.start(str(elsewhere))
        status, out, err = self.finish(second, second_errors, 30)
        self.report.step("instance.second_launch_exits_0", status == 0 and out == "", status=status)
        self.report.step(
            "instance.second_launch_stderr_clean",
            not qt_stderr_problems(err),
            problems=qt_stderr_problems(err),
        )
        handed_over = self.wait_for(lambda: self.last_folder() == str(other), 15)
        self.report.step(
            "instance.first_process_opened_the_file_of_the_second",
            handed_over and first.poll() is None,
            folder=self.last_folder(),
        )
        bare, bare_errors = self.start()
        status, out, err = self.finish(bare, bare_errors, 30)
        self.report.step(
            "instance.launch_without_file_exits_0",
            status == 0 and not qt_stderr_problems(err) and first.poll() is None,
            status=status,
            problems=qt_stderr_problems(err),
        )

        first.send_signal(signal.SIGINT)
        status, out, err = self.finish(first, first_errors, 30)
        self.report.step("quit.sigint_exit_status", status == 0, status=status)
        self.report.step(
            "quit.sigint_stderr_clean",
            not qt_stderr_problems(err),
            problems=qt_stderr_problems(err),
            stderr=err[-2000:] if qt_stderr_problems(err) else "",
        )
        self.report.step("quit.sigint_stdout_empty", out == "", stdout=out[-500:])
        self.report.step("quit.sigint_removed_the_socket", not socket_path.exists())
        self.report.step(
            "quit.sigint_saved_the_state",
            self.last_folder() == str(other),
            folder=self.last_folder(),
        )


# -- entry point ------------------------------------------------------------------------------


def run_application(test: QtAppTest) -> int:
    """Run ``solid_qt.__main__.main`` with the test hooked onto ``SolidApplication.run``."""
    from solid_qt import _config
    from solid_qt.__main__ import main as solid_main
    from solid_qt.application import SolidApplication

    from solid_qt.application import QtScheduler

    original = SolidApplication.run
    schedule = QtScheduler.schedule

    def held(self: Any, delay_ms: int, callback: Callable[[], None]) -> object:
        """The delayed save, unless the test holds it back (see ``QtAppTest.step_quit``)."""
        return schedule(self, 600_000 if test.hold_saves else delay_ms, callback)

    def hooked(self: Any) -> int:
        test.start(self)
        status: int = original(self)
        test.after_run(status)
        return status

    arguments = ["solid", str(MODEL)] if test.scenario == "app" else ["solid"]
    with (
        mock.patch.object(_config, "DEFAULT_SETTINGS_FILE", str(SHIPPED_DEFAULTS)),
        mock.patch.object(libsolid.Runtime, "join_render_threads", test.probe),
        mock.patch.object(SolidApplication, "run", hooked),
        mock.patch.object(QtScheduler, "schedule", held),
    ):
        status = solid_main(arguments)
    if status != 0 and "quit.exit_status" not in test.report.steps:
        test.report.step("quit.exit_status", False, status=status)
    return test.report.emit()


def main() -> int:
    """Entry point."""
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0] if __doc__ else None)
    parser.add_argument("--timeout", type=float, default=40.0, help="seconds before giving up")
    parser.add_argument(
        "--scenario",
        choices=("app", "close", "loading", "switching", "processes"),
        default="app",
    )
    parser.add_argument("--scratch", type=Path, help="where large models are written")
    parser.add_argument("--format", choices=SWITCHING_FORMATS, default="obj", dest="model_format")
    arguments = parser.parse_args()
    if arguments.scenario in ("loading", "switching") and arguments.scratch is None:
        parser.error(f"--scenario {arguments.scenario} needs --scratch")
    if arguments.scenario == "processes":
        return ProcessTest(arguments.timeout).run()
    test = QtAppTest(arguments.timeout, arguments.scenario, arguments.scratch)
    test.model_format = arguments.model_format
    status = run_application(test)
    test.dispose()
    del test
    gc.collect()
    return status


if __name__ == "__main__":
    raise SystemExit(main())
