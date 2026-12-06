# Qt6 + Kirigami frontend of Solid (SOLID_FRONTEND=qt).
#
# Two parts. The C++ QML plugin (plugin/, module Solid.Viewer) is always built. The application
# is Python (PySide6) and QML on top of it and of the libsolid binding, so nothing else is
# compiled here: this file stages the Python package and the QML files, generates the launcher
# and the desktop file in the build tree, and checks that the toolchain is present. It never
# looks for GTK.

add_subdirectory(plugin)

if(NOT SOLID_BUILD_PYTHON)
    message(STATUS
        "Qt frontend: only the QML plugin is built. The application needs the Python binding: "
        "configure with -DSOLID_BUILD_PYTHON=ON -DPython_EXECUTABLE=<project>/.venv/bin/python")
    return()
endif()

include(SolidTranslations)

# -- Toolchain -----------------------------------------------------------------------------
# The interpreter that runs the application must provide PySide6, numpy and pydantic, and the
# QML modules of Kirigami must be installed. The project .venv has no PySide6 (a system
# package), so the first of these that does is used: the cache variable, the interpreter of the
# binding, then the system one. libsolid's extension is a stable-ABI module and loads in any
# Python >= 3.12.
set(SOLID_QT_PYTHON "" CACHE FILEPATH
    "Python interpreter with PySide6 (Qt Quick, Widgets, Network), numpy and pydantic")
set(_qt_qml_modules
    org/kde/kirigami
    org/kde/kirigamiaddons/formcard
    org/kde/kirigamiaddons/components
    org/kde/coreaddons
    org/kde/ki18n)
set(_qt_probe [=[
import os, sys
from pathlib import Path
import numpy, pydantic
from PySide6 import QtCore, QtGui, QtNetwork, QtOpenGL, QtQml, QtQuick, QtQuickControls2, QtWidgets
from PySide6.QtCore import QLibraryInfo
bases = [Path(QLibraryInfo.path(QLibraryInfo.LibraryPath.QmlImportsPath))]
bases += [Path(p) for p in os.environ.get("QML_IMPORT_PATH", "").split(os.pathsep) if p]
missing = [m for m in sys.argv[1:] if not any((b / m / "qmldir").is_file() for b in bases)]
if missing:
    print(" ".join(missing))
    sys.exit(2)
]=])
set(_qt_python "")
set(_qt_problems "")
foreach(_candidate IN ITEMS "${SOLID_QT_PYTHON}" "${Python_EXECUTABLE}" "/usr/bin/python3")
    if(_candidate AND EXISTS "${_candidate}")
        execute_process(
            COMMAND "${_candidate}" -c "${_qt_probe}" ${_qt_qml_modules}
            RESULT_VARIABLE _probe_result
            OUTPUT_VARIABLE _probe_output ERROR_VARIABLE _probe_error
            OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_STRIP_TRAILING_WHITESPACE)
        if(_probe_result EQUAL 0)
            set(_qt_python "${_candidate}")
            break()
        elseif(_probe_result EQUAL 2)
            list(APPEND _qt_problems "${_candidate}: missing QML modules: ${_probe_output}")
        else()
            string(REGEX REPLACE ".*\n" "" _last_line "${_probe_error}")
            list(APPEND _qt_problems "${_candidate}: ${_last_line}")
        endif()
    endif()
endforeach()
if(NOT _qt_python)
    string(REPLACE ";" "\n  " _qt_problems_text "${_qt_problems}")
    message(FATAL_ERROR
        "No Python interpreter provides what the Qt frontend needs: PySide6 (Core, Gui, Network, "
        "Qml, Quick, QuickControls2, Widgets, OpenGL), numpy, pydantic, and the QML modules "
        "${_qt_qml_modules} (Kirigami, Kirigami Addons, KI18n, KCoreAddons).\n"
        "Tried:\n  ${_qt_problems_text}\n"
        "Install the missing packages or pass -DSOLID_QT_PYTHON=<interpreter>.")
endif()
set(SOLID_QT_PYTHON "${_qt_python}" CACHE FILEPATH "Python interpreter of the Qt frontend" FORCE)
message(STATUS "Qt frontend interpreter: ${SOLID_QT_PYTHON}")

# -- Python package and QML files ------------------------------------------------------------
# solid_qt is staged with a generated _config.py replacing the source-tree defaults.
# solid_common (shared with the GTK frontend) is staged by src/common.
set(SOLID_QT_STAGING "${CMAKE_BINARY_DIR}/qt-python" CACHE INTERNAL "Importable Qt frontend package")
set(SOLID_QT_QML_STAGING "${CMAKE_BINARY_DIR}/qt-qml" CACHE INTERNAL "QML files of the Qt frontend")
set(SOLID_QT_ICON_FILE
    "${CMAKE_BINARY_DIR}/share/icons/hicolor/scalable/apps/${SOLID_APP_ID}.svg")
set(SOLID_DEFAULT_SETTINGS_FILE "${CMAKE_BINARY_DIR}/share/${SOLID_APP_ID}/default-settings.json"
    CACHE INTERNAL "Generated default settings (application data)")

