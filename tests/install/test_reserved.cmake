# Without DESTDIR, an install to the directories of the package manager stops before anything is
# copied.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")

solid_unsafe_without_destdir(_unsafe / /usr /usr/bin /usr/lib /usr/include /usr/share)
if(_unsafe)
    message(STATUS "SOLID_SKIP: ${_unsafe}")
    return()
endif()
solid_test_setup(reserved)

function(solid_check_refused build_dir prefix)
    solid_try_install("${build_dir}" _result _output --prefix "${prefix}")
    if(_result EQUAL 0)
        message(FATAL_ERROR "--prefix ${prefix} was accepted")
    endif()
    if(NOT _output MATCHES "is reserved for the distribution's package manager \\(AGENTS\\.md")
        message(FATAL_ERROR "--prefix ${prefix} failed for another reason")
    endif()
    if(_output MATCHES "-- (Installing|Up-to-date):")
        message(FATAL_ERROR "--prefix ${prefix} failed after copying files")
    endif()
    solid_check_empty("${SOLID_MANIFEST_DIR}")
    message(STATUS "ok: --prefix ${prefix} is refused for ${build_dir}")
endfunction()

foreach(_prefix IN ITEMS / /usr //usr /usr/local/..)
    solid_check_refused("${SOLID_BINARY_DIR}" "${_prefix}")
endforeach()
# A build subdirectory installs like the whole tree.
solid_check_refused("${SOLID_BINARY_DIR}/libsolid" /usr)
