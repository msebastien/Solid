# Tests of `cmake --install` (label `install`). They are `cmake -P` scripts that install the build
# tree into directories below it, with a fake HOME, fake XDG directories and a fake manifest
# directory: nothing is written outside the build tree. They share it, hence the resource lock.

foreach(_dir IN ITEMS BINDIR LIBDIR INCLUDEDIR DATAROOTDIR DATADIR)
    if(IS_ABSOLUTE "${CMAKE_INSTALL_${_dir}}")
        message(WARNING
            "CMAKE_INSTALL_${_dir} is absolute: the install tests would write outside the build "
            "tree, so they are not registered")
        return()
    endif()
endforeach()

# The same for a directory of the Python package that leaves the prefix through "..".
cmake_path(SET _python_dir NORMALIZE "${SOLID_INSTALL_LIBSOLID_PYTHONDIR}")
if(_python_dir MATCHES "^\\.\\.(/|$)")
    message(WARNING
        "The libsolid Python package is installed outside the prefix: the install tests would "
        "write outside the build tree, so they are not registered")
    return()
endif()

# Optional: a check whose tool is missing is skipped.
find_program(SOLID_READELF readelf)
find_program(SOLID_LDD ldd)
find_program(SOLID_PKG_CONFIG NAMES pkg-config pkgconf)
find_program(SOLID_DESKTOP_FILE_VALIDATE desktop-file-validate)
find_program(SOLID_APPSTREAMCLI appstreamcli)
find_program(SOLID_MSGFMT msgfmt)
find_program(SOLID_MSGUNFMT msgunfmt)

# -- Expected files --------------------------------------------------------------------------
# Prefix-relative, one list per install component: the tests compare the installed trees with
# them exactly, so a new install rule must add its files here (per configuration if need be).
file(GLOB_RECURSE _public_headers CONFIGURE_DEPENDS
    RELATIVE "${PROJECT_SOURCE_DIR}/libsolid/include"
    "${PROJECT_SOURCE_DIR}/libsolid/include/*.hpp")
list(TRANSFORM _public_headers PREPEND "${CMAKE_INSTALL_INCLUDEDIR}/")

# The configuration in the name of the exported targets file.
set(_config_name "$<IF:$<BOOL:$<CONFIG>>,$<LOWER_CASE:$<CONFIG>>,noconfig>")
set(_expected_Runtime
    "${CMAKE_INSTALL_LIBDIR}/$<TARGET_FILE_NAME:solid>"
    "${CMAKE_INSTALL_LIBDIR}/$<TARGET_SONAME_FILE_NAME:solid>")
set(_expected_Development
    "${CMAKE_INSTALL_LIBDIR}/$<TARGET_LINKER_FILE_NAME:solid>"
    ${_public_headers}
    "${CMAKE_INSTALL_INCLUDEDIR}/solid/export.hpp"
    "${SOLID_INSTALL_CMAKEDIR}/SolidConfig.cmake"
    "${SOLID_INSTALL_CMAKEDIR}/SolidConfigVersion.cmake"
    "${SOLID_INSTALL_CMAKEDIR}/SolidTargets.cmake"
    "${SOLID_INSTALL_CMAKEDIR}/SolidTargets-${_config_name}.cmake"
    "${SOLID_INSTALL_PKGCONFIGDIR}/solid.pc")
set(_expected_Python "")
set(_python_venv FALSE)
if(SOLID_BUILD_PYTHON)
    solid_python_is_venv("${Python_EXECUTABLE}" _python_venv)
    set(_source_package "${PROJECT_SOURCE_DIR}/libsolid/python/libsolid")
    file(GLOB _python_files CONFIGURE_DEPENDS RELATIVE "${_source_package}"
        "${_source_package}/*.py" "${_source_package}/*.pyi" "${_source_package}/py.typed")
    set(_package "${SOLID_INSTALL_LIBSOLID_PYTHONDIR}/libsolid")
    list(TRANSFORM _python_files PREPEND "${_package}/")
    set(_expected_Python "${_package}/$<TARGET_FILE_NAME:solid_core>" ${_python_files})
endif()
set(_expected_Application "")
# Installed files that must be executable (mode 755). Shared libraries need not be listed.
set(_expected_programs "")
# The plugin of the Qt frontend: installed whether the application is built or not. Its file name
# is the one of the library target (it is also the plugin), the others come from the module.
set(_qt_plugin_dir "")
set(_qt_plugin_library "")
if(SOLID_FRONTEND STREQUAL "qt")
    set(_qt_plugin_dir "${SOLID_QT_PLUGIN_INSTALL_DIR}")
    set(_qt_plugin_library "$<TARGET_FILE_NAME:solid_qt_viewer>")
    list(APPEND _expected_Application
        "${_qt_plugin_dir}/qmldir"
        "${_qt_plugin_dir}/${SOLID_QT_PLUGIN_TYPEINFO}"
        "${_qt_plugin_dir}/${_qt_plugin_library}")
