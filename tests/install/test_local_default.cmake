# A non-root install with no prefix goes to ~/.local (HOME is faked). `--prefix /usr/local` is
# that case: CMake cannot tell it from the default.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/check_frontend.cmake")

solid_unsafe_without_destdir(_unsafe
    /usr/local /usr/local/bin /usr/local/lib /usr/local/include /usr/local/share)
if(NOT SOLID_USER_SCOPE)
    set(_unsafe "SOLID_INSTALL_USER_SCOPE is OFF")
endif()
if(_unsafe)
    message(STATUS "SOLID_SKIP: ${_unsafe}")
    return()
endif()

set(_home "${SOLID_BINARY_DIR}/test-home")
set(_prefix "${_home}/.local")

function(solid_check_local_default build_dir)
    solid_expected_files(_files ${ARGN})
    solid_test_setup(local_default "${_home}")
    solid_install("${build_dir}" --prefix /usr/local)
    if(NOT SOLID_INSTALL_OUTPUT MATCHES "no prefix given .*installing under ")
        message(FATAL_ERROR "the redirection to ~/.local was not announced")
    endif()
    solid_check_files("${_prefix}" "${_files}")
    # Nothing else in HOME, nothing in the configuration directory.
    file(GLOB _entries RELATIVE "${_home}" "${_home}/*")
    if(NOT _entries STREQUAL ".local")
        message(FATAL_ERROR "unexpected entries in HOME: ${_entries}")
    endif()
    solid_check_empty("$ENV{XDG_CONFIG_HOME}")
    solid_check_modes("${_prefix}" "${_prefix}")
    # The generated files name the prefix that was chosen when installing, ~/.local here, not the
    # configured /usr/local.
    if(NOT ARGN)
        solid_check_frontend("${_prefix}" "${_prefix}")
    endif()
    set(SOLID_MANIFEST_DIR "${SOLID_MANIFEST_DIR}" PARENT_SCOPE)
endfunction()

solid_check_local_default("${SOLID_BINARY_DIR}")
solid_expected_files(_all)
solid_check_manifest(install_manifest_local "${_prefix}" "${_all}")

# A build subdirectory installs to the same place as the whole tree.
solid_check_local_default("${SOLID_BINARY_DIR}/libsolid" Runtime Development)
