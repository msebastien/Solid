"""The application: the QML engine, the shared state and the life cycle.

One process serves every window. The windows are made by ``Main.qml``; Python only asks for
them through ``Backend`` signals, and is told when the last one is gone. Closing is not
destroying: a window that was closed is destroyed by ``Main.qml`` once its view released its
graphics, and the application quits only after the last one, then deletes the engine.
"""

from __future__ import annotations

import sys
from collections.abc import Callable
from dataclasses import dataclass
from pathlib import Path

import libsolid
from PySide6.QtCore import QObject, QTimer, QUrl
from PySide6.QtQml import QQmlApplicationEngine
from PySide6.QtWidgets import QApplication
from solid_common import AppState, FileFilter, build_file_filter

from . import _config
from .backend import Backend, register


@dataclass(frozen=True)
class LaunchOptions:
    """What the command line asked for.

    Attributes:
        files: Models to open (the first one is shown).
    """

    files: tuple[Path, ...] = ()


class QtScheduler(QObject):
    """The delayed save of ``AppState`` on the Qt event loop."""

    def schedule(self, delay_ms: int, callback: Callable[[], None]) -> object:
        """Run ``callback`` once after ``delay_ms``."""
        timer = QTimer(self)
        timer.setSingleShot(True)

        def fire() -> None:
            timer.deleteLater()
            callback()

        timer.timeout.connect(fire)
        timer.start(delay_ms)
        return timer

    def cancel(self, handle: object) -> None:
        """Cancel a timer that has not fired."""
        if isinstance(handle, QTimer):
            handle.stop()
            handle.deleteLater()


class SolidApplication(QObject):
    """Owns the engine and the state; runs the event loop."""

    def __init__(self, app: QApplication, options: LaunchOptions) -> None:
        """Create the application. Nothing is loaded before :meth:`run`.

        Args:
            app: The ``QApplication``.
            options: The command line.
        """
        super().__init__(app)
        self._app = app
        self._options = options
        self._scheduler = QtScheduler(self)
        self._state = AppState(self._scheduler, self._report_save_failure)
        self._file_filter = FileFilter((), ())
        self._backend: Backend | None = None
        self._engine: QQmlApplicationEngine | None = None
        self._quitting = False
        self._status = 0

    @property
    def state(self) -> AppState:
        """Preferences and window state."""
        return self._state

    @property
    def file_filter(self) -> FileFilter:
        """The supported model formats."""
        return self._file_filter

    # -- start ------------------------------------------------------------------------------

    def run(self) -> int:
        """Load everything, show the first window and run until the last one is closed.

        Returns:
            The exit status.
        """
        libsolid.Runtime.initialize()
        self._file_filter = build_file_filter(
            libsolid.Runtime.supported_formats(),
            lambda extension: libsolid.Runtime.is_navigable_file_name(f"model.{extension}"),
        )
        self._state.load()
        if not self._start_engine():
            return 1
        status = int(self._app.exec())
        self._state.flush()
        return self._status or status

    def _start_engine(self) -> bool:
        """Create the engine and load ``Main.qml``. The graphics API is chosen first."""
        if _config.QML_DIR is None:
            print(
                "solid: not built: start it with the launcher of the build tree.", file=sys.stderr
            )
            return False
        first = self._options.files[0] if self._options.files else None
        backend = Backend(self._state, self._on_windows_closed, str(first) if first else "")
        register(backend)
        self._backend = backend
        engine = QQmlApplicationEngine()
        self._engine = engine
        engine.warnings.connect(self._on_warnings)
        for path in _config.QML_IMPORT_PATHS:
            engine.addImportPath(path)
        graphics = engine.singletonInstance("Solid.Viewer", "SolidGraphics")
        # Desktop OpenGL must be chosen before any QQuickWindow exists, so before Main.qml.
        if graphics is None or not graphics.configure():
            print("solid: cannot select desktop OpenGL for Qt Quick.", file=sys.stderr)
            return False
        engine.load(QUrl.fromLocalFile(str(Path(_config.QML_DIR) / "Main.qml")))
        if not engine.rootObjects():
            print("solid: cannot load the interface.", file=sys.stderr)
            return False
        return True

    def _on_warnings(self, warnings: list[object]) -> None:
        for warning in warnings:
            print(f"solid: qml: {warning}", file=sys.stderr)

    def _report_save_failure(self, error: OSError) -> None:
        print(f"solid: cannot save preferences: {error}", file=sys.stderr)

    # -- life cycle -------------------------------------------------------------------------

    def _on_windows_closed(self) -> None:
        """The last window is destroyed: delete the engine, then leave the event loop."""
        if self._quitting:
            return
        self._quitting = True
        engine = self._engine
        if engine is None:
            self._app.quit()
            return
        self._engine = None
        engine.destroyed.connect(self._app.quit)
        engine.deleteLater()