endif()
# The application of the frontend that is built (component Application). The Python files are
# the ones of the source packages, whose _config.py is replaced by the one of the install.
if(SOLID_BUILD_PYTHON AND SOLID_FRONTEND MATCHES "^(gtk|qt)$")
    set(_pkgdata "${SOLID_INSTALL_PKGDATADIR}")
    set(_share "${CMAKE_INSTALL_DATAROOTDIR}")
    foreach(_package IN ITEMS common/solid_common ${SOLID_FRONTEND}/solid_${SOLID_FRONTEND})
        file(GLOB _package_files CONFIGURE_DEPENDS RELATIVE "${PROJECT_SOURCE_DIR}/src/${_package}"
            "${PROJECT_SOURCE_DIR}/src/${_package}/*.py")
        cmake_path(GET _package FILENAME _package_name)
        list(TRANSFORM _package_files PREPEND "${_pkgdata}/python/${_package_name}/")
        list(APPEND _expected_Application ${_package_files})
    endforeach()
    if(SOLID_FRONTEND STREQUAL "gtk")
        list(APPEND _expected_Application "${_pkgdata}/solid.gresource")
    else()
        # The QML files of the application and their qmldir (a singleton).
        file(GLOB _qml_files CONFIGURE_DEPENDS RELATIVE "${PROJECT_SOURCE_DIR}/src/qt/qml"
            "${PROJECT_SOURCE_DIR}/src/qt/qml/*.qml" "${PROJECT_SOURCE_DIR}/src/qt/qml/qmldir")
        list(TRANSFORM _qml_files PREPEND "${_pkgdata}/qml/")
        list(APPEND _expected_Application ${_qml_files})
    endif()
    list(APPEND _expected_Application
        "${_pkgdata}/default-settings.json"
        "${CMAKE_INSTALL_BINDIR}/solid"
        "${_share}/applications/${SOLID_APP_ID}.desktop"
        "${_share}/metainfo/${SOLID_APP_ID}.metainfo.xml"
        "${_share}/icons/hicolor/scalable/apps/${SOLID_APP_ID}.svg"
        "${_share}/icons/hicolor/symbolic/apps/${SOLID_APP_ID}-symbolic.svg")
    list(APPEND _expected_programs "${CMAKE_INSTALL_BINDIR}/solid")
    # One catalog per language of translations/LINGUAS, when msgfmt compiles it.
    if(SOLID_MSGFMT AND EXISTS "${PROJECT_SOURCE_DIR}/translations/LINGUAS")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
            "${PROJECT_SOURCE_DIR}/translations/LINGUAS")
        include("${PROJECT_SOURCE_DIR}/cmake/Linguas.cmake")
        solid_read_linguas(_languages "${PROJECT_SOURCE_DIR}/translations/LINGUAS")
        foreach(_language IN LISTS _languages)
            list(APPEND _expected_Application "${_share}/locale/${_language}/LC_MESSAGES/solid.mo")
        endforeach()
    endif()
endif()

