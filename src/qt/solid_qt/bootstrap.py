"""Process preparation: translations, the Qt Quick Controls style and the ``QApplication``.

A ``QApplication`` (not a ``QGuiApplication``) is used because the KDE desktop style
(``org.kde.desktop``) draws through ``QStyle``.
"""

from __future__ import annotations

import os
from pathlib import Path

from PySide6.QtCore import QLibrary, QLibraryInfo
from PySide6.QtGui import QIcon
from PySide6.QtQuickControls2 import QQuickStyle
from PySide6.QtWidgets import QApplication
from solid_common import i18n

from . import _config

DESKTOP_STYLE = "org.kde.desktop"
"""The Breeze look of KDE applications, provided by the qqc2-desktop-style package."""

FALLBACK_STYLE = "Fusion"
"""Used when the desktop style is not installed: Kirigami works with any style."""


def _import_paths() -> list[Path]:
    """Return the directories where QML modules are looked up, besides the build tree."""
    paths = [Path(QLibraryInfo.path(QLibraryInfo.LibraryPath.QmlImportsPath))]
    for variable in ("QML_IMPORT_PATH", "QML2_IMPORT_PATH"):
        paths.extend(Path(part) for part in os.environ.get(variable, "").split(os.pathsep) if part)
    return paths


def desktop_style_available() -> bool:
    """Return whether the ``org.kde.desktop`` style module is installed."""
    return any((path / "org" / "kde" / "desktop" / "qmldir").is_file() for path in _import_paths())


def select_style() -> str:
    """Choose the Qt Quick Controls style, before the first QML file is loaded.

    The user's choice (``QT_QUICK_CONTROLS_STYLE``) always wins.

    Returns:
        The name of the style in use.
    """
    chosen = os.environ.get("QT_QUICK_CONTROLS_STYLE")
    if chosen:
        return chosen
    style = DESKTOP_STYLE if desktop_style_available() else FALLBACK_STYLE
    QQuickStyle.setStyle(style)
    return style


def load_localization_library() -> bool:
    """Load the KI18n QML library on the calling (GUI) thread.

    ``libKF6I18nQml`` holds a global ``QObject`` (the event filter that follows the language of
    the application), built when the library is loaded. QML loads its plugins on its own thread
    (``QQmlThread``), so the library would be loaded there: the object would belong to that
    thread, and the first ``KI18nContext`` (``Tr.qml``), created on the GUI thread, could not
    install the filter on the application: ``QObject::installEventFilter(): Cannot filter events
    for objects in a different thread.`` on every start. Loaded here first, before any QML file,
    the object belongs to the GUI thread. A library that cannot be loaded is left to QML, which
    reports it.

    Returns:
        Whether the library is loaded.
    """
    return QLibrary("KF6I18nQml", "6").load()


def create_application(argv: list[str]) -> QApplication:
    """Create the application object.

    Args:
        argv: The command line, program name first.

    Returns:
        The ``QApplication``. It does not quit when the last window closes: the application
        decides, once every view has released its graphics.
    """
    i18n.setup(_config.GETTEXT_DOMAIN, _config.LOCALE_DIR)
    select_style()
    app = QApplication(argv[:1])
    load_localization_library()
    # Qt names its per-application directories (QStandardPaths) after the application name: the
    # ID, as everywhere in the project. The name that titles show is the display name. Screen
    # readers get the application name, so they announce the ID: an accepted trade-off.
    app.setApplicationName(_config.APP_ID)
    app.setApplicationDisplayName("Solid")
    app.setApplicationVersion(_config.VERSION)
    app.setDesktopFileName(_config.APP_ID)
    if _config.ICON_FILE and Path(_config.ICON_FILE).is_file():
        app.setWindowIcon(QIcon(_config.ICON_FILE))
    app.setQuitOnLastWindowClosed(False)
    return app
