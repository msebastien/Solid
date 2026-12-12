# The install rules of an application (component Application), shared by the frontends.
#
# A frontend calls solid_install_application() from its own directory, after
# solid_install_scope() (SolidInstallScope.cmake), which must stay the first install rule there.
# The Python sources are installed from the filtered file lists of the build (never a whole
# directory: a __pycache__ or a test file must not follow), and the files that name a path
# (_config.py, the launcher, the desktop file) are generated when `cmake --install` runs, with the
# absolute paths of the prefix that is chosen then (solid_install_generated()).
#
# The wheel (SKBUILD) installs none of this.
include_guard(GLOBAL)

# Where the scripts of solid_install_generated() are written, and the code they run.
set(_SOLID_GENERATE_INSTALL_FILE "${CMAKE_CURRENT_LIST_DIR}/GenerateInstallFile.cmake")

# solid_install_prefixed(<out> <directory>)
#
# Sets <out> to <directory> (prefix-relative, or absolute when the user made a CMAKE_INSTALL_*DIR
# absolute) in the form that solid_install_generated() turns into an absolute path at install time:
# @PREFIX@/<directory>.
function(solid_install_prefixed out directory)
    if(IS_ABSOLUTE "${directory}")
        set(${out} "${directory}" PARENT_SCOPE)
    else()
        set(${out} "@PREFIX@/${directory}" PARENT_SCOPE)
    endif()
endfunction()

# The content of a bracket argument that holds <value>, whatever it holds.
function(_solid_bracket_argument out value)
    set(_equals "==")
    while("${value}" MATCHES "\\]${_equals}\\]" OR "${value}" MATCHES "\\]${_equals}$")
        string(APPEND _equals "=")
    endwhile()
    set(${out} "[${_equals}[${value}]${_equals}]" PARENT_SCOPE)
endfunction()

# solid_install_generated(TEMPLATE <file> NAME <name> DESTINATION <dir> COMPONENT <component>
#     [PROGRAM] [ESCAPE <none|python|shell|desktop>] [PATH_LISTS <variable>...]
#     VARIABLES <NAME=value>...)
#
# Installs <name> into <dir> (prefix-relative or absolute) from <template>, written by an install
# script (cmake/GenerateInstallFile.cmake) rather than a build step: the paths of the installed
# application are only known then.
# - VARIABLES give the @NAME@ of the template, all of them: the install fails on any other. The
#   values are those of the configuration, embedded in the script; @PREFIX@ in a value becomes the
#   prefix of the install (see solid_install_prefixed()). A value must not hold a line break.
# - ESCAPE is the language of the file: its values are escaped to sit in a double-quoted string.
# - PATH_LISTS names the variables that hold several paths joined with ":".
# - PROGRAM installs it executable (755), else 644.
# The result is also in the manifest of the install. The wheel installs nothing.
function(solid_install_generated)
    if(SKBUILD)
        return()
    endif()
    cmake_parse_arguments(PARSE_ARGV 0 _arg "PROGRAM"
        "TEMPLATE;NAME;DESTINATION;COMPONENT;ESCAPE" "PATH_LISTS;VARIABLES")
    foreach(_required IN ITEMS TEMPLATE NAME DESTINATION COMPONENT)
        if(NOT _arg_${_required})
            message(FATAL_ERROR "solid_install_generated: ${_required} is required")
        endif()
    endforeach()
    if(_arg_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR "solid_install_generated: unexpected ${_arg_UNPARSED_ARGUMENTS}")
    endif()
    if(NOT IS_ABSOLUTE "${_arg_TEMPLATE}")
        message(FATAL_ERROR "solid_install_generated: TEMPLATE must be an absolute path")
    endif()
    _solid_bracket_argument(_helper "${_SOLID_GENERATE_INSTALL_FILE}")
    set(_code "include(${_helper})\nsolid_generate_install_file(\n")
    foreach(_key IN ITEMS TEMPLATE DESTINATION NAME)
        _solid_bracket_argument(_value "${_arg_${_key}}")
        string(APPEND _code "    ${_key} ${_value}\n")
    endforeach()
    if(_arg_ESCAPE)
        string(APPEND _code "    ESCAPE ${_arg_ESCAPE}\n")
    endif()
    if(_arg_PROGRAM)
        string(APPEND _code "    PROGRAM\n")
    endif()
    string(APPEND _code "    PATH_LISTS")
    foreach(_item IN LISTS _arg_PATH_LISTS)
        string(APPEND _code " ${_item}")
    endforeach()
    string(APPEND _code "\n    VARIABLES\n")
    foreach(_item IN LISTS _arg_VARIABLES)
        _solid_bracket_argument(_value "${_item}")
        string(APPEND _code "        ${_value}\n")
    endforeach()
    string(APPEND _code ")\n")

    string(MAKE_C_IDENTIFIER "${_arg_DESTINATION}/${_arg_NAME}" _identifier)
    set(_script "${CMAKE_CURRENT_BINARY_DIR}/install-generated/${_identifier}.cmake")
    file(WRITE "${_script}" "${_code}")
    install(SCRIPT "${_script}" COMPONENT ${_arg_COMPONENT})