# None of these may be installed: the private headers expose f3d types.
file(GLOB_RECURSE _private_headers CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/libsolid/src/*.hpp")
set(_private_header_names "")
foreach(_header IN LISTS _private_headers)
    cmake_path(GET _header FILENAME _name)
    list(APPEND _private_header_names "${_name}")
endforeach()

# -- Configuration of the test scripts ---------------------------------------------------------
set(_content "")
function(_solid_config_value name value)
    string(APPEND _content "set(${name} [==[${value}]==])\n")
    set(_content "${_content}" PARENT_SCOPE)
endfunction()

_solid_config_value(SOLID_SOURCE_DIR "${PROJECT_SOURCE_DIR}")
_solid_config_value(SOLID_BINARY_DIR "${CMAKE_BINARY_DIR}")
_solid_config_value(SOLID_CONFIG "$<CONFIG>")
_solid_config_value(SOLID_GENERATOR "${CMAKE_GENERATOR}")
_solid_config_value(SOLID_CXX_COMPILER "${CMAKE_CXX_COMPILER}")
_solid_config_value(SOLID_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
_solid_config_value(SOLID_FRONTEND "${SOLID_FRONTEND}")
_solid_config_value(SOLID_BUILD_PYTHON "${SOLID_BUILD_PYTHON}")
_solid_config_value(SOLID_APP_ID "${SOLID_APP_ID}")
_solid_config_value(SOLID_INSTALL_PYTHON "${SOLID_INSTALL_PYTHON}")
_solid_config_value(SOLID_BINDIR "${CMAKE_INSTALL_BINDIR}")
_solid_config_value(SOLID_DATAROOTDIR "${CMAKE_INSTALL_DATAROOTDIR}")
_solid_config_value(SOLID_PKGDATADIR "${SOLID_INSTALL_PKGDATADIR}")
_solid_config_value(SOLID_PKGLIBDIR "${SOLID_INSTALL_PKGLIBDIR}")
_solid_config_value(SOLID_QT_PLUGIN_DIR "${_qt_plugin_dir}")
_solid_config_value(SOLID_QT_PLUGIN_LIBRARY "${_qt_plugin_library}")
_solid_config_value(SOLID_DESKTOP_FILE_VALIDATE "${SOLID_DESKTOP_FILE_VALIDATE}")
_solid_config_value(SOLID_APPSTREAMCLI "${SOLID_APPSTREAMCLI}")
_solid_config_value(SOLID_MSGFMT "${SOLID_MSGFMT}")
_solid_config_value(SOLID_MSGUNFMT "${SOLID_MSGUNFMT}")
_solid_config_value(SOLID_WARNINGS_AS_ERRORS "${SOLID_WARNINGS_AS_ERRORS}")
_solid_config_value(SOLID_VERSION "${PROJECT_VERSION}")
_solid_config_value(SOLID_SOVERSION "${SOLID_SOVERSION}")
_solid_config_value(SOLID_CONFIGURED_PREFIX "${CMAKE_INSTALL_PREFIX}")
_solid_config_value(SOLID_USER_SCOPE "${SOLID_INSTALL_USER_SCOPE}")
_solid_config_value(SOLID_LIBDIR "${CMAKE_INSTALL_LIBDIR}")
_solid_config_value(SOLID_INCLUDEDIR "${CMAKE_INSTALL_INCLUDEDIR}")
_solid_config_value(SOLID_CMAKEDIR "${SOLID_INSTALL_CMAKEDIR}")
_solid_config_value(SOLID_PKGCONFIGDIR "${SOLID_INSTALL_PKGCONFIGDIR}")
_solid_config_value(SOLID_F3D_RUNPATH_DIR "${SOLID_F3D_RUNPATH_DIR}")
_solid_config_value(SOLID_COMPONENTS "Runtime;Development;Python;Application")
_solid_config_value(SOLID_EXPECTED_Runtime "${_expected_Runtime}")
_solid_config_value(SOLID_EXPECTED_Development "${_expected_Development}")
_solid_config_value(SOLID_EXPECTED_Python "${_expected_Python}")
_solid_config_value(SOLID_EXPECTED_Application "${_expected_Application}")
_solid_config_value(SOLID_EXPECTED_PROGRAMS "${_expected_programs}")
_solid_config_value(SOLID_PRIVATE_HEADERS "${_private_header_names}")
_solid_config_value(SOLID_PYTHONDIR "${SOLID_INSTALL_LIBSOLID_PYTHONDIR}")
_solid_config_value(SOLID_PYTHON_EXECUTABLE "${Python_EXECUTABLE}")
_solid_config_value(SOLID_PYTHON_IS_VENV "${_python_venv}")
# The interpreter of the install.import test: the build one for a tree built with a virtual
# environment (a development tree), else the test environment, which sees the system packages only.
if(_python_venv)
    _solid_config_value(SOLID_IMPORT_PYTHON "${Python_EXECUTABLE}")
else()
    _solid_config_value(SOLID_IMPORT_PYTHON "${SOLID_TEST_VENV_PYTHON}")
endif()
# The interpreter of tests that need the system packages (the toolkits) while no test runs the
# system interpreter: cmake/SolidTestVenv.cmake. Empty when it cannot be created.
_solid_config_value(SOLID_TEST_VENV_PYTHON "${SOLID_TEST_VENV_PYTHON}")
_solid_config_value(SOLID_READELF "${SOLID_READELF}")
_solid_config_value(SOLID_LDD "${SOLID_LDD}")
_solid_config_value(SOLID_PKG_CONFIG "${SOLID_PKG_CONFIG}")

set(_config_file "${CMAKE_CURRENT_BINARY_DIR}/install_test_config_$<CONFIG>.cmake")
file(GENERATE OUTPUT "${_config_file}" CONTENT "${_content}")

# -- Tests -------------------------------------------------------------------------------------
function(solid_add_install_test name script)
    add_test(NAME install.${name}
        COMMAND ${CMAKE_COMMAND} "-DSOLID_TEST_CONFIG=${_config_file}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/${script}")
    set_tests_properties(install.${name} PROPERTIES
        LABELS install
        RESOURCE_LOCK solid_install
        SKIP_REGULAR_EXPRESSION "SOLID_SKIP:"
        TIMEOUT 600)
endfunction()

solid_add_install_test(scope test_scope.cmake)
# The list of the installed files and its owner, with a fake root; installs nothing.
solid_add_install_test(manifest test_manifest.cmake)
# What makes a tree installable, with fake interpreters; installs nothing.
solid_add_install_test(python_check test_python_check.cmake)
# A tree built with a virtual environment is refused without the variable that the other tests set.
if(NOT SOLID_VENV_BUILD STREQUAL "")
    solid_add_install_test(venv_refused test_venv_refused.cmake)
endif()
# The refusal for the interpreter of the installed application has no way around it.
if(SOLID_BUILD_PYTHON AND NOT SOLID_INSTALL_PYTHON_PROBLEM STREQUAL "")
    message(WARNING
        "SOLID_INSTALL_PYTHON does not qualify, so this tree cannot be installed: the install "
        "tests that install are not registered")
    return()
endif()
solid_add_install_test(reserved test_reserved.cmake)
solid_add_install_test(local_default test_local_default.cmake)
solid_add_install_test(local test_local.cmake)
solid_add_install_test(system test_system.cmake)
solid_add_install_test(checks check_install.cmake)
# The escaping and the replacement of the files generated at install time; installs into DESTDIR
# with prefixes that hold special characters.
if(SOLID_BUILD_PYTHON AND SOLID_FRONTEND MATCHES "^(gtk|qt)$")
    if(NOT SOLID_TEST_VENV_PYTHON STREQUAL "")
        solid_add_install_test(generated test_generated.cmake)
    else()
        message(WARNING
            "There is no test virtual environment (${SOLID_TEST_VENV_PROBLEM}): "
            "install.generated is not registered.")
    endif()
endif()
# The rule that installs the translations, with a catalog of its own, so it does not depend on
# the languages that are shipped.
if(SOLID_MSGFMT)
    solid_add_install_test(translations test_translations.cmake)
else()
    message(STATUS "msgfmt not found: install.translations is not registered")
endif()
set_tests_properties(install.system PROPERTIES FIXTURES_SETUP solid_destdir_tree)
set_tests_properties(install.checks PROPERTIES FIXTURES_REQUIRED solid_destdir_tree)

# What runs against an installed tree. With a sanitized libsolid, a consumer would need the same
# sanitizer flags, and an unsanitized interpreter could not load the extension: not covered.
if(NOT CMAKE_CXX_FLAGS MATCHES "-fsanitize")
    set_tests_properties(install.local PROPERTIES FIXTURES_SETUP solid_local_tree)
    solid_add_install_test(consumer test_consumer.cmake)
    set_tests_properties(install.consumer PROPERTIES FIXTURES_REQUIRED solid_local_tree)
    # No test runs the system interpreter: only the one of a virtual environment, the build one for
    # a development tree and the test environment (which sees the system packages) otherwise.
    if(SOLID_BUILD_PYTHON AND (_python_venv OR NOT SOLID_TEST_VENV_PYTHON STREQUAL ""))
        solid_add_install_test(import test_import.cmake)
        set_tests_properties(install.import PROPERTIES FIXTURES_REQUIRED solid_local_tree)
        # What the installed application imports must come from the system, not from the test
        # environment: a missing package fails here, instead of a user's install.
        if(NOT SOLID_TEST_VENV_PYTHON STREQUAL "")
            solid_add_install_test(system_modules test_system_modules.cmake)
        endif()
        # The frontend runs in the test virtual environment, which sees the toolkits.
        if(SOLID_FRONTEND MATCHES "^(gtk|qt)$" AND NOT SOLID_TEST_VENV_PYTHON STREQUAL "")
            solid_add_install_test(frontend test_frontend.cmake)
            set_tests_properties(install.frontend PROPERTIES FIXTURES_REQUIRED solid_local_tree)
        elseif(SOLID_FRONTEND MATCHES "^(gtk|qt)$")
            message(WARNING
                "There is no test virtual environment (${SOLID_TEST_VENV_PROBLEM}): "
                "install.frontend is not registered.")
        endif()
    elseif(SOLID_BUILD_PYTHON)
        message(WARNING
            "There is no test virtual environment (${SOLID_TEST_VENV_PROBLEM}) and ${Python_EXECUTABLE} "
            "is not the interpreter of a virtual environment: install.import is not registered.")
    endif()
endif()
