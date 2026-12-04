"""Qt Quick window test: libsolid rendering from Python through the Solid.Viewer QML plugin.

Run by test_windows.py in its own process. The layout is in qt_window.qml (plain Qt Quick, no
Kirigami). The 3D item is ``SolidView`` of the C++ QML plugin in ``src/qt/plugin``: Python only
loads the QML, calls the invokables of the item and reads its properties and signals. No Qt Quick
type is subclassed here, and no Python runs on the render thread. Steps (see spikes/PLAN.md,
"Window tests", and spikes/QT_PLUGIN.md):

1. select desktop OpenGL (``SolidGraphics.configure()``) before the window exists; the plugin
   creates the context and attaches the graphics in the first frame of the renderer;
2. set the options and ask for the asymmetric model;
3. receive ``modelLoaded`` on the GUI thread without any user input;
4. grab the composited window (``grabWindow``) with a native overlay item over the 3D view;
5. check the background, the overlay and the model orientation in the pixels;
6. resize the window (once, then twenty times) and check the new frame;
7. hide the window directly from Python (the scene graph is invalidated, the plugin releases the
   graphics with the context current), show it again (new renderer) and check the model;
8. close directly from Python; the renderer is destroyed with the context current; exit 0.

libsolid draws on its own thread, so the waits are for a picture that stopped changing and passes
the checks, never for a number of renders alone.

Added checks: ``Runtime.join_render_threads()`` called from Python ends the render thread of the
plugin's viewer (the application relies on it), libsolid.so is mapped once although both
``import libsolid`` and the plugin use it, the runtime is initialized by the plugin only,
``hide()``, ``show()`` and ``close()`` never block, the view survives being destroyed and
recreated, and ``ViewerSettings.to_options()`` applied through ``SolidView.setOption`` reaches the
pixels.

PySide6 notes: properties of the item are read with ``view.property("name")`` (they are not
attributes), and enumerations are passed as ``int``.
"""

from __future__ import annotations

import argparse
import gc
import os
import re
import sys
import threading
import time
from collections.abc import Callable, Generator
from pathlib import Path
from typing import Any

import numpy as np
from PySide6.QtCore import QCoreApplication, QObject, QThread, QTimer, QUrl
from PySide6.QtGui import QGuiApplication, QImage
from PySide6.QtQml import QQmlApplicationEngine
from PySide6.QtQuick import QQuickWindow, QSGRendererInterface

import libsolid
from window_common import (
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
    plain_settings,
)

QML_FILE = Path(__file__).resolve().parent / "qt_window.qml"
RESIZED = (520, 380)
RESIZES = 20
EXPECTED_BACKEND = {"wayland": "egl", "xcb": "glx"}
MAX_CALL_SECONDS = 3.0
"""A direct hide(), show() or close() that takes longer than this is reported as blocking."""


# SolidView enumerations are passed as int, see src/qt/plugin/solid_view.hpp.
GESTURE_ORBIT, GESTURE_PAN, GESTURE_DOLLY = 0, 1, 2
VIEW_FRONT, VIEW_TOP = 0, 4


def mapped_libraries() -> dict[str, Any]:
    """Describe what /proc/self/maps says about libsolid, the binding and the plugin."""
    solid_paths: set[str] = set()
    solid_files: set[tuple[str, str]] = set()
    binding = plugin = False
    for line in Path("/proc/self/maps").read_text(encoding="utf-8").splitlines():
        fields = line.split(maxsplit=5)
        if len(fields) < 6:
            continue
        path = fields[5].removesuffix(" (deleted)")
        name = Path(path).name
        if re.fullmatch(r"libsolid\.so(\.\d+)*", name):
            solid_paths.add(path)
            solid_files.add((fields[3], fields[4]))  # device and inode: one file, whatever its name
        elif name.startswith("_core.") and name.endswith(".so"):
            binding = True
        elif name == "libsolid_qt_viewer.so":
            plugin = True
    return {
        "libsolid": sorted(solid_paths),
        "files": len(solid_files),
        "binding": binding,
        "plugin": plugin,
    }


