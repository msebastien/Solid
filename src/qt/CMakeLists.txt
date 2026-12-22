# Qt6 + Kirigami frontend of Solid (SOLID_FRONTEND=qt).
#
# Two parts. The C++ QML plugin (plugin/, module Solid.Viewer) is always built and installed. The
# application is Python (PySide6) and QML on top of it and of the libsolid binding, so nothing
# else is compiled here: this file stages the Python package and the QML files, generates the
# launcher and the desktop file in the build tree, installs all of it (component Application, see
# the end of this file), and checks that the toolchain is present. It never looks for GTK.

add_subdirectory(plugin)

# Without the binding there is no application: the plugin (built and installed by plugin/) is all.
if(NOT SOLID_BUILD_PYTHON)
    message(STATUS
        "Qt frontend: only the QML plugin is built and installed. The application needs the "
        "Python binding: configure with -DSOLID_BUILD_PYTHON=ON (for development, also "
        "-DPython_EXECUTABLE=<project>/.venv/bin/python)")
    return()
endif()

include(SolidPythonProbe)
include(SolidTranslations)

# -- Toolchain -----------------------------------------------------------------------------
# The interpreter that runs the application must provide PySide6, numpy and pydantic, and the
# QML modules of Kirigami must be installed. The project .venv has no PySide6 (a system
# package), so the first of these that does is used: the cache variable, the interpreter of the
# binding, then the system one (cmake/SolidPythonProbe.cmake). libsolid's extension is a
# stable-ABI module and loads in any Python >= 3.12.
set(SOLID_QT_PYTHON "" CACHE FILEPATH
    "Python interpreter with PySide6 (Qt Quick, Widgets, Network), numpy and pydantic")
solid_select_frontend_python(qt)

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

# -- Launcher and desktop integration of the build tree ------------------------------------
# The template takes SOLID_LAUNCHER_ORIGIN (where it starts Solid from), SOLID_LAUNCHER_PYTHON,
# SOLID_LAUNCHER_PYTHONPATH and SOLID_LAUNCHER_DATADIR (the directory put in XDG_DATA_DIRS). All
# but the first are inside double quotes there: a generator for another tree must escape them for
# that context. This one passes the build tree; the install generates its own from the same
# template (solid_install_application()).
set(SOLID_LAUNCHER "${CMAKE_BINARY_DIR}/bin/solid")
set(SOLID_LAUNCHER_ORIGIN "the build tree")
set(SOLID_LAUNCHER_PYTHON "${SOLID_QT_PYTHON}")
set(SOLID_LAUNCHER_PYTHONPATH
    "${SOLID_PYTHON_STAGING}:${SOLID_COMMON_STAGING}:${SOLID_QT_STAGING}")
set(SOLID_LAUNCHER_DATADIR "${CMAKE_BINARY_DIR}/share")
configure_file(data/solid-launcher.in "${SOLID_LAUNCHER}" @ONLY
    FILE_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE
        WORLD_READ WORLD_EXECUTE)

# The MIME types are only known once libsolid runs, so the placeholder survives configure_file
# and src/common/tools/make_desktop.py fills it at build time. It does so for two templates: the
# configured one, for the desktop file of the build tree (which names its launcher), and the raw
# one, which the install completes (solid_install_generated(), which fails on a placeholder that
# nothing gives a value to, as configure_file would silently empty it) with the absolute path
# of the installed launcher. Both are first given the translations of translations/ (msgfmt
# --desktop: the Name[fr]= lines), so that make_desktop.py only ever sees finished text.
set(SOLID_MIME_TYPES "@SOLID_MIME_TYPES@")
configure_file(data/app.desktop.in "${CMAKE_CURRENT_BINARY_DIR}/app.desktop.in" @ONLY)
set(_desktop_l10n "${CMAKE_CURRENT_BINARY_DIR}/app.desktop.l10n.in")
set(_desktop_install_l10n "${CMAKE_CURRENT_BINARY_DIR}/install.desktop.l10n.in")
solid_translate_file(OUTPUT "${_desktop_l10n}"
    TEMPLATE "${CMAKE_CURRENT_BINARY_DIR}/app.desktop.in" TYPE desktop)
solid_translate_file(OUTPUT "${_desktop_install_l10n}"
    TEMPLATE "${CMAKE_CURRENT_SOURCE_DIR}/data/app.desktop.in" TYPE desktop)
set(SOLID_DESKTOP_INSTALL_TEMPLATE "${CMAKE_CURRENT_BINARY_DIR}/install.desktop.in")
set(SOLID_DESKTOP_FILE "${CMAKE_BINARY_DIR}/share/applications/${SOLID_APP_ID}.desktop"
    CACHE INTERNAL "Generated desktop file")
add_custom_command(
    OUTPUT "${SOLID_DESKTOP_FILE}" "${SOLID_DESKTOP_INSTALL_TEMPLATE}"
    COMMAND ${CMAKE_COMMAND} -E env ${SOLID_PYTHON_ENVIRONMENT}
        "PYTHONPATH=${SOLID_PYTHON_STAGING}:${SOLID_COMMON_STAGING}:${SOLID_QT_STAGING}"
        "${SOLID_QT_PYTHON}" "${PROJECT_SOURCE_DIR}/src/common/tools/make_desktop.py"
        "${_desktop_l10n}" "${SOLID_DESKTOP_FILE}"
        "${_desktop_install_l10n}" "${SOLID_DESKTOP_INSTALL_TEMPLATE}"
    DEPENDS "${_desktop_l10n}" "${_desktop_install_l10n}"
        "${PROJECT_SOURCE_DIR}/src/common/tools/make_desktop.py"
        solid_python_package solid_common_package solid_qt_package
    COMMENT "Generating ${SOLID_APP_ID}.desktop"
    VERBATIM)

