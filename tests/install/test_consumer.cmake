# A separate project builds and runs against the install in <build>/test-install (made by
# test_local.cmake), through find_package(Solid) and through pkg-config.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")

solid_unsafe_without_destdir(_unsafe)
if(_unsafe)
    message(STATUS "SOLID_SKIP: no install to use, ${_unsafe}")
    return()
endif()
solid_test_setup(consumer)
set(_prefix "${SOLID_BINARY_DIR}/test-install")
set(_source "${CMAKE_CURRENT_LIST_DIR}/consumer")
set(_build "${SOLID_SCRATCH}/build")
if(NOT EXISTS "${_prefix}/${SOLID_CMAKEDIR}/SolidConfig.cmake")
    message(FATAL_ERROR "${_prefix} holds no install: run the test install.local first")
endif()

function(solid_run)
    execute_process(COMMAND ${ARGN} COMMAND_ECHO STDOUT COMMAND_ERROR_IS_FATAL ANY)
endfunction()

# find_package(Solid)
solid_run("${CMAKE_COMMAND}" -S "${_source}" -B "${_build}" -G "${SOLID_GENERATOR}"
    "-DCMAKE_CXX_COMPILER=${SOLID_CXX_COMPILER}"
    "-DCMAKE_CXX_FLAGS=${SOLID_CXX_FLAGS}"
    "-DCMAKE_BUILD_TYPE=${SOLID_CONFIG}"
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
    "-DCMAKE_PREFIX_PATH=${_prefix}"
    "-DSOLID_PREFIX=${_prefix}"
    "-DSOLID_INCLUDEDIR=${SOLID_INCLUDEDIR}"
    "-DSOLID_WARNINGS_AS_ERRORS=${SOLID_WARNINGS_AS_ERRORS}"
    "-DSOLID_VERSION=${SOLID_VERSION}"
    "-DSOLID_SOVERSION=${SOLID_SOVERSION}")
solid_run("${CMAKE_COMMAND}" --build "${_build}")
solid_run("${_build}/solid_consumer")
if(SOLID_LDD)
    solid_check_ldd("${_build}/solid_consumer" "${_prefix}" _needs_solid)
    if(NOT _needs_solid)
        message(FATAL_ERROR "the consumer does not load libsolid")
    endif()
endif()

# pkg-config
if(NOT SOLID_PKG_CONFIG)
    message(STATUS "pkg-config not found: solid.pc not checked")
    return()
endif()
# Only the installed solid.pc can be found.
set(ENV{PKG_CONFIG_LIBDIR} "${_prefix}/${SOLID_PKGCONFIGDIR}")
function(solid_pkg_config out)
    execute_process(COMMAND "${SOLID_PKG_CONFIG}" ${ARGN} solid
        OUTPUT_VARIABLE _output OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
    set(${out} "${_output}" PARENT_SCOPE)
endfunction()

solid_pkg_config(_version --modversion)
if(NOT _version STREQUAL SOLID_VERSION)
    message(FATAL_ERROR "solid.pc reports version ${_version}, not ${SOLID_VERSION}")
endif()
solid_pkg_config(_libdir --variable=libdir)
cmake_path(SET _libdir NORMALIZE "${_libdir}")
if(NOT _libdir STREQUAL "${_prefix}/${SOLID_LIBDIR}")
    message(FATAL_ERROR "solid.pc points at ${_libdir}, not at the install")
endif()
solid_pkg_config(_flags --cflags --libs)
separate_arguments(_flags UNIX_COMMAND "${_flags}")
separate_arguments(_cxx_flags UNIX_COMMAND "${SOLID_CXX_FLAGS}")
set(_program "${SOLID_SCRATCH}/solid_consumer_pkgconfig")
# The project's warnings, errors only if they are for libsolid itself: unlike through the imported
# target, the installed headers are not system headers here.
set(_werror "")
if(SOLID_WARNINGS_AS_ERRORS)
    set(_werror -Werror)
endif()
solid_run("${SOLID_CXX_COMPILER}" ${_cxx_flags} -std=c++23
    -Wall -Wextra -Wpedantic -Wshadow -Wconversion ${_werror}
    "${_source}/main.cpp" "${_build}/all_headers.cpp" ${_flags}
    "-Wl,-rpath,${_libdir}" -o "${_program}")
solid_run("${_program}")
if(SOLID_LDD)
    solid_check_ldd("${_program}" "${_prefix}" _needs_solid)
    if(NOT _needs_solid)
        message(FATAL_ERROR "the pkg-config consumer does not load libsolid")
    endif()
endif()