file(GLOB _qt_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/solid_qt/*.py")
list(FILTER _qt_sources EXCLUDE REGEX "/_config\\.py$")
file(GLOB _qml_files CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/qml/*.qml")
list(APPEND _qml_files "${CMAKE_CURRENT_SOURCE_DIR}/qml/qmldir")

configure_file(solid_qt/_config.py.in "${SOLID_QT_STAGING}/solid_qt/_config.py" @ONLY)
configure_file("${PROJECT_SOURCE_DIR}/src/common/data/icons/solid.svg" "${SOLID_QT_ICON_FILE}" COPYONLY)
add_custom_target(solid_qt_package ALL
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "${SOLID_QT_STAGING}/solid_qt" "${SOLID_QT_QML_STAGING}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_qt_sources} "${SOLID_QT_STAGING}/solid_qt"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_qml_files} "${SOLID_QT_QML_STAGING}"
    DEPENDS ${_qt_sources} ${_qml_files}
    COMMENT "Staging the Qt frontend in ${SOLID_QT_STAGING} and ${SOLID_QT_QML_STAGING}"
    VERBATIM)

# -- Default settings ----------------------------------------------------------------------
# Application data: the ViewerSettings() of the code, dumped as JSON. The tool imports the
# *staged* libsolid, so the command waits for solid_python_package (which copies settings.py)
# and reruns when settings.py, the tool or the extension (the enums) change: target-level
# dependencies alone would leave a stale file after a field default changes.
add_custom_command(
    OUTPUT "${SOLID_DEFAULT_SETTINGS_FILE}"
    COMMAND ${CMAKE_COMMAND} -E env ${SOLID_PYTHON_ENVIRONMENT}
        "${SOLID_QT_PYTHON}" "${PROJECT_SOURCE_DIR}/src/common/tools/make_default_settings.py"
        "${SOLID_DEFAULT_SETTINGS_FILE}"
    DEPENDS "${PROJECT_SOURCE_DIR}/libsolid/python/libsolid/settings.py"
        "${PROJECT_SOURCE_DIR}/src/common/tools/make_default_settings.py"
        $<TARGET_FILE:solid_core>
        solid_python_package
    COMMENT "Generating default-settings.json"
    VERBATIM)

# -- Launcher and desktop integration (build tree only, no install rules yet) ------------------
set(SOLID_LAUNCHER "${CMAKE_BINARY_DIR}/bin/solid")
configure_file(data/solid-launcher.in "${SOLID_LAUNCHER}" @ONLY
    FILE_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE
        WORLD_READ WORLD_EXECUTE)

# The MIME types are only known once libsolid runs, so the placeholder survives configure_file
# and src/common/tools/make_desktop.py fills it at build time.
set(SOLID_MIME_TYPES "@SOLID_MIME_TYPES@")
configure_file(data/app.desktop.in "${CMAKE_CURRENT_BINARY_DIR}/app.desktop.in" @ONLY)
set(SOLID_DESKTOP_FILE "${CMAKE_BINARY_DIR}/share/applications/${SOLID_APP_ID}.desktop"
    CACHE INTERNAL "Generated desktop file")
add_custom_command(
    OUTPUT "${SOLID_DESKTOP_FILE}"
    COMMAND ${CMAKE_COMMAND} -E env ${SOLID_PYTHON_ENVIRONMENT}
        "PYTHONPATH=${SOLID_PYTHON_STAGING}:${SOLID_COMMON_STAGING}:${SOLID_QT_STAGING}"
        "${SOLID_QT_PYTHON}" "${PROJECT_SOURCE_DIR}/src/common/tools/make_desktop.py"
        "${CMAKE_CURRENT_BINARY_DIR}/app.desktop.in" "${SOLID_DESKTOP_FILE}"
    DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/app.desktop.in"
        "${PROJECT_SOURCE_DIR}/src/common/tools/make_desktop.py"
        solid_python_package solid_common_package solid_qt_package
    COMMENT "Generating ${SOLID_APP_ID}.desktop"
    VERBATIM)

set(SOLID_METAINFO_FILE "${CMAKE_BINARY_DIR}/share/metainfo/${SOLID_APP_ID}.metainfo.xml"
    CACHE INTERNAL "Generated AppStream metainfo")
configure_file("${PROJECT_SOURCE_DIR}/src/common/data/app.metainfo.xml.in"
    "${SOLID_METAINFO_FILE}" @ONLY)

# -- Translations --------------------------------------------------------------------------
# Shared with the GTK frontend: cmake/SolidTranslations.cmake. KI18n finds the catalogs under
# XDG_DATA_DIRS, which the launcher extends with <build>/share.
solid_add_translations(_mo_files)

add_custom_target(solid_qt_data ALL
    DEPENDS "${SOLID_DESKTOP_FILE}" "${SOLID_DEFAULT_SETTINGS_FILE}" ${_mo_files})
add_dependencies(solid_qt_data solid_qt_package solid_common_package)

message(STATUS "Run the Qt frontend with ${SOLID_LAUNCHER}")