# The metainfo is translated at build time (msgfmt --xml, translations/): the placeholders are
# filled in first, so no translation goes through configure_file, and the configured copy is named
# *.metainfo.xml.in because msgfmt finds the rules of that format by the name of the file.
set(SOLID_METAINFO_FILE "${CMAKE_BINARY_DIR}/share/metainfo/${SOLID_APP_ID}.metainfo.xml"
    CACHE INTERNAL "Generated AppStream metainfo")
# The screenshots differ between the frontends: data/screenshots.xml is inserted in the template
# as it is (indented for its place there, and without a final newline, which would add a blank line).
# Their images are in screenshots/ and are served from the repository, which no build reads.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/data/screenshots.xml")
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/data/screenshots.xml" SOLID_SCREENSHOTS)
configure_file("${PROJECT_SOURCE_DIR}/src/common/data/app.metainfo.xml.in"
    "${CMAKE_CURRENT_BINARY_DIR}/${SOLID_APP_ID}.metainfo.xml.in" @ONLY)
solid_translate_file(OUTPUT "${SOLID_METAINFO_FILE}"
    TEMPLATE "${CMAKE_CURRENT_BINARY_DIR}/${SOLID_APP_ID}.metainfo.xml.in" TYPE xml)

# -- Translations --------------------------------------------------------------------------
# Shared with the GTK frontend: cmake/SolidTranslations.cmake. KI18n finds the catalogs under
# XDG_DATA_DIRS, which the launcher extends with <build>/share.
solid_add_translations(_mo_files)

add_custom_target(solid_qt_data ALL
    DEPENDS "${SOLID_DESKTOP_FILE}" "${SOLID_DESKTOP_INSTALL_TEMPLATE}" "${SOLID_METAINFO_FILE}"
        "${SOLID_DEFAULT_SETTINGS_FILE}" ${_mo_files})
add_dependencies(solid_qt_data solid_qt_package solid_common_package)

# -- Installation (component Application) --------------------------------------------------
# The plugin is installed by plugin/; libsolid and its Python package by libsolid/ and
# libsolid/python. The sources come from the file lists above, so no build artifact, __pycache__
# or source-tree _config.py is copied: the _config.py of solid_qt is generated for the prefix of
# the install, with the absolute paths of the installed files. The QML import path holds the
# directory of the plugin and the one of the application's QML files; the launcher puts the
# data directory (the translations, the icon) in XDG_DATA_DIRS when it runs.
if(NOT SKBUILD)
    solid_install_scope()  # Must stay the first install rule of this directory.
    set(_qml_dir "${SOLID_INSTALL_PKGDATADIR}/qml")
    solid_install_directories(Application "${_qml_dir}")
    install(FILES ${_qml_files}
        DESTINATION "${_qml_dir}"
        COMPONENT Application)
    solid_install_prefixed(_qml_dir_installed "${_qml_dir}")
    solid_install_prefixed(_plugin_root "${SOLID_INSTALL_PKGLIBDIR}/qml")
    solid_install_prefixed(_locale_dir "${CMAKE_INSTALL_DATAROOTDIR}/locale")
    solid_install_prefixed(_data_dir "${CMAKE_INSTALL_DATAROOTDIR}")
    solid_install_prefixed(_icon_file
        "${CMAKE_INSTALL_DATAROOTDIR}/icons/hicolor/scalable/apps/${SOLID_APP_ID}.svg")
    solid_install_prefixed(_default_settings "${SOLID_INSTALL_PKGDATADIR}/default-settings.json")
    solid_install_application(
        PACKAGE solid_qt
        PACKAGE_SOURCES ${_qt_sources}
        CONFIG_TEMPLATE "${CMAKE_CURRENT_SOURCE_DIR}/solid_qt/_config.py.in"
        CONFIG_VARIABLES
            "SOLID_QT_QML_STAGING=${_qml_dir_installed}"
            "SOLID_QML_IMPORT_PATH=${_plugin_root}:${_qml_dir_installed}"
            "SOLID_LOCALE_DIR=${_locale_dir}"
            "SOLID_QT_ICON_FILE=${_icon_file}"
            "SOLID_DEFAULT_SETTINGS_FILE=${_default_settings}"
        CONFIG_PATH_LISTS SOLID_QML_IMPORT_PATH
        LAUNCHER_TEMPLATE "${CMAKE_CURRENT_SOURCE_DIR}/data/solid-launcher.in"
        LAUNCHER_VARIABLES "SOLID_LAUNCHER_DATADIR=${_data_dir}"
        DESKTOP_TEMPLATE "${SOLID_DESKTOP_INSTALL_TEMPLATE}"
        TRANSLATIONS ${_mo_files})
endif()

message(STATUS "Run the Qt frontend with ${SOLID_LAUNCHER}")