class App:
    """Drives the window through the steps and records the results."""

    def __init__(self, timeout: float, report: Report) -> None:
        self.report = report
        self.timeout = timeout
        self.gui_native_id = threading.get_native_id()
        self.loaded: list[dict[str, Any]] = []
        self.loaded_on_gui_thread: list[bool] = []
        self.failed: list[tuple[str, int, str]] = []
        self.operation_errors: list[str] = []
        self.qml_warnings: list[str] = []
        self.finished = False
        self.engine_destroyed = False
        self.final_diagnostics: dict[str, Any] = {}
        self.timer = QTimer()
        self.timer.setInterval(20)
        self.timer.timeout.connect(self._tick)
        self.watchdog = QTimer()
        self.watchdog.setSingleShot(True)
        self.watchdog.timeout.connect(self._on_timeout)
        self.script_runner = Script(self.script(), self.report, self.diagnostics)

        # The graphics API must be chosen after the engine exists (the singleton lives in it)
        # and before the window is created by the QML file.
        self.engine = QQmlApplicationEngine()
        self.engine.warnings.connect(self._on_warnings)
        self.engine.addImportPath(os.environ["SOLID_QML_IMPORT_PATH"])
        graphics = self.engine.singletonInstance("Solid.Viewer", "SolidGraphics")
        configured = bool(graphics is not None and graphics.configure())
        report.step("0.graphics_configured", configured)
        self.engine.load(QUrl.fromLocalFile(str(QML_FILE)))
        roots = self.engine.rootObjects()
        if not roots:
            raise RuntimeError(f"cannot load {QML_FILE}: {self.qml_warnings}")
        self.window: QQuickWindow = roots[0]
        self.loader = self.window.findChild(QObject, "loader")
        self.marker = self.window.findChild(QObject, "marker")
        self.view = self.window.findChild(QObject, "view")
        # Hiding the window invalidates the scene graph, like losing the context would.
        self.window.setPersistentGraphics(False)
        self.window.setPersistentSceneGraph(False)
        self.bind(self.view)

    # -- view access -------------------------------------------------------------------------

    def bind(self, view: QObject) -> None:
        """Connect the signals of a (new) view."""
        view.modelLoaded.connect(self._on_loaded)
        view.loadFailed.connect(self._on_load_failed)
        view.operationFailed.connect(self.operation_errors.append)

    def prop(self, name: str) -> Any:
        """Read a property of the view (they are not attributes in PySide6)."""
        return self.view.property(name)

    def counters(self) -> dict[str, Any]:
        """The counters kept by the render thread of the plugin."""
        return dict(self.view.diagnostics())

    def diagnostics(self) -> dict[str, Any]:
        """Facts added to the report when a wait times out."""
        facts: dict[str, Any] = {
            "operation_errors": self.operation_errors,
            "load_failures": self.failed,
            "qml_warnings": self.qml_warnings,
            "loaded": len(self.loaded),
        }
        try:
            facts.update(self.counters())
            facts["hasGraphics"] = self.prop("hasGraphics")
        except RuntimeError as error:  # the view is gone
            facts["view_error"] = repr(error)
        return facts

    # -- slots: GUI thread -------------------------------------------------------------------

    def _on_warnings(self, errors: list[object]) -> None:
        self.qml_warnings.extend(str(error) for error in errors)

    def _on_loaded(self, info: dict[str, Any]) -> None:
        app = QCoreApplication.instance()
        on_gui = (
            threading.get_native_id() == self.gui_native_id
            and app is not None
            and QThread.currentThread() == app.thread()
        )
        self.loaded.append({**info, "frames": self.counters()["frames"]})
        self.loaded_on_gui_thread.append(on_gui)

    def _on_load_failed(self, path: str, kind: int, message: str) -> None:
        self.failed.append((path, kind, message))

    # -- capture -----------------------------------------------------------------------------

    def _rect(self, item: QObject) -> Rect:
        ratio = self.window.devicePixelRatio()
        origin = item.mapToScene(item.boundingRect().topLeft())
        return (
            round(origin.x() * ratio),
            round(origin.y() * ratio),
            round((origin.x() + item.width()) * ratio),
            round((origin.y() + item.height()) * ratio),
        )

    def capture(self) -> tuple[Image, Rect, Rect]:
        """Grab the composited window: the 3D view with the overlay item drawn over it."""
        grabbed: QImage = self.window.grabWindow().convertToFormat(QImage.Format.Format_RGBA8888)
        pixels = np.frombuffer(grabbed.constBits(), dtype=np.uint8)
        rows = pixels.reshape(grabbed.height(), grabbed.bytesPerLine())
        image = rows[:, : grabbed.width() * 4].reshape(grabbed.height(), grabbed.width(), 4)
        return image.copy(), self._rect(self.view), self._rect(self.marker)

    def check_device_pixels(self, name: str, image: Image, view: Rect) -> None:
        """The capture, the item and the framebuffer all have the size in device pixels."""
        ratio = self.window.devicePixelRatio()
        counters = self.counters()
        expected = (round(self.window.width() * ratio), round(self.window.height() * ratio))
        framebuffer = (counters["framebufferWidth"], counters["framebufferHeight"])
        self.report.step(
            f"{name}.device_pixels",
            image.shape[1::-1] == expected
            and framebuffer == (view[2] - view[0], view[3] - view[1]),
            capture=image.shape[1::-1],
            expected=expected,
            framebuffer=framebuffer,
            view=view,
            device_pixel_ratio=ratio,
        )

    def framed(self) -> Wait:
        """Wait for a settled picture of the model that passes the pixel checks."""
        return self.settled(lambda image, view, marker: analyze_frame(image, view, marker).ok)

    def check_frame(self, name: str) -> None:
        """Capture and run the pixel checks, also verifying device pixel sizing."""
        image, view, marker = self.capture()
        self.check_device_pixels(name, image, view)
        self.report.frame(name, analyze_frame(image, view, marker))

    def settled(self, expected: Callable[[Image, Rect, Rect], bool] | None = None) -> Wait:
        """Wait until the picture stops changing, and holds ``expected`` if given.

        The viewer of the plugin cannot be asked from here whether the requests were applied, so
        the picture itself is watched: the same four times, a tenth of a second apart.
        """
        last: Image | None = None
        calm = 0
        due = 0.0

        def stable() -> bool:
            nonlocal last, calm, due
            now = time.monotonic()
            if now < due:
                return False
            due = now + 0.1
            self.view.update()
            image, view, marker = self.capture()
            calm = calm + 1 if last is not None and np.array_equal(last, image) else 0
            last = image
            return calm >= 3 and (expected is None or expected(image, view, marker))

        return Wait(stable, "settled picture")

    # -- the script --------------------------------------------------------------------------

    def script(self) -> Generator[Wait, None, None]:
        """The 8 steps, written linearly: every ``yield`` waits for the event loop."""
        yield from self.step_context()
        if not self.report.ok:
            return
        yield from self.step_model_loaded()
        yield from self.step_pixels()
        yield from self.step_resize()
        yield from self.step_hide_show()
        yield from self.step_settings()
        yield from self.step_recreate_item()
        yield from self.step_close()

    def step_context(self) -> Generator[Wait, None, None]:
        """1-2. Options and model are requested at once; the first frame creates the context."""
        report = self.report
        view = self.view
        accepted = [
            view.setOption("render.background.color", list(BACKGROUND)),
            view.setOption("render.effect.tone_mapping", False),
            view.setOption("render.effect.antialiasing.mode", "none"),
        ]
        report.step("2.options_accepted", accepted == [True] * 3, accepted=accepted)
        view.open(str(MODEL))
        yield Wait(lambda: self.counters()["frames"] > 0, "first frame")
        yield Wait(lambda: bool(self.prop("hasGraphics")), "graphics attached")
        # The render thread of libsolid creates the engine, some time after the attach.
        yield Wait(libsolid.Runtime.is_initialized, "runtime initialized")
        report.step("runtime_initialized_by_plugin", libsolid.Runtime.is_initialized() is True)
        platform = QGuiApplication.platformName()
        counters = self.counters()
        interface = self.window.rendererInterface()
        report.step(
            "1.context",
            bool(self.prop("hasGraphics"))
            and counters["firstContext"] == EXPECTED_BACKEND.get(platform)
            and interface.graphicsApi() == QSGRendererInterface.GraphicsApi.OpenGL
            and not self.operation_errors,
            platform=platform,
            backends=[counters["firstContext"]],
            expected=EXPECTED_BACKEND.get(platform),
            device_pixel_ratio=self.window.devicePixelRatio(),
            graphics_api=str(interface.graphicsApi()),
            operation_errors=self.operation_errors,
        )
        shared = mapped_libraries()
        report.step(
            "libsolid_mapped_once",
            len(shared["libsolid"]) == 1
            and shared["files"] == 1
            and shared["binding"]
            and shared["plugin"],
            **shared,
        )
        report.step("runtime_shared", libsolid.Runtime.is_initialized() is True)

    def step_model_loaded(self) -> Generator[Wait, None, None]:
        """3. modelLoaded reaches the GUI thread with no input of any kind."""
        yield Wait(lambda: bool(self.loaded), "modelLoaded")
        info = self.loaded[0]
        self.report.step(
            "3.model_loaded_on_gui_thread",
            self.loaded_on_gui_thread[0]
            and info["path"] == str(MODEL.resolve())
            and bool(self.prop("hasModel"))
            and self.prop("currentPath") == str(MODEL.resolve())
            and self.prop("navigatorCount") >= 1
            and not self.failed,
            on_gui_thread=self.loaded_on_gui_thread[0],
            info=info,
            navigator=(self.prop("navigatorIndex"), self.prop("navigatorCount")),
            failures=self.failed,
        )

    def step_pixels(self) -> Generator[Wait, None, None]:
        """4-5. Composited capture with the overlay, pixel checks, and the camera invokables."""
        yield self.framed()
        self.check_frame("5.frame")
        counters = self.counters()
        self.report.step(
            "2.render_off_gui_thread",
            self.prop("renderOnGuiThread") is False
            and counters["frames"] > 0
            and counters["releasesOnGuiThread"] == 0,
            render_on_gui_thread=self.prop("renderOnGuiThread"),
            **counters,
        )
        # The enumerations are ints: every camera invokable must accept what Python passes.
        view = self.view
        errors: list[str] = []
        calls: tuple[tuple[str, tuple[float, ...]], ...] = (
            ("beginGesture", (GESTURE_ORBIT, 200.0, 150.0)),
            ("updateGesture", (260.0, 150.0)),
            ("endGesture", ()),
            ("scroll", (1.0,)),
            ("pinch", (1.1, 100.0, 100.0)),
            ("rotate", (10.0,)),
            ("setStandardView", (VIEW_TOP,)),
            ("setOrthographic", (True,)),
            ("setOrthographic", (False,)),
            ("resetView", ()),
        )
        for name, arguments in calls:
            try:
                getattr(view, name)(*arguments)
            except (TypeError, RuntimeError) as error:
                errors.append(f"{name}: {error!r}")
        yield self.settled()
        self.report.step(
            "camera_invokables",
            not errors and not self.operation_errors,
            errors=errors,
            operation_errors=self.operation_errors,
        )
        view.resetView()
        view.setStandardView(VIEW_FRONT)
        yield self.framed()

    def step_resize(self) -> Generator[Wait, None, None]:
        """6. Resize once and check the frame, then resize many times and check again."""
        ratio = self.window.devicePixelRatio()
        before = self.counters()["frames"]
        self.window.resize(*RESIZED)
        yield Wait(
            lambda: self.counters()["framebufferWidth"] == round(RESIZED[0] * ratio)
            and self.counters()["frames"] > before,
            "resize",
        )
        yield self.framed()
        self.check_frame("6.resized")

        for index in range(RESIZES):
            self.window.resize(300 + 7 * index, 220 + 5 * index)
            yield Wait(lambda: True, "resizing")
        self.window.resize(*RESIZED)
        yield Wait(
            lambda: self.counters()["framebufferWidth"] == round(RESIZED[0] * ratio), "last resize"
        )
        yield self.framed()
        self.check_frame("6.after_resizes")
        self.report.step("6.resizes_survived", not self.operation_errors, count=RESIZES)

    def _timed(self, action: Callable[[], None]) -> float:
        start = time.monotonic()
        action()
        return time.monotonic() - start

    def step_hide_show(self) -> Generator[Wait, None, None]:
        """7. hide() releases the graphics with the context current, show() brings them back."""
        window = self.window
        loads = len(self.loaded)
        hide_time = self._timed(window.hide)
        yield Wait(lambda: not self.prop("hasGraphics"), "released")
        counters = self.counters()
        self.report.step(
            "7.released",
            counters["releases"] >= 1
            and counters["releases"] == counters["releasesWithContext"]
            and counters["releasesOnGuiThread"] == 0
            and hide_time < MAX_CALL_SECONDS,
            hide_seconds=round(hide_time, 3),
            **counters,
        )
        show_time = self._timed(window.show)
        yield Wait(lambda: len(self.loaded) > loads and bool(self.prop("hasGraphics")), "reload")
        yield self.framed()
        counters = self.counters()
        self.report.step(
            "7.attached_again",
            bool(self.prop("hasGraphics"))
            and counters["renderers"] >= 2
            and not self.operation_errors
            and show_time < MAX_CALL_SECONDS,
            show_seconds=round(show_time, 3),
            operation_errors=self.operation_errors,
            **counters,
        )
        self.check_frame("7.recreated")

        # Quick successive cycles, the way a window manager can do it.
        durations = []
        for _ in range(3):
            durations.append(self._timed(window.hide) + self._timed(window.show))
            yield Wait(lambda: True, "cycle")
        yield Wait(lambda: bool(self.prop("hasGraphics")), "final attach")
        yield self.framed()
        self.check_frame("7.cycled")
        counters = self.counters()
        self.report.step(
            "7.cycles_did_not_block",
            max(durations) < MAX_CALL_SECONDS
            and counters["releases"] == counters["releasesWithContext"]
            and counters["releasesOnGuiThread"] == 0,
            seconds=[round(value, 3) for value in durations],
            **counters,
        )

    def step_settings(self) -> Generator[Wait, None, None]:
        """Extra. The settings of the GTK path also work through SolidView.setOption."""
        view = self.view
        options = plain_settings(OTHER_BACKGROUND).to_options()
        accepted = {name: view.setOption(name, value) for name, value in options.items()}
        r, g, b = (round(channel * 255) for channel in OTHER_BACKGROUND)
        expected = (r, g, b)
        yield self.settled(
            lambda image, region, _marker: color_matches(corner_color(image, region), expected)
        )
        image, region, _marker = self.capture()
        found = corner_color(image, region)
        self.report.step(
            "settings.applied_through_set_option",
            all(value is True for value in accepted.values())
            and not self.operation_errors
            and color_matches(found, expected),
            rejected=[name for name, value in accepted.items() if value is not True],
            operation_errors=self.operation_errors,
            expected=expected,
            found=found,
        )

        # Back to the colors of the other checks, with the same options.
        for name, value in plain_settings(BACKGROUND).to_options().items():
            view.setOption(name, value)
        yield self.framed()
        self.check_frame("settings.restored")

        # An option the engine does not know is reported, not ignored.
        view.setOption("no.such.option", True)
        yield Wait(lambda: bool(self.operation_errors), "option error")
        self.report.step(
            "settings.unknown_option_reported",
            "no.such.option" in self.operation_errors[-1],
            errors=list(self.operation_errors),
        )
        self.operation_errors.clear()

    def step_recreate_item(self) -> Generator[Wait, None, None]:
        """Extra. A renderer may outlive its item: destroy and recreate the item (twice)."""
        loader = self.loader
        for round_ in range(2):
            loader.setProperty("active", False)
            yield Wait(lambda: loader.property("item") is None, "item gone")
            yield Wait(lambda: True, "item gone, frame")
            loader.setProperty("active", True)
            yield Wait(lambda: loader.property("item") is not None, "item back")
            self.view = loader.property("item")
            self.bind(self.view)
            before = len(self.loaded)
            self.view.setOption("render.background.color", list(BACKGROUND))
            self.view.setOption("render.effect.tone_mapping", False)
            self.view.setOption("render.effect.antialiasing.mode", "none")
            self.view.open(str(MODEL))
            yield Wait(
                lambda: len(self.loaded) > before and bool(self.prop("hasGraphics")), "reloaded"
            )
            yield self.framed()
            self.check_frame(f"item_recreated_{round_}")
        counters = self.counters()
        self.report.step(
            "item_recreated.renderers_released",
            self.prop("renderOnGuiThread") is False
            and counters["releasesOnGuiThread"] == 0
            and not self.operation_errors,
            **counters,
        )

    def step_close(self) -> Generator[Wait, None, None]:
        """8. close() from Python: the renderer is deleted with the context current."""
        close_time = self._timed(self.window.close)
        yield Wait(lambda: not self.prop("hasGraphics"), "closed")
        self.final_diagnostics = self.counters()
        self.final_diagnostics["hasGraphics"] = self.prop("hasGraphics")
        self.final_diagnostics["closeSeconds"] = round(close_time, 3)
        self.final_diagnostics["operation_errors"] = list(self.operation_errors)
        yield from self.step_join()
        # The view is gone with the engine: nothing of Qt must be read after this point.

    def step_join(self) -> Generator[Wait, None, None]:
        """Extra. The join of Python reaches the render threads that the plugin started.

        Shown again, the view has a render thread again. After
        ``libsolid.Runtime.join_render_threads()`` it has none, without being closed, and every
        further attach of the plugin is refused. Both only happen if the plugin and the binding
        share one libsolid. Last step: the join is final for the process.
        """
        self.window.show()
        yield Wait(lambda: bool(self.prop("hasGraphics")), "attach before the join")
        yield self.framed()
        libsolid.Runtime.join_render_threads()
        failed: list[str] = []
        self.view.graphicsFailed.connect(failed.append)
        yield Wait(lambda: not self.prop("hasGraphics"), "joined")

        def refused() -> bool:
            self.view.update()  # render() tries to attach again
            return bool(self.prop("graphicsError"))

        yield Wait(refused, "attach refused")
        self.report.step(
            "join_from_python_reaches_the_plugin",
            "shutting down" in self.prop("graphicsError") and not self.operation_errors,
            graphics_error=self.prop("graphicsError"),
            signals=failed,
            operation_errors=self.operation_errors,
        )
        self.window.close()

    # -- driver ------------------------------------------------------------------------------

    def _tick(self) -> None:
        if not self.finished and not self.script_runner.tick():
            self.finish()

    def _on_timeout(self) -> None:
        if not self.finished:
            self.report.step("global_timeout", False, seconds=self.timeout)
            self.finish()

    def finish(self) -> None:
        """Close the window and leave the event loop once the engine is destroyed."""
        if self.finished:
            return
        self.finished = True
        self.timer.stop()
        if not self.final_diagnostics:  # the script failed before its last step
            try:
                self.final_diagnostics = self.counters()
            except RuntimeError:
                self.final_diagnostics = {}
        QTimer.singleShot(300, self._destroy_engine)

    def _destroy_engine(self) -> None:
        self.script_runner.close()
        self.window.close()  # a no-op when the script already closed it
        del self.view, self.loader, self.marker, self.window
        gc.collect()
        self.engine.destroyed.connect(self._on_engine_destroyed)
        self.engine.deleteLater()

    def _on_engine_destroyed(self) -> None:
        self.engine_destroyed = True
        QCoreApplication.quit()

    def run(self, app: QGuiApplication) -> int:
        """Run until the engine and its window are gone and return the process exit status."""
        self.timer.start()
        self.watchdog.start(int(self.timeout * 1000))
        QTimer.singleShot(int(self.timeout * 1000) + 5000, app.quit)  # last resort
        app.exec()
        self.watchdog.stop()
        final = self.final_diagnostics
        self.report.step(
            "8.clean_close",
            self.engine_destroyed
            and bool(final)
            and final.get("hasGraphics", False) is False
            and final.get("releases", -1) == final.get("releasesWithContext", -2)
            and final.get("releases", 0) >= 1
            and final.get("releasesOnGuiThread", -1) == 0
            and final.get("closeSeconds", MAX_CALL_SECONDS) < MAX_CALL_SECONDS
            and not final.get("operation_errors"),
            engine_destroyed=self.engine_destroyed,
            qml_warnings=self.qml_warnings,
            **final,
        )
        return self.report.emit()


def main() -> int:
    """Entry point."""
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0] if __doc__ else None)
    parser.add_argument("--timeout", type=float, default=40.0, help="seconds before giving up")
    arguments = parser.parse_args()

    report = Report("qt")
    # Only the plugin may initialize the runtime: this proves that both share one libsolid.
    report.step("runtime_not_initialized_by_import", libsolid.Runtime.is_initialized() is False)
    app = QGuiApplication(sys.argv[:1])
    # The script decides when to quit: after the engine and the window are gone.
    app.setQuitOnLastWindowClosed(False)
    window_app = App(arguments.timeout, report)
    status = window_app.run(app)
    # Before the QGuiApplication goes (the script has done it already, unless it failed).
    libsolid.Runtime.join_render_threads()
    del window_app
    gc.collect()
    return status


if __name__ == "__main__":
    raise SystemExit(main())
