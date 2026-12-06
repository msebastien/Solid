"""The application: the QML engine, the shared state and the life cycle.

One process serves every window. The windows are made by ``Main.qml``; Python only asks for
them through ``Backend`` signals, and is told when the last one is gone. Closing is not
destroying: a window that was closed is destroyed by ``Main.qml`` once its view asked for the
release of its graphics, and the application quits only after the last one, then deletes the
engine. Before the process ends it waits for the render threads of libsolid, hence for the loads
still in progress.
"""

from __future__ import annotations

import signal
import sys
from collections.abc import Callable
from dataclasses import dataclass
from pathlib import Path

import libsolid
from PySide6.QtCore import QObject, QTimer, QUrl
from PySide6.QtQml import QQmlApplicationEngine
from PySide6.QtWidgets import QApplication, QMessageBox
from solid_common import AppState, FileFilter, build_file_filter
from solid_common.i18n import dgettext as _

from . import _config
from . import instance_message
from .backend import Backend, register
from .single_instance import SingleInstance

SIGINT_POLL_MS = 200
"""How often the event loop gives Python the chance to run the SIGINT handler."""


@dataclass(frozen=True)
class LaunchOptions:
    """What the command line asked for.

    Attributes:
        files: Models to open (the first one is shown).
        not_local: The first file given is not on this computer: nothing is opened, the first
            window says so.
        instance: The server that the next launches talk to (``None`` with
            ``--no-single-instance``, or when it could not be started).
    """

    files: tuple[Path, ...] = ()
    not_local: bool = False
    instance: SingleInstance | None = None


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
        # Read now, not at import: the window tests point the module at their own file.
        shipped = _config.DEFAULT_SETTINGS_FILE
        self._state = AppState(
            self._scheduler,
            self._report_save_failure,
            default_settings_path=None if shipped is None else Path(shipped),
        )
        self._file_filter = FileFilter((), ())
        self._backend: Backend | None = None
        self._engine: QQmlApplicationEngine | None = None
        self._quitting = False
        self._quit_requested = False
        self._status = 0
        self._interrupted = False
        self._sigint_timer: QTimer | None = None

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
        try:
            libsolid.Runtime.initialize()
            self._file_filter = build_file_filter(
                libsolid.Runtime.supported_formats(),
                lambda extension: libsolid.Runtime.is_navigable_file_name(f"model.{extension}"),
            )
            self._state.load()
            if not self._start_engine():
                return 1
            status = int(self._app.exec())
            # Written before the wait below, which a load in progress can make long.
            self._state.flush()
        finally:
            # Whatever happened, the socket file must not outlive the process.
            self._close_instance()
            self._stop_sigint_polling()
            self._join_render_threads()
        return self._status or status

    def _join_render_threads(self) -> None:
        """End the render threads of libsolid, which must happen while the application exists.

        This waits for the loads in progress, so the display is synchronized first: the closed
        windows disappear at once.
        """
        self._app.sync()
        libsolid.Runtime.join_render_threads()

    def _close_instance(self) -> None:
        """Stop serving the next launches and remove the socket file (any number of times).

        Done as soon as the application starts to quit: a launch after that finds nobody and
        becomes the running instance, instead of handing its files to a process that is going
        away and would drop them.
        """
        if self._options.instance is not None:
            self._options.instance.close()

    def _start_engine(self) -> bool:
        """Create the engine and load ``Main.qml``. The graphics API is chosen first."""
        if _config.QML_DIR is None:
            print(
                "solid: not built: start it with the launcher of the build tree.", file=sys.stderr
            )
            return False
        first = self._options.files[0] if self._options.files else None
        backend = Backend(
            self._state,
            self._file_filter,
            self._on_windows_closed,
            self._on_fatal,
            str(first) if first else "",
            self._options.not_local,
        )
        register(backend)
        backend.quitRequested.connect(self._close_instance)  # Ctrl+Q, Ctrl+C, a fatal error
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
        self._install_sigint_handler()
        if self._options.instance is not None:
            # Requests wait in the socket until the event loop runs, that is, until now.
            self._options.instance.requested.connect(self._on_remote_request)
        return True

    def _on_remote_request(self, request: instance_message.Request) -> None:
        """A second launch handed its files over: show them in the active window."""
        if self._backend is not None and not self._quitting:
            self._backend.handle_remote(request)

    def _on_warnings(self, warnings: list[object]) -> None:
        for warning in warnings:
            print(f"solid: qml: {warning}", file=sys.stderr)

    def _report_save_failure(self, error: OSError) -> None:
        """Show the failure in the active window, or on the standard error if there is none."""
        if self._backend is not None:
            self._backend.report_save_failure(error)
        else:
            print(f"solid: cannot save preferences: {error}", file=sys.stderr)

    # -- fatal errors and signals -----------------------------------------------------------

    def _on_fatal(self, message: str) -> None:
        """Qt Quick cannot start its scene graph (no OpenGL 3.2): tell the user and leave.

        No QML page can be drawn in this case, so the message is a dialog of the widgets
        module. The first error counts; the exit status is 1.
        """
        if self._status:
            return
        self._status = 1
        self._close_instance()  # the dialog below runs its own event loop
        text = f"{_('OpenGL 3.2 Is Required')}\n\n{message}"
        print(f"solid: {text}", file=sys.stderr)
        QMessageBox.critical(None, "Solid", text)
        self.request_quit()

    def request_quit(self) -> None:
        """Close every window and quit, as the Quit action does."""
        if self._backend is not None and not self._quitting and not self._quit_requested:
            self._quit_requested = True
            self._backend.requestQuit()

    def _install_sigint_handler(self) -> None:
        """Make Ctrl+C in the terminal quit like Ctrl+Q.

        Python runs a signal handler only when the interpreter executes bytecode, which does not
        happen while the Qt event loop sits in C++: a timer gives it the chance.
        """
        signal.signal(signal.SIGINT, self._on_sigint)
        timer = QTimer(self)
        timer.setInterval(SIGINT_POLL_MS)
        timer.timeout.connect(self._poll_sigint)
        timer.start()
        self._sigint_timer = timer

    def _on_sigint(self, signum: int, frame: object) -> None:
        # Only a flag: a handler that raised (``KeyboardInterrupt`` of a second Ctrl+C) would do it
        # inside whatever slot runs, and could leave the application alive without a window. The
        # quit that the first one started is not started again.
        self._interrupted = True

    def _poll_sigint(self) -> None:
        if self._interrupted:
            self._interrupted = False
            self.request_quit()

    def _stop_sigint_polling(self) -> None:
        """Stop looking at the flag. The handler stays: the process ends within moments, and a
        Ctrl+C then (the state is written, Qt is torn down) must not raise ``KeyboardInterrupt``
        in the middle of it."""
        if self._sigint_timer is not None:
            self._sigint_timer.stop()
            self._sigint_timer = None

    # -- life cycle -------------------------------------------------------------------------

    def _on_windows_closed(self) -> None:
        """The last window is destroyed: delete the engine, then leave the event loop."""
        if self._quitting:
            return
        self._quitting = True
        self._close_instance()
        engine = self._engine
        if engine is None:
            self._app.quit()
            return
        self._engine = None
        engine.destroyed.connect(self._app.quit)
        engine.deleteLater()