endfunction()

# solid_install_application(
#     PACKAGE <python package>            # solid_gtk
#     PACKAGE_SOURCES <file>...           # the filtered *.py of the package, without _config.py
#     CONFIG_TEMPLATE <file>              # its _config.py.in
#     CONFIG_VARIABLES <NAME=value>...    # what the template needs, besides SOLID_APP_ID and
#                                         # PROJECT_VERSION (see solid_install_generated())
#     [CONFIG_PATH_LISTS <variable>...]   # those that hold several paths joined with ":"
#     LAUNCHER_TEMPLATE <file>
#     [LAUNCHER_VARIABLES <NAME=value>...]  # more than SOLID_LAUNCHER_{ORIGIN,PYTHON,PYTHONPATH}
#     DESKTOP_TEMPLATE <file>             # translated, MIME types filled, @SOLID_APP_ID@ and
#                                         # @SOLID_LAUNCHER@ left
#     [DATA_FILES <file>...]              # more files of ${SOLID_INSTALL_PKGDATADIR}
#     [TRANSLATIONS <solid.mo>...])
#
# What the frontends have in common, into the layout of the plan: solid_common and the package
# with their generated _config.py in ${PKGDATA}/python, default-settings.json and the DATA_FILES
# in ${PKGDATA}, the launcher in bin, the desktop file (Exec= naming that launcher), the metainfo,
# the icons and the translations. The launcher starts SOLID_INSTALL_PYTHON with both Python
# directories (the one of libsolid, installed by libsolid/python, and ${PKGDATA}/python) on its
# PYTHONPATH. The frontend declares the directories of what it installs itself.
function(solid_install_application)
    if(SKBUILD)
        return()
    endif()
    set(_lists PACKAGE_SOURCES CONFIG_VARIABLES CONFIG_PATH_LISTS LAUNCHER_VARIABLES DATA_FILES
        TRANSLATIONS)
    cmake_parse_arguments(PARSE_ARGV 0 _arg ""
        "PACKAGE;CONFIG_TEMPLATE;LAUNCHER_TEMPLATE;DESKTOP_TEMPLATE" "${_lists}")
    foreach(_required IN ITEMS PACKAGE PACKAGE_SOURCES CONFIG_TEMPLATE LAUNCHER_TEMPLATE
            DESKTOP_TEMPLATE)
        if(NOT _arg_${_required})
            message(FATAL_ERROR "solid_install_application: ${_required} is required")
        endif()
    endforeach()
    if(_arg_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR "solid_install_application: unexpected ${_arg_UNPARSED_ARGUMENTS}")
    endif()

    set(_pkgdata "${SOLID_INSTALL_PKGDATADIR}")
    set(_python "${_pkgdata}/python")
    set(_applications "${CMAKE_INSTALL_DATAROOTDIR}/applications")
    set(_metainfo "${CMAKE_INSTALL_DATAROOTDIR}/metainfo")
    set(_scalable "${CMAKE_INSTALL_DATAROOTDIR}/icons/hicolor/scalable/apps")
    set(_symbolic "${CMAKE_INSTALL_DATAROOTDIR}/icons/hicolor/symbolic/apps")
    # Always there: _config.py names it, whether a language is shipped or not.
    set(_locale "${CMAKE_INSTALL_DATAROOTDIR}/locale")

    solid_install_directories(Application
        "${CMAKE_INSTALL_BINDIR}" "${_applications}" "${_metainfo}" "${_scalable}" "${_symbolic}"
        "${_locale}" "${_pkgdata}" "${_python}/solid_common" "${_python}/${_arg_PACKAGE}")

    # Python: the sources, and the _config.py that holds the paths. solid_common's holds the
    # application ID only, so the one of the build is right; the frontend's names files, and is
    # generated for the prefix.
    install(FILES ${SOLID_COMMON_SOURCES}
        "${SOLID_COMMON_STAGING}/solid_common/_config.py"
        DESTINATION "${_python}/solid_common"
        COMPONENT Application)
    install(FILES ${_arg_PACKAGE_SOURCES}
        DESTINATION "${_python}/${_arg_PACKAGE}"
        COMPONENT Application)
    solid_install_generated(
        TEMPLATE "${_arg_CONFIG_TEMPLATE}"
        NAME _config.py
        DESTINATION "${_python}/${_arg_PACKAGE}"
        COMPONENT Application
        ESCAPE python
        PATH_LISTS ${_arg_CONFIG_PATH_LISTS}
        VARIABLES
            "SOLID_APP_ID=${SOLID_APP_ID}"
            "PROJECT_VERSION=${PROJECT_VERSION}"
            ${_arg_CONFIG_VARIABLES})

    # Application data.
    install(FILES "${SOLID_DEFAULT_SETTINGS_FILE}" ${_arg_DATA_FILES}
        DESTINATION "${_pkgdata}"
        COMPONENT Application)

    # The launcher. The interpreter is the system one: it never names a build tree or a virtual
    # environment.
    solid_install_prefixed(_libsolid_python "${SOLID_INSTALL_LIBSOLID_PYTHONDIR}")
    solid_install_prefixed(_app_python "${_python}")
    solid_install_generated(
        TEMPLATE "${_arg_LAUNCHER_TEMPLATE}"
        NAME solid
        DESTINATION "${CMAKE_INSTALL_BINDIR}"
        COMPONENT Application
        PROGRAM
        ESCAPE shell
        PATH_LISTS SOLID_LAUNCHER_PYTHONPATH
        VARIABLES
            "SOLID_LAUNCHER_ORIGIN=the installation in @PREFIX@"
            "SOLID_LAUNCHER_PYTHON=${SOLID_INSTALL_PYTHON}"
            "SOLID_LAUNCHER_PYTHONPATH=${_libsolid_python}:${_app_python}"
            ${_arg_LAUNCHER_VARIABLES})

    # Desktop integration: the entry names the installed launcher by its absolute path.
    solid_install_prefixed(_launcher "${CMAKE_INSTALL_BINDIR}/solid")
    solid_install_generated(
        TEMPLATE "${_arg_DESKTOP_TEMPLATE}"
        NAME "${SOLID_APP_ID}.desktop"
        DESTINATION "${_applications}"
        COMPONENT Application
        ESCAPE desktop
        VARIABLES
            "SOLID_APP_ID=${SOLID_APP_ID}"
            "SOLID_LAUNCHER=${_launcher}")
    install(FILES "${SOLID_METAINFO_FILE}"
        DESTINATION "${_metainfo}"
        COMPONENT Application)
    install(FILES "${PROJECT_SOURCE_DIR}/src/common/data/icons/solid.svg"
        DESTINATION "${_scalable}"
        RENAME "${SOLID_APP_ID}.svg"
        COMPONENT Application)
    install(FILES "${PROJECT_SOURCE_DIR}/src/common/data/icons/solid-symbolic.svg"
        DESTINATION "${_symbolic}"
        RENAME "${SOLID_APP_ID}-symbolic.svg"
        COMPONENT Application)

    solid_install_translations(Application ${_arg_TRANSLATIONS})
endfunction()
