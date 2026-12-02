"""``Backend``: the object that the QML files talk to (QML module ``Solid.Backend``).

QML keeps the layout and the view state; everything else (preferences, persistence, messages,
the application life cycle) is behind this object, which has one instance per process. It is
registered with ``qmlRegisterSingletonInstance`` and so is built by the application, with its
dependencies, before the engine loads the first QML file.
"""

from __future__ import annotations

from collections.abc import Callable

from PySide6.QtCore import Property, QObject, Signal, Slot
from PySide6.QtQml import qmlRegisterSingletonInstance
from solid_common import AppState

QML_MODULE = "Solid.Backend"
"""The QML import name."""


class Backend(QObject):
    """State and operations shared by every window."""

    openRequested = Signal(str)
    """Open a model in the window that was active last (a path)."""

    quitRequested = Signal()
    """Close every window, then quit."""

    toast = Signal(str)
    """Show a short message in the active window (plain text)."""

    def __init__(
        self,
        state: AppState,
        on_windows_closed: Callable[[], None],
        initial_file: str = "",
    ) -> None:
        """Create the backend.

        Args:
            state: Preferences and window state, shared with the application.
            on_windows_closed: Called once the last window is gone and its graphics released.
            initial_file: The model given on the command line, or an empty string.
        """
        super().__init__()
        self._state = state
        self._on_windows_closed = on_windows_closed
        self._initial_file = initial_file

    @Property(str, constant=True)  # type: ignore[misc]
    def initialFile(self) -> str:
        """The model given on the command line, or an empty string."""
        return self._initial_file

    @Slot(result=str)  # type: ignore[misc]
    def takeStartupError(self) -> str:
        """Return why the preferences could not be read, once (the first window shows it)."""
        return self._state.take_startup_error() or ""

    # -- window state -----------------------------------------------------------------------

    @Property(int, constant=True)  # type: ignore[misc]
    def windowWidth(self) -> int:
        """Width of a new window, in logical pixels."""
        return self._state.ui_state.width

    @Property(int, constant=True)  # type: ignore[misc]
    def windowHeight(self) -> int:
        """Height of a new window, in logical pixels."""
        return self._state.ui_state.height

    @Property(bool, constant=True)  # type: ignore[misc]
    def windowMaximized(self) -> bool:
        """Whether a new window starts maximized."""
        return self._state.ui_state.maximized

    @Slot(int, int, bool, bool)  # type: ignore[misc]
    def rememberWindow(self, width: int, height: int, maximized: bool, fullscreen: bool) -> None:
        """Keep the geometry of a window that is closing."""
        self._state.remember_window(width, height, maximized, fullscreen)

    @Slot(QObject)  # type: ignore[misc]
    def configureWindow(self, window: QObject) -> None:
        """Make a window release its graphics when it is hidden.

        Qt keeps the scene graph of a hidden window by default. The renderer, and with it the
        engine, would then live until the window is destroyed, and the application could not
        tell when the graphics are released. Call before the window is first shown.
        """
        window.setPersistentGraphics(False)
        window.setPersistentSceneGraph(False)

    # -- life cycle -------------------------------------------------------------------------

    @Slot()  # type: ignore[misc]
    def windowsClosed(self) -> None:
        """Every window is destroyed and every view released its graphics."""
        self._on_windows_closed()


def register(backend: Backend) -> None:
    """Make ``backend`` the ``Backend`` singleton of the ``Solid.Backend`` QML module.

    Must run before the engine loads a QML file that imports the module.
    """
    qmlRegisterSingletonInstance(Backend, QML_MODULE, 1, 0, "Backend", backend)
