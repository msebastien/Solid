# GTK4 + libadwaita frontend of Solid (SOLID_FRONTEND=gtk).
#
# The application is Python (PyGObject) on top of the libsolid binding, so nothing is compiled
# here. This file stages the Python packages, compiles the GResource bundle and the
# translations, generates the launcher and the desktop files in the build tree, installs all of
# it (component Application, see the end of this file), and checks that the toolchain is present.
# It never looks for Qt.

if(NOT SOLID_BUILD_PYTHON)
    message(FATAL_ERROR
        "SOLID_FRONTEND=gtk needs the Python binding: configure with -DSOLID_BUILD_PYTHON=ON "
        "-DPython_EXECUTABLE=<project>/.venv/bin/python")
endif()

# -- Toolchain -----------------------------------------------------------------------------
find_program(SOLID_GLIB_COMPILE_RESOURCES glib-compile-resources REQUIRED)
include(SolidPythonProbe)
include(SolidTranslations)

# The interpreter that runs the application must provide PyGObject. The project .venv does not
# (PyGObject is a system package), so the first of these that does is used: the cache variable,
# the interpreter of the binding, then the system one (cmake/SolidPythonProbe.cmake).
# libsolid's extension is a stable-ABI module and loads in any Python >= 3.12.
set(SOLID_GTK_PYTHON "" CACHE FILEPATH
    "Python interpreter with PyGObject (GTK 4, libadwaita), numpy and pydantic")
solid_select_frontend_python(gtk)

# -- Python packages -----------------------------------------------------------------------
# solid_gtk is staged with a generated _config.py replacing the source-tree defaults.
# solid_common (shared with the Qt frontend) is staged by src/common.
set(SOLID_GTK_STAGING "${CMAKE_BINARY_DIR}/gtk-python" CACHE INTERNAL "Importable GTK frontend packages")
set(SOLID_GTK_RESOURCE_FILE "${CMAKE_BINARY_DIR}/share/${SOLID_APP_ID}/solid.gresource"
    CACHE INTERNAL "Compiled GResource bundle")
set(SOLID_GTK_LOCALE_DIR "${SOLID_LOCALE_DIR}")
set(SOLID_DEFAULT_SETTINGS_FILE "${CMAKE_BINARY_DIR}/share/${SOLID_APP_ID}/default-settings.json"
    CACHE INTERNAL "Generated default settings (application data)")

