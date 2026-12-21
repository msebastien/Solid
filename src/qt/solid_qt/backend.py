"""``Backend``: the object that the QML files talk to (QML module ``Solid.Backend``).

QML keeps the layout and the view state; everything else (preferences, persistence, messages,
key sequences, the application life cycle) is behind this object, which has one instance per
process. It is registered with ``qmlRegisterSingletonInstance`` and so is built by the
application, with its dependencies, before the engine loads the first QML file.

Every view of every window is registered here (:meth:`Backend.registerView`): the render
preferences are shared, so they are sent to a new view at once and the changed ones to every view
when a preference changes. Python sends them (``SolidView.setOption``) and not JavaScript, whose
single number type would turn ``1.0`` into an integer.
"""

from __future__ import annotations

import html
import locale
import os
import sys
from collections.abc import Callable
from pathlib import Path
from typing import Any

import libsolid
import shiboken6
from libsolid import ViewerSettings
from PySide6.QtCore import Property, QObject, Qt, QUrl, Signal, Slot
from PySide6.QtGui import QColor
from PySide6.QtGui import Qt as GuiQt
from PySide6.QtQml import qmlRegisterSingletonInstance
from solid_common import AppState, FileFilter, describe_kind, host_path, kind_from_int
from solid_common.i18n import dgettext as _

from . import _config, about, files, input as pointer, options, preferences, shortcut_labels
from . import instance_message, shortcuts

QML_MODULE = "Solid.Backend"
"""The QML import name."""

LOCAL_HOSTS = files.LOCAL_HOSTS
"""Hosts of a ``file:`` URL that name this computer."""


def _number(value: object) -> str:
    """Format a count with the digit grouping of the locale (anything else gives ``0``)."""
    count = int(value) if isinstance(value, (int, float)) else 0
    return locale.format_string("%d", count, grouping=True)


