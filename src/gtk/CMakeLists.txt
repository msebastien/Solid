# GTK4 + libadwaita frontend of Solid (SOLID_FRONTEND=gtk).
#
# The application is Python (PyGObject) on top of the libsolid binding, so nothing is compiled
# here. This file stages the Python packages, compiles the GResource bundle and the
# translations, generates the launcher and the desktop files in the build tree, and checks that
# the toolchain is present. It never looks for Qt.

if(NOT SOLID_BUILD_PYTHON)
    message(FATAL_ERROR
        "SOLID_FRONTEND=gtk needs the Python binding: configure with -DSOLID_BUILD_PYTHON=ON "
        "-DPython_EXECUTABLE=<project>/.venv/bin/python")
endif()

# -- Toolchain -----------------------------------------------------------------------------
find_program(SOLID_GLIB_COMPILE_RESOURCES glib-compile-resources REQUIRED)
include(SolidTranslations)

# The interpreter that runs the application must provide PyGObject. The project .venv does not
# (PyGObject is a system package), so the first of these that does is used: the cache variable,
# the interpreter of the binding, then the system one. libsolid's extension is a stable-ABI
# module and loads in any Python >= 3.12.
set(SOLID_GTK_PYTHON "" CACHE FILEPATH
    "Python interpreter with PyGObject (GTK 4, libadwaita), numpy and pydantic")
# GTK >= 4.19 and libadwaita >= 1.8 (AdwShortcutsDialog, which needs GTK 4.19.4) are checked through
# the introspection data the application really uses, so no -dev package is needed.
set(_gtk_probe
    "import gi; gi.require_version('Gtk','4.0'); gi.require_version('Adw','1'); from gi.repository import Gtk, Adw; import numpy, pydantic; assert Gtk.get_minor_version() >= 19 and (Adw.get_major_version(), Adw.get_minor_version()) >= (1, 8)")
set(_gtk_python "")
foreach(_candidate IN ITEMS "${SOLID_GTK_PYTHON}" "${Python_EXECUTABLE}" "/usr/bin/python3")
    if(_candidate AND EXISTS "${_candidate}")
        execute_process(
            COMMAND "${_candidate}" -c "${_gtk_probe}"
            RESULT_VARIABLE _probe_result OUTPUT_QUIET ERROR_QUIET)
        if(_probe_result EQUAL 0)
            set(_gtk_python "${_candidate}")
            break()
        endif()
    endif()
endforeach()
if(NOT _gtk_python)
    message(FATAL_ERROR
        "No Python interpreter provides PyGObject with GTK 4 and libadwaita, numpy and pydantic. "
        "Install python-gobject (and numpy, pydantic) or pass -DSOLID_GTK_PYTHON=<interpreter>.")
endif()
set(SOLID_GTK_PYTHON "${_gtk_python}" CACHE FILEPATH "Python interpreter of the GTK frontend" FORCE)
message(STATUS "GTK frontend interpreter: ${SOLID_GTK_PYTHON}")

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

# -- Launcher and desktop integration (build tree only, no install rules yet) --------------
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
        "PYTHONPATH=${SOLID_PYTHON_STAGING}:${SOLID_COMMON_STAGING}:${SOLID_GTK_STAGING}"
        "${SOLID_GTK_PYTHON}" "${PROJECT_SOURCE_DIR}/src/common/tools/make_desktop.py"
        "${CMAKE_CURRENT_BINARY_DIR}/app.desktop.in" "${SOLID_DESKTOP_FILE}"
    DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/app.desktop.in" "${PROJECT_SOURCE_DIR}/src/common/tools/make_desktop.py"
        solid_python_package solid_common_package solid_gtk_package
    COMMENT "Generating ${SOLID_APP_ID}.desktop"
    VERBATIM)

set(SOLID_METAINFO_FILE "${CMAKE_BINARY_DIR}/share/metainfo/${SOLID_APP_ID}.metainfo.xml"
    CACHE INTERNAL "Generated AppStream metainfo")
configure_file("${PROJECT_SOURCE_DIR}/src/common/data/app.metainfo.xml.in" "${SOLID_METAINFO_FILE}" @ONLY)

# -- Translations --------------------------------------------------------------------------
# Shared with the Qt frontend: cmake/SolidTranslations.cmake.
solid_add_translations(_mo_files)

add_custom_target(solid_gtk_data ALL
    DEPENDS "${SOLID_GTK_RESOURCE_FILE}" "${SOLID_DESKTOP_FILE}" "${SOLID_DEFAULT_SETTINGS_FILE}"
        ${_mo_files})
add_dependencies(solid_gtk_data solid_gtk_package solid_common_package)

message(STATUS "Run the GTK frontend with ${SOLID_LAUNCHER}")