file(GLOB _gtk_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/solid_gtk/*.py")
list(FILTER _gtk_sources EXCLUDE REGEX "/_config\\.py$")

configure_file(solid_gtk/_config.py.in "${SOLID_GTK_STAGING}/solid_gtk/_config.py" @ONLY)
add_custom_target(solid_gtk_package ALL
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "${SOLID_GTK_STAGING}/solid_gtk"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_gtk_sources} "${SOLID_GTK_STAGING}/solid_gtk"
    DEPENDS ${_gtk_sources}
    COMMENT "Staging the GTK frontend packages in ${SOLID_GTK_STAGING}"
    VERBATIM)

# -- Resources -----------------------------------------------------------------------------
configure_file(data/solid.gresource.xml.in "${CMAKE_CURRENT_BINARY_DIR}/solid.gresource.xml" @ONLY)
file(GLOB_RECURSE _data_files CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/data/ui/*.ui" "${PROJECT_SOURCE_DIR}/src/common/data/icons/*.svg")
add_custom_command(
    OUTPUT "${SOLID_GTK_RESOURCE_FILE}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_BINARY_DIR}/share/${SOLID_APP_ID}"
    COMMAND "${SOLID_GLIB_COMPILE_RESOURCES}"
        "--sourcedir=${CMAKE_CURRENT_SOURCE_DIR}/data"
        "--sourcedir=${PROJECT_SOURCE_DIR}/src/common/data"
        "--target=${SOLID_GTK_RESOURCE_FILE}"
        "${CMAKE_CURRENT_BINARY_DIR}/solid.gresource.xml"
    DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/solid.gresource.xml" ${_data_files}
    COMMENT "Compiling the GResource bundle"
    VERBATIM)

# -- Default settings ----------------------------------------------------------------------
# Application data: the ViewerSettings() of the code, dumped as JSON. The tool imports the
# *staged* libsolid, so the command waits for solid_python_package (which copies settings.py)
# and reruns when settings.py, the tool or the extension (the enums) change: target-level
# dependencies alone would leave a stale file after a field default changes.
add_custom_command(
    OUTPUT "${SOLID_DEFAULT_SETTINGS_FILE}"
    COMMAND ${CMAKE_COMMAND} -E env ${SOLID_PYTHON_ENVIRONMENT}
        "${SOLID_GTK_PYTHON}" "${PROJECT_SOURCE_DIR}/src/common/tools/make_default_settings.py"
        "${SOLID_DEFAULT_SETTINGS_FILE}"
    DEPENDS "${PROJECT_SOURCE_DIR}/libsolid/python/libsolid/settings.py"
        "${PROJECT_SOURCE_DIR}/src/common/tools/make_default_settings.py"
        $<TARGET_FILE:solid_core>
        solid_python_package
    COMMENT "Generating default-settings.json"
    VERBATIM)

# -- Launcher and desktop integration of the build tree ------------------------------------
# The template takes SOLID_LAUNCHER_ORIGIN (where it starts Solid from), SOLID_LAUNCHER_PYTHON,
# SOLID_LAUNCHER_PYTHONPATH. All but the first are inside double quotes there: a generator for
# another tree must escape it for that context. This one passes the build tree; the install
# generates its own from the same template (solid_install_application()).
set(SOLID_LAUNCHER "${CMAKE_BINARY_DIR}/bin/solid")
set(SOLID_LAUNCHER_ORIGIN "the build tree")
set(SOLID_LAUNCHER_PYTHON "${SOLID_GTK_PYTHON}")
set(SOLID_LAUNCHER_PYTHONPATH
    "${SOLID_PYTHON_STAGING}:${SOLID_COMMON_STAGING}:${SOLID_GTK_STAGING}")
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
        "PYTHONPATH=${SOLID_PYTHON_STAGING}:${SOLID_COMMON_STAGING}:${SOLID_GTK_STAGING}"
        "${SOLID_GTK_PYTHON}" "${PROJECT_SOURCE_DIR}/src/common/tools/make_desktop.py"
        "${_desktop_l10n}" "${SOLID_DESKTOP_FILE}"
        "${_desktop_install_l10n}" "${SOLID_DESKTOP_INSTALL_TEMPLATE}"
    DEPENDS "${_desktop_l10n}" "${_desktop_install_l10n}"
        "${PROJECT_SOURCE_DIR}/src/common/tools/make_desktop.py"
        solid_python_package solid_common_package solid_gtk_package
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
# Shared with the Qt frontend: cmake/SolidTranslations.cmake.
solid_add_translations(_mo_files)

add_custom_target(solid_gtk_data ALL
    DEPENDS "${SOLID_GTK_RESOURCE_FILE}" "${SOLID_DESKTOP_FILE}" "${SOLID_DESKTOP_INSTALL_TEMPLATE}"
        "${SOLID_METAINFO_FILE}" "${SOLID_DEFAULT_SETTINGS_FILE}" ${_mo_files})
add_dependencies(solid_gtk_data solid_gtk_package solid_common_package)

# -- Installation (component Application) --------------------------------------------------
# libsolid and its Python package are installed by libsolid/ and libsolid/python. The sources come
# from the file lists above, so no build artifact, __pycache__ or source-tree _config.py is
# copied: the _config.py of solid_gtk is generated for the prefix of the install, with the
# absolute paths of the installed files.
if(NOT SKBUILD)
    solid_install_scope()  # Must stay the first install rule of this directory.
    solid_install_prefixed(_resource_file "${SOLID_INSTALL_PKGDATADIR}/solid.gresource")
    solid_install_prefixed(_locale_dir "${CMAKE_INSTALL_DATAROOTDIR}/locale")
    solid_install_prefixed(_default_settings "${SOLID_INSTALL_PKGDATADIR}/default-settings.json")
    solid_install_application(
        PACKAGE solid_gtk
        PACKAGE_SOURCES ${_gtk_sources}
        CONFIG_TEMPLATE "${CMAKE_CURRENT_SOURCE_DIR}/solid_gtk/_config.py.in"
        CONFIG_VARIABLES
            "SOLID_GTK_RESOURCE_FILE=${_resource_file}"
            "SOLID_GTK_LOCALE_DIR=${_locale_dir}"
            "SOLID_DEFAULT_SETTINGS_FILE=${_default_settings}"
        LAUNCHER_TEMPLATE "${CMAKE_CURRENT_SOURCE_DIR}/data/solid-launcher.in"
        DESKTOP_TEMPLATE "${SOLID_DESKTOP_INSTALL_TEMPLATE}"
        DATA_FILES "${SOLID_GTK_RESOURCE_FILE}"
        TRANSLATIONS ${_mo_files})
endif()

message(STATUS "Run the GTK frontend with ${SOLID_LAUNCHER}")
