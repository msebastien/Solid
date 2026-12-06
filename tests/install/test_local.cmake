# A non-root install with a prefix. The tree it leaves, <build>/test-install, is the one the
# consumer test builds against.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/check_frontend.cmake")

set(_prefix "${SOLID_BINARY_DIR}/test-install")
solid_remove("${_prefix}")

solid_unsafe_without_destdir(_unsafe)
if(_unsafe)
    message(STATUS "SOLID_SKIP: ${_unsafe}")
    return()
endif()
solid_test_setup(local)

solid_install("${SOLID_BINARY_DIR}" --prefix "${_prefix}")
solid_expected_files(_files)
solid_check_files("${_prefix}" "${_files}")
solid_check_modes("${_prefix}" "${_prefix}")
solid_check_manifest(install_manifest_local "${_prefix}" "${_files}")
solid_check_frontend("${_prefix}" "${_prefix}")
solid_check_empty("$ENV{HOME}")
solid_check_empty("$ENV{XDG_CONFIG_HOME}")

# A second install over the first one succeeds and lists the same files.
solid_install("${SOLID_BINARY_DIR}" --prefix "${_prefix}")
solid_check_files("${_prefix}" "${_files}")
solid_check_manifest(install_manifest_local "${_prefix}" "${_files}")
