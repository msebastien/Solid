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

# -- Application identity ------------------------------------------------------------------
# One identifier drives the GApplication name, the resource prefix, the icon and the names of
# the desktop and metainfo files. Change it here only.
set(SOLID_APP_ID "io.github.msebastien.Solid" CACHE STRING "Reverse-DNS application ID")
if(NOT SOLID_APP_ID MATCHES "^[A-Za-z_][A-Za-z0-9_-]*(\\.[A-Za-z_][A-Za-z0-9_-]*)+$")
    message(FATAL_ERROR "SOLID_APP_ID '${SOLID_APP_ID}' is not a reverse-DNS identifier")
endif()
string(REPLACE "." "/" _app_path "${SOLID_APP_ID}")
set(SOLID_RESOURCE_PREFIX "/${_app_path}" CACHE INTERNAL "Resource base path")

# -- Toolchain -----------------------------------------------------------------------------
find_program(SOLID_GLIB_COMPILE_RESOURCES glib-compile-resources REQUIRED)
find_program(SOLID_MSGFMT msgfmt)
find_program(SOLID_XGETTEXT xgettext)

# The interpreter that runs the application must provide PyGObject. The project .venv does not
# (PyGObject is a system package), so the first of these that does is used: the cache variable,
# the interpreter of the binding, then the system one. libsolid's extension is a stable-ABI
# module and loads in any Python >= 3.12.
set(SOLID_GTK_PYTHON "" CACHE FILEPATH
    "Python interpreter with PyGObject (GTK 4, libadwaita), numpy and pydantic")
# GTK >= 4.14 and libadwaita >= 1.8 (AdwShortcutsDialog) are checked through the introspection
# data the application really uses, so no -dev package is needed.
set(_gtk_probe
    "import gi; gi.require_version('Gtk','4.0'); gi.require_version('Adw','1'); from gi.repository import Gtk, Adw; import numpy, pydantic; assert Gtk.get_minor_version() >= 14 and (Adw.get_major_version(), Adw.get_minor_version()) >= (1, 8)")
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
set(SOLID_GTK_RESOURCE_FILE "${CMAKE_BINARY_DIR}/share/solid/solid.gresource"
    CACHE INTERNAL "Compiled GResource bundle")
set(SOLID_GTK_LOCALE_DIR "${CMAKE_BINARY_DIR}/share/locale")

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
    "${CMAKE_CURRENT_SOURCE_DIR}/data/ui/*.ui" "${CMAKE_CURRENT_SOURCE_DIR}/data/icons/*.svg")
add_custom_command(
    OUTPUT "${SOLID_GTK_RESOURCE_FILE}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_BINARY_DIR}/share/solid"
    COMMAND "${SOLID_GLIB_COMPILE_RESOURCES}"
        "--sourcedir=${CMAKE_CURRENT_SOURCE_DIR}/data"
        "--target=${SOLID_GTK_RESOURCE_FILE}"
        "${CMAKE_CURRENT_BINARY_DIR}/solid.gresource.xml"
    DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/solid.gresource.xml" ${_data_files}
    COMMENT "Compiling the GResource bundle"
    VERBATIM)

# -- Launcher and desktop integration (build tree only, no install rules yet) --------------
set(SOLID_LAUNCHER "${CMAKE_BINARY_DIR}/bin/solid")
configure_file(data/solid-launcher.in "${SOLID_LAUNCHER}" @ONLY
    FILE_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE
        WORLD_READ WORLD_EXECUTE)

# The MIME types are only known once libsolid runs, so the placeholder survives configure_file
# and tools/make_desktop.py fills it at build time.
set(SOLID_MIME_TYPES "@SOLID_MIME_TYPES@")
configure_file(data/app.desktop.in "${CMAKE_CURRENT_BINARY_DIR}/app.desktop.in" @ONLY)
set(SOLID_DESKTOP_FILE "${CMAKE_BINARY_DIR}/share/applications/${SOLID_APP_ID}.desktop"
    CACHE INTERNAL "Generated desktop file")
add_custom_command(
    OUTPUT "${SOLID_DESKTOP_FILE}"
    COMMAND ${CMAKE_COMMAND} -E env ${SOLID_PYTHON_ENVIRONMENT}
        "PYTHONPATH=${SOLID_PYTHON_STAGING}:${SOLID_COMMON_STAGING}:${SOLID_GTK_STAGING}"
        "${SOLID_GTK_PYTHON}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make_desktop.py"
        "${CMAKE_CURRENT_BINARY_DIR}/app.desktop.in" "${SOLID_DESKTOP_FILE}"
    DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/app.desktop.in" tools/make_desktop.py
        solid_python_package solid_common_package solid_gtk_package
    COMMENT "Generating ${SOLID_APP_ID}.desktop"
    VERBATIM)

set(SOLID_METAINFO_FILE "${CMAKE_BINARY_DIR}/share/metainfo/${SOLID_APP_ID}.metainfo.xml"
    CACHE INTERNAL "Generated AppStream metainfo")
configure_file(data/app.metainfo.xml.in "${SOLID_METAINFO_FILE}" @ONLY)

# -- Translations --------------------------------------------------------------------------
# The catalog is translations/po/solid.pot (target solid-pot, run by hand). Each language of
# translations/po/LINGUAS is compiled into <build>/share/locale/<lang>/LC_MESSAGES/solid.mo.
set(_po_dir "${PROJECT_SOURCE_DIR}/translations/po")
set(_mo_files "")
if(SOLID_MSGFMT AND EXISTS "${_po_dir}/LINGUAS")
    file(STRINGS "${_po_dir}/LINGUAS" _linguas REGEX "^[^#]")
    foreach(_lang IN LISTS _linguas)
        set(_mo "${SOLID_GTK_LOCALE_DIR}/${_lang}/LC_MESSAGES/solid.mo")
        add_custom_command(
            OUTPUT "${_mo}"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${SOLID_GTK_LOCALE_DIR}/${_lang}/LC_MESSAGES"
            COMMAND "${SOLID_MSGFMT}" --check -o "${_mo}" "${_po_dir}/${_lang}.po"
            DEPENDS "${_po_dir}/${_lang}.po"
            COMMENT "Compiling the ${_lang} translation"
            VERBATIM)
        list(APPEND _mo_files "${_mo}")
    endforeach()
endif()
if(SOLID_XGETTEXT AND EXISTS "${_po_dir}/POTFILES.in")
    add_custom_target(solid-pot
        COMMAND "${SOLID_XGETTEXT}" --from-code=UTF-8 --add-comments --keyword=_ --keyword=translate --keyword=ngettext:1,2
            "--files-from=translations/po/POTFILES.in"
            --package-name=Solid --package-version=${PROJECT_VERSION}
            -o "translations/po/solid.pot"
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        COMMENT "Updating translations/po/solid.pot"
        VERBATIM)
endif()

add_custom_target(solid_gtk_data ALL
    DEPENDS "${SOLID_GTK_RESOURCE_FILE}" "${SOLID_DESKTOP_FILE}" ${_mo_files})
add_dependencies(solid_gtk_data solid_gtk_package solid_common_package)

message(STATUS "Run the GTK frontend with ${SOLID_LAUNCHER}")
