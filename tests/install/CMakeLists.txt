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

# Optional: a check whose tool is missing is skipped.
find_program(SOLID_READELF readelf)
find_program(SOLID_LDD ldd)
find_program(SOLID_PKG_CONFIG NAMES pkg-config pkgconf)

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
set(_expected_Application "")
# Installed files that must be executable (mode 755). Shared libraries need not be listed.
set(_expected_programs "")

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
_solid_config_value(SOLID_WARNINGS_AS_ERRORS "${SOLID_WARNINGS_AS_ERRORS}")
_solid_config_value(SOLID_VERSION "${PROJECT_VERSION}")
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
solid_add_install_test(reserved test_reserved.cmake)
solid_add_install_test(local_default test_local_default.cmake)
solid_add_install_test(local test_local.cmake)
solid_add_install_test(system test_system.cmake)
solid_add_install_test(checks check_install.cmake)
set_tests_properties(install.system PROPERTIES FIXTURES_SETUP solid_destdir_tree)
set_tests_properties(install.checks PROPERTIES FIXTURES_REQUIRED solid_destdir_tree)

# A consumer of a sanitized libsolid would need the same sanitizer flags: not covered.
if(NOT CMAKE_CXX_FLAGS MATCHES "-fsanitize")
    solid_add_install_test(consumer test_consumer.cmake)
    set_tests_properties(install.local PROPERTIES FIXTURES_SETUP solid_local_tree)
    set_tests_properties(install.consumer PROPERTIES FIXTURES_REQUIRED solid_local_tree)
endif()
