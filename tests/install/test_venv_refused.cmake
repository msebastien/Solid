# This tree is built with a virtual environment: without the variable that the other tests set,
# an install stops before anything is copied. DESTDIR keeps a wrongly accepted one in the scratch
# directory.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")

solid_test_setup(venv_refused)
set(_destdir "${SOLID_SCRATCH}/destdir")

# solid_check_refused(<value of SOLID_INSTALL_ALLOW_VENV_BUILD or ""> <build dir> <args>...)
function(solid_check_refused allow build_dir)
    if(allow STREQUAL "")
        unset(ENV{SOLID_INSTALL_ALLOW_VENV_BUILD})
    else()
        set(ENV{SOLID_INSTALL_ALLOW_VENV_BUILD} "${allow}")
    endif()
    set(ENV{DESTDIR} "${_destdir}")
    solid_try_install("${build_dir}" _result _output ${ARGN})
    if(_result EQUAL 0)
        message(FATAL_ERROR "the install of ${build_dir} (${ARGN}) was accepted")
    endif()
    if(NOT _output MATCHES "was built with a virtual environment .*with --fresh")
        message(FATAL_ERROR "the install of ${build_dir} (${ARGN}) failed for another reason")
    endif()
    if(_output MATCHES "-- (Installing|Up-to-date):" OR EXISTS "${_destdir}")
        message(FATAL_ERROR "the install of ${build_dir} (${ARGN}) failed after copying files")
    endif()
    solid_check_empty("${SOLID_MANIFEST_DIR}")
    message(STATUS "ok: ${build_dir} (${ARGN}) is refused")
endfunction()

solid_check_refused("" "${SOLID_BINARY_DIR}")
solid_check_refused(0 "${SOLID_BINARY_DIR}")
solid_check_refused("" "${SOLID_BINARY_DIR}" --component Runtime)
solid_check_refused("" "${SOLID_BINARY_DIR}" --component Python)
# A build subdirectory installs like the whole tree.
solid_check_refused("" "${SOLID_BINARY_DIR}/libsolid")
solid_check_refused("" "${SOLID_BINARY_DIR}/libsolid/python")