class Backend(QObject):
    """State and operations shared by every window."""

    openRequested = Signal(str)
    """Open a model in the window that was active last (a path)."""

    notLocalRequested = Signal()
    """Tell the user, in the window that was active last, that the file asked for (a second
    launch with a URI of another computer) cannot be opened."""

    activateRequested = Signal()
    """Bring the window that was active last to the front (a second launch without a file)."""

    newWindowRequested = Signal()
    """Open a new, empty window."""

    quitRequested = Signal()
    """Close every window, then quit."""

    toast = Signal(str)
    """Show a short message in the active window (plain text)."""

    settingsChanged = Signal()
    """The shared render preferences changed (any of them: the pages reload their controls)."""

    def __init__(
        self,
        state: AppState,
        file_filter: FileFilter,
        on_windows_closed: Callable[[], None],
        on_fatal: Callable[[str], None],
        initial_file: str = "",
        initial_not_local: bool = False,
    ) -> None:
        """Create the backend.

        Args:
            state: Preferences and window state, shared with the application.
            file_filter: The supported model formats, for the open dialog.
            on_windows_closed: Called once the last window is gone and its graphics released.
            on_fatal: Called with a message when Qt Quick cannot start its scene graph.
            initial_file: The model given on the command line, or an empty string.
            initial_not_local: The command line gave a URI of another computer: the first
                window says that it cannot be opened.
        """
        super().__init__()
        self._state = state
        self._file_filter = file_filter
        self._on_windows_closed = on_windows_closed
        self._on_fatal = on_fatal
        self._initial_file = initial_file
        self._initial_not_local = initial_not_local
        self._views: list[QObject] = []
        self._toast_available = False

    # -- constants --------------------------------------------------------------------------

    @Property(str, constant=True)  # type: ignore[misc]
    def initialFile(self) -> str:
        """The model given on the command line, or an empty string."""
        return self._initial_file

    @Property(bool, constant=True)  # type: ignore[misc]
    def initialNotLocal(self) -> bool:
        """Whether the command line asked for a file that is not on this computer."""
        return self._initial_not_local

    @Property("QStringList", constant=True)  # type: ignore[misc]
    def fileNameFilters(self) -> list[str]:
        """The ``FileDialog.nameFilters`` (fallback dialog): the models, then every file."""
        return files.name_filters(self._file_filter.extensions, _)

    @Property("QStringList", constant=True)  # type: ignore[misc]
    def hdriNameFilters(self) -> list[str]:
        """The ``FileDialog.nameFilters`` of the HDRI image dialog (fallback dialog)."""
        return files.hdri_name_filters(preferences.HDRI_SUFFIXES, _)

    @Property("QVariantList", constant=True)  # type: ignore[misc]
    def filePortalFilters(self) -> list[dict[str, object]]:
        """The ``FileChooserPortal.filters`` of the open dialog: the models, then every file."""
        return files.portal_filters(self._file_filter.extensions, _)

    @Property("QVariantList", constant=True)  # type: ignore[misc]
    def hdriPortalFilters(self) -> list[dict[str, object]]:
        """The ``FileChooserPortal.filters`` of the HDRI image dialog."""
        return files.hdri_portal_filters(preferences.HDRI_SUFFIXES, _)

    @Slot(str, result="QStringList")  # type: ignore[misc]
    def sequences(self, entry_id: str) -> list[str]:
        """Return the key sequences of a shortcut (primary first).

        Args:
            entry_id: The ``id`` of an entry of ``shortcuts.ENTRIES``.

        Raises:
            KeyError: If there is no such entry (a typo in a QML file must be loud).
        """
        return list(shortcuts.sequences(entry_id))

    @Slot(result="QVariantList")  # type: ignore[misc]
    def shortcutGroups(self) -> list[dict[str, Any]]:
        """Return the sections of the keyboard shortcuts page, from the same table as the keys.

        Returns:
            One map per section: ``title`` and ``rows``; a row has ``title``, ``keys`` (the text
            of each sequence, as the platform writes it) and ``description`` (a mouse gesture, or
            an empty string).
        """
        groups = shortcuts.grouped(_, shortcut_labels.sequence_text)
        return [
            {
                "title": group.title,
                "rows": [
                    {"title": row.title, "keys": list(row.keys), "description": row.description}
                    for row in group.rows
                ],
            }
            for group in groups
        ]

    @Slot(int, int, result=int)  # type: ignore[misc]
    def dragKind(self, buttons: int, modifiers: int) -> int:
        """Return the ``SolidView.GestureKind`` of a drag (see ``input.drag_kind``)."""
        return pointer.drag_kind(buttons, modifiers)

    @Slot(float, float, result=float)  # type: ignore[misc]
    def wheelSteps(self, angle_delta_y: float, pixel_delta_y: float) -> float:
        """Return the wheel steps of a scroll (see ``input.wheel_steps``)."""
        return pointer.wheel_steps(angle_delta_y, pixel_delta_y)

    # -- files ------------------------------------------------------------------------------

    @Slot(QUrl, result=str)  # type: ignore[misc]
    def localPath(self, url: QUrl) -> str:
        """Return the local path of a ``file:`` URL, or an empty string if it is not local.

        Args:
            url: A URL given by a file dialog or a drop. A file of the document portal (a
                sandboxed Solid) is replaced by its real path, whose folder holds the
                neighbouring models.
        """
        if not url.isLocalFile() or url.host() not in LOCAL_HOSTS:
            return ""
        local = QUrl(url)
        local.setHost("")  # file://localhost/tmp/x is /tmp/x, not a network path
        path = local.toLocalFile()
        if not path:
            return ""
        given = Path(path)
        real = host_path(given)
        return path if real is given else str(real)  # an ordinary path comes back as it came

    @Slot(result=QUrl)  # type: ignore[misc]
    def startFolder(self) -> QUrl:
        """Return the folder where the open dialog starts: the last one, if it still exists."""
        folder = self._state.last_folder
        if folder is not None and folder.is_dir():
            return QUrl.fromLocalFile(str(folder))
        return QUrl()

    @Slot(str)  # type: ignore[misc]
    def rememberOpen(self, path: str) -> None:
        """Record the folder of a model whose request was accepted."""
        self._state.remember_open(Path(path))

    @Slot(str, int, result=str)  # type: ignore[misc]
    def describeLoadFailure(self, path: str, kind: int) -> str:
        """Return the sentence shown when a model cannot be loaded.

        Args:
            path: The file that was requested.
            kind: A ``SolidView.LoadErrorKind`` enumerator.
        """
        return describe_kind(Path(path).name, kind_from_int(kind), _)

    @Slot("QVariantMap", result="QVariantMap")  # type: ignore[misc]
    def modelInfo(self, info: dict[str, Any]) -> dict[str, str]:
        """Return the texts of the model information dialog.

        Args:
            info: The map of ``SolidView.modelLoaded`` (``path`` and the four counts).

        Returns:
            ``name``, ``folder``, ``points``, ``cells``, ``objects`` and ``files``; the counts
            have the digit grouping of the locale.
        """
        path = Path(str(info.get("path", "")))
        return {
            "name": path.name,
            "folder": str(path.parent),
            "points": _number(info.get("numberOfPoints")),
            "cells": _number(info.get("numberOfCells")),
            "objects": _number(info.get("numberOfActors")),
            "files": _number(info.get("numberOfFiles")),
        }

    # -- messages ---------------------------------------------------------------------------

    @Slot(result=str)  # type: ignore[misc]
    def takeStartupError(self) -> str:
        """Return why the preferences could not be read, once (the first window shows it)."""
        return self._state.take_startup_error() or ""

    @Slot(str, result=str)  # type: ignore[misc]
    def toastText(self, text: str) -> str:
        """Return ``text`` such that the label of a toast shows it literally.

        The label of ``showPassiveNotification`` detects rich text by itself (``AutoText``): a
        file name such as ``<b>x</b>.obj`` would be drawn in bold. Text that Qt takes for rich
        text is escaped; plain text is left alone, because escaping it would show ``&amp;``.
        """
        if not GuiQt.mightBeRichText(text):
            return text
        escaped = html.escape(text, quote=False)
        return escaped if GuiQt.mightBeRichText(escaped) else "<b></b>" + escaped

    @Slot(bool)  # type: ignore[misc]
    def setToastAvailable(self, available: bool) -> None:
        """Tell whether a window can show a toast (Main.qml: there is an active window)."""
        self._toast_available = available

    def show_toast(self, message: str) -> None:
        """Show ``message`` in the active window, or on the standard error if there is none."""
        if self._toast_available:
            self.toast.emit(message)
        else:
            print(f"solid: {message}", file=sys.stderr)

    def report_save_failure(self, error: OSError) -> None:
        """Tell the user that the preferences could not be written."""
        self.show_toast(_("Preferences could not be saved: {error}").format(error=error))

    # -- about ------------------------------------------------------------------------------

    @Slot(result="QVariantMap")  # type: ignore[misc]
    def aboutInfo(self) -> dict[str, str]:
        """Return the texts of the About page.

        Returns:
            ``version``, ``desktopFileName``, ``description`` (translated), ``developer``,
            ``copyright``, ``website``, ``issues``, ``licenseName``, ``licenseSpdx``,
            ``licenseText`` and ``debugInfo`` (libsolid, f3d and VTK versions, plugins: the
            same text as the About dialog of the GTK frontend).
        """
        return {
            "version": _config.VERSION,
            "desktopFileName": _config.APP_ID,
            "description": _("A native 3D model viewer"),
            "developer": about.DEVELOPER,
            "copyright": about.COPYRIGHT,
            "website": about.WEBSITE,
            "issues": about.ISSUES,
            "licenseName": about.LICENSE_NAME,
            "licenseSpdx": about.LICENSE_SPDX,
            "licenseText": about.LICENSE_TEXT,
            "debugInfo": about.debug_info(
                libsolid.Runtime.library_info(), libsolid.Runtime.failed_plugins()
            ),
        }

    # -- second launches --------------------------------------------------------------------

    def handle_remote(self, request: instance_message.Request) -> None:
        """Serve a second launch: show its first file in the active window, or just raise it.

        Args:
            request: A validated request of ``SingleInstance``.

        The activation token is put in ``XDG_ACTIVATION_TOKEN`` while the windows react: Qt
        Wayland hands that variable to the compositor when it shows a window. Qt has no other
        public way to pass a token to a window that is already shown.
        """
        token = request.activation_token
        if token:
            os.environ["XDG_ACTIVATION_TOKEN"] = token
        try:
            if request.not_local:
                self.notLocalRequested.emit()
            elif request.files:
                self.openRequested.emit(str(request.files[0]))
            else:
                self.activateRequested.emit()
        finally:
            if token:
                os.environ.pop("XDG_ACTIVATION_TOKEN", None)

    # -- render preferences -----------------------------------------------------------------

    @Property(bool, notify=settingsChanged)  # type: ignore[misc]
    def gridEnabled(self) -> bool:
        """Whether the grid is shown."""
        return self._state.settings.grid

    @Property(bool, notify=settingsChanged)  # type: ignore[misc]
    def edgesEnabled(self) -> bool:
        """Whether the edges are forced on (off lets the model decide)."""
        return bool(self._state.settings.edges)

    @Slot(bool)  # type: ignore[misc]
    def setGrid(self, shown: bool) -> None:
        """Show or hide the grid in every window."""
        self.update_settings(preferences.with_flag(self._state.settings, "grid", shown))

    @Slot(bool)  # type: ignore[misc]
    def setEdges(self, shown: bool) -> None:
        """Show the edges in every window, or let the models decide."""
        self.update_settings(preferences.with_edges(self._state.settings, shown))

    @Slot(result="QVariantMap")  # type: ignore[misc]
    def preferencesState(self) -> dict[str, Any]:
        """Return what the controls of the preferences page show for the current preferences.

        Returns:
            ``background`` (a ``QColor``), ``skybox``, ``antialiasing`` and ``upAxis`` (rows of
            the combo boxes, -1 for none), ``hdriAmbient``, ``toneMapping``,
            ``ambientOcclusion``, ``lightIntensity`` (as stored, possibly above the slider),
            ``hdriName`` and ``hdriPath`` (empty without an HDRI image).
        """
        controls = preferences.controls_for(self._state.settings)
        return {
            "background": QColor.fromRgbF(*controls.background),
            "skybox": controls.skybox,
            "antialiasing": controls.antialiasing,
            "upAxis": controls.up_axis,
            "hdriAmbient": controls.hdri_ambient,
            "toneMapping": controls.tone_mapping,
            "ambientOcclusion": controls.ambient_occlusion,
            "lightIntensity": controls.light_intensity,
            "hdriName": controls.hdri_name,
            "hdriPath": controls.hdri_path,
        }

    @Slot(QColor)  # type: ignore[misc]
    def setBackgroundColor(self, color: QColor) -> None:
        """Set the background color (the stored one is kept if ``color`` is only its rounding)."""
        rgb = (color.redF(), color.greenF(), color.blueF())
        self._apply(preferences.with_background(self._state.settings, rgb))

    @Slot(int)  # type: ignore[misc]
    def setSkybox(self, index: int) -> None:
        """Choose how the HDRI image is drawn (a row of the combo box)."""
        self._apply(preferences.with_skybox(self._state.settings, index))

    @Slot(int)  # type: ignore[misc]
    def setAntialiasing(self, index: int) -> None:
        """Choose the anti-aliasing technique (a row of the combo box)."""
        self._apply(preferences.with_antialiasing(self._state.settings, index))

    @Slot(int)  # type: ignore[misc]
    def setUpAxis(self, index: int) -> None:
        """Choose the up direction (a row of the combo box)."""
        self._apply(preferences.with_up_axis(self._state.settings, index))

    @Slot(float)  # type: ignore[misc]
    def setLightIntensity(self, value: float) -> None:
        """Set the light intensity (what the slider reports, rounded to its step)."""
        self._apply(preferences.with_light_intensity(self._state.settings, value))

    @Slot(str, bool)  # type: ignore[misc]
    def setFlag(self, name: str, enabled: bool) -> None:
        """Set an on/off preference: ``hdri_ambient``, ``tone_mapping`` or ``ambient_occlusion``.

        Raises:
            KeyError: For another name (a typo in a QML file must be loud).
        """
        if name not in ("hdri_ambient", "tone_mapping", "ambient_occlusion"):
            raise KeyError(name)
        self._apply(preferences.with_flag(self._state.settings, name, enabled))

    @Slot(QUrl)  # type: ignore[misc]
    def setHdri(self, url: QUrl) -> None:
        """Use the image of a ``file:`` URL as HDRI (a URL that is not a local file is ignored)."""
        path = self.localPath(url)
        if path:
            self._apply(preferences.with_hdri(self._state.settings, Path(path)))

    @Slot()  # type: ignore[misc]
    def clearHdri(self) -> None:
        """Remove the HDRI image."""
        self._apply(preferences.with_hdri(self._state.settings, None))

    @Slot()  # type: ignore[misc]
    def restoreDefaults(self) -> None:
        """Go back to the default preferences, keeping the grid and the edges of the View menu."""
        self._apply(
            preferences.defaults_keeping_view(self._state.settings, self._state.default_settings)
        )

    def _apply(self, settings: ViewerSettings) -> None:
        """Adopt ``settings`` unless they are the current ones (nothing to send or save)."""
        if settings != self._state.settings:
            self.update_settings(settings)

    def update_settings(self, settings: ViewerSettings) -> None:
        """Adopt new preferences: keep them, send the changed ones to every view.

        Args:
            settings: The new preferences.
        """
        changed = self._state.update_settings(settings)
        for view in self._live_views():
            self._send(view, settings, changed)
        self.settingsChanged.emit()

    def _live_views(self) -> list[QObject]:
        self._views = [view for view in self._views if shiboken6.isValid(view)]
        return list(self._views)

    @staticmethod
    def _send(view: QObject, settings: ViewerSettings, changed: set[str] | None) -> None:
        for name, value in options.options_to_send(settings, changed):
            if not view.setOption(name, value):
                print(f"solid: the view refused the option {name}", file=sys.stderr)

    @Slot(QObject)  # type: ignore[misc]
    def registerView(self, view: QObject) -> None:
        """Send every option to a new view and keep it up to date.

        Args:
            view: A ``SolidView``. It is forgotten when it is destroyed.
        """
        self._views.append(view)
        view.destroyed.connect(lambda: self._forget(view))
        self._send(view, self._state.settings, None)

    def _forget(self, view: QObject) -> None:
        self._views = [other for other in self._views if other is not view]

    # -- windows and life cycle -------------------------------------------------------------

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
        """Prepare a window for graphics that come and go. Call before it is first shown.

        Qt keeps the scene graph of a hidden window by default. The renderer, and with it the
        engine, would then live until the window is destroyed, and the application could not
        tell when the graphics are released. Also takes the scene graph errors (no OpenGL 3.2)
        out of Qt's hands: without a receiver Qt prints a message and aborts.
        """
        window.setPersistentGraphics(False)
        window.setPersistentSceneGraph(False)
        # The signal comes from the render thread: queued, the handler runs on the GUI thread.
        window.sceneGraphError.connect(
            self._on_scene_graph_error, Qt.ConnectionType.QueuedConnection
        )

    def _on_scene_graph_error(self, error: object, message: str) -> None:
        self._on_fatal(message)

    @Slot()  # type: ignore[misc]
    def requestQuit(self) -> None:
        """Close every window, then quit (the same path for Ctrl+Q and SIGINT)."""
        self.quitRequested.emit()

    @Slot()  # type: ignore[misc]
    def requestNewWindow(self) -> None:
        """Open a new, empty window."""
        self.newWindowRequested.emit()

    @Slot()  # type: ignore[misc]
    def windowsClosed(self) -> None:
        """Every window is destroyed and every view released its graphics."""
        self._on_windows_closed()


def register(backend: Backend) -> None:
    """Make ``backend`` the ``Backend`` singleton of the ``Solid.Backend`` QML module.

    Must run before the engine loads a QML file that imports the module.
    """
    qmlRegisterSingletonInstance(Backend, QML_MODULE, 1, 0, "Backend", backend)
