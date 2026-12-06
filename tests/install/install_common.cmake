# Helpers of the install tests. Each test is a `cmake -P` script, given as SOLID_TEST_CONFIG the
# configuration file written by tests/install/CMakeLists.txt.
cmake_minimum_required(VERSION 3.28)
include("${SOLID_TEST_CONFIG}")

# Removes a directory that must be strictly inside the build tree.
function(solid_remove directory)
    cmake_path(IS_PREFIX SOLID_BINARY_DIR "${directory}" NORMALIZE _inside)
    if(NOT _inside OR directory STREQUAL SOLID_BINARY_DIR)
        message(FATAL_ERROR "refusing to remove '${directory}': not inside the build tree")
    endif()
    file(REMOVE_RECURSE "${directory}")
endfunction()

# Prepares the environment of the test <case> and sets SOLID_SCRATCH (its own, emptied
# directory) and SOLID_MANIFEST_DIR. HOME is <scratch>/home, or the second argument. Everything
# an install or a consumer reads from the environment is faked or unset.
function(solid_test_setup case)
    set(_scratch "${SOLID_BINARY_DIR}/install-tests/${case}")
    solid_remove("${_scratch}")
    set(_home "${_scratch}/home")
    if(ARGC GREATER 1)
        set(_home "${ARGV1}")
        solid_remove("${_home}")
    endif()
    foreach(_variable IN ITEMS DESTDIR CMAKE_INSTALL_MODE CMAKE_PREFIX_PATH LD_LIBRARY_PATH
            PKG_CONFIG_PATH PKG_CONFIG_LIBDIR PKG_CONFIG_SYSROOT_DIR)
        unset(ENV{${_variable}})
    endforeach()
    set(ENV{HOME} "${_home}")
    set(ENV{XDG_CONFIG_HOME} "${_scratch}/xdg-config")
    set(ENV{XDG_DATA_HOME} "${_scratch}/xdg-data")
    set(ENV{XDG_STATE_HOME} "${_scratch}/xdg-state")
    set(ENV{XDG_CACHE_HOME} "${_scratch}/xdg-cache")
    set(ENV{XDG_RUNTIME_DIR} "${_scratch}/xdg-runtime")
    set(ENV{TMPDIR} "${_scratch}/tmp")
    set(ENV{SOLID_INSTALL_MANIFEST_DIR} "${_scratch}/manifests")
    # The trees under test are built with the development environment (cmake/CheckInstallPython.cmake).
    set(ENV{SOLID_INSTALL_ALLOW_VENV_BUILD} 1)
    file(MAKE_DIRECTORY "${_home}" "${_scratch}/xdg-config" "${_scratch}/xdg-data"
        "${_scratch}/xdg-state" "${_scratch}/xdg-cache" "${_scratch}/tmp"
        "${_scratch}/manifests")
    file(MAKE_DIRECTORY "${_scratch}/xdg-runtime")
    file(CHMOD "${_scratch}/xdg-runtime"
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
    set(SOLID_SCRATCH "${_scratch}" PARENT_SCOPE)
    set(SOLID_MANIFEST_DIR "${_scratch}/manifests" PARENT_SCOPE)
endfunction()

# Sets <out> to the reason why an install without DESTDIR must not be attempted here, else to "".
# Root could write to the directories that the tests expect to be refused or redirected, and so
# could a user who can write to any of <directories>.
function(solid_unsafe_without_destdir out)
    execute_process(COMMAND id -u OUTPUT_VARIABLE _uid OUTPUT_STRIP_TRAILING_WHITESPACE
        COMMAND_ERROR_IS_FATAL ANY)
    set(_reason "")
    if(_uid EQUAL 0)
        set(_reason "running as root")
    endif()
    foreach(_directory IN LISTS ARGN)
        execute_process(COMMAND test -w "${_directory}" RESULT_VARIABLE _result)
        if(_result EQUAL 0)
            set(_reason "${_directory} is writable by this user")
        endif()
    endforeach()
    set(${out} "${_reason}" PARENT_SCOPE)
endfunction()

# Runs `cmake --install <build_dir> <arguments>` under umask 077, the most restrictive case for
# the permissions. The output has its white space collapsed, since CMake wraps error messages.
function(solid_try_install build_dir out_result out_output)
    set(_config "")
    if(SOLID_CONFIG)
        set(_config --config "${SOLID_CONFIG}")
    endif()
    execute_process(
        COMMAND sh -c "umask 077 && exec \"$0\" \"$@\""
            "${CMAKE_COMMAND}" --install "${build_dir}" ${_config} ${ARGN}
        RESULT_VARIABLE _result
        OUTPUT_VARIABLE _output
        ERROR_VARIABLE _output)
    message("${_output}")
    string(REGEX REPLACE "[ \t\r\n]+" " " _output "${_output}")
    set(${out_result} "${_result}" PARENT_SCOPE)
    set(${out_output} "${_output}" PARENT_SCOPE)
endfunction()

# solid_try_install() that must succeed. Sets SOLID_INSTALL_OUTPUT.
function(solid_install build_dir)
    solid_try_install("${build_dir}" _result _output ${ARGN})
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR "install of ${build_dir} (${ARGN}) failed: ${_result}")
    endif()
    set(SOLID_INSTALL_OUTPUT "${_output}" PARENT_SCOPE)
endfunction()

# Sets <out> to the expected files of the given components (default: all of them).
function(solid_expected_files out)
    set(_components ${ARGN})
    if(NOT _components)
        set(_components ${SOLID_COMPONENTS})
    endif()
    set(_files "")
    foreach(_component IN LISTS _components)
        list(APPEND _files ${SOLID_EXPECTED_${_component}})
    endforeach()
    set(${out} "${_files}" PARENT_SCOPE)
endfunction()

# Fails unless the files (and links) below <root> are exactly <expected>, relative to it.
function(solid_check_files root expected)
    file(GLOB_RECURSE _found LIST_DIRECTORIES false RELATIVE "${root}" "${root}/*")
    set(_missing ${expected})
    set(_extra ${_found})
    if(_found)
        list(REMOVE_ITEM _missing ${_found})
    endif()
    if(expected)
        list(REMOVE_ITEM _extra ${expected})
    endif()
    if(_missing OR _extra)
        message(FATAL_ERROR
            "wrong files in ${root}\n  missing: ${_missing}\n  unexpected: ${_extra}")
    endif()
    list(LENGTH _found _count)
    message(STATUS "${root}: the ${_count} expected files")
endfunction()

# Fails unless every directory from <root> down is 755, programs are 755, shared libraries 755
# or 644 (distributions differ) and every other file 644. <prefix> is the install prefix, to
# which SOLID_EXPECTED_PROGRAMS is relative.
function(solid_check_modes root prefix)
    execute_process(COMMAND find "${root}" -printf "%y %m %p\\n"
        OUTPUT_VARIABLE _output OUTPUT_STRIP_TRAILING_WHITESPACE
        COMMAND_ERROR_IS_FATAL ANY)
    string(REPLACE "\n" ";" _entries "${_output}")
    set(_wrong "")
    foreach(_entry IN LISTS _entries)
        if(NOT _entry MATCHES "^(.) ([0-7]+) (.*)$")
            message(FATAL_ERROR "unexpected find output: ${_entry}")
        endif()
        set(_type "${CMAKE_MATCH_1}")
        set(_mode "${CMAKE_MATCH_2}")
        set(_path "${CMAKE_MATCH_3}")
        cmake_path(RELATIVE_PATH _path BASE_DIRECTORY "${prefix}" OUTPUT_VARIABLE _relative)
        if(_type STREQUAL "d")
            set(_allowed "^755$")
        elseif(_type STREQUAL "l")
            continue()
        elseif(_relative IN_LIST SOLID_EXPECTED_PROGRAMS)
            set(_allowed "^755$")
        elseif(_path MATCHES "\\.so(\\.[0-9]+)*$")
            set(_allowed "^(755|644)$")
        else()
            set(_allowed "^644$")
        endif()
        if(NOT _mode MATCHES "${_allowed}")
            list(APPEND _wrong "${_mode} ${_path}")
        endif()
    endforeach()
    if(_wrong)
        message(FATAL_ERROR "wrong permissions below ${root}: ${_wrong}")
    endif()
    list(LENGTH _entries _count)
    message(STATUS "${root}: permissions of ${_count} entries are right")
endfunction()

# Fails unless the manifest <name> lists exactly <files>, each below <prefix>.
function(solid_check_manifest name prefix files)
    set(_manifest "${SOLID_MANIFEST_DIR}/${name}.txt")
    if(NOT EXISTS "${_manifest}")
        file(GLOB _present RELATIVE "${SOLID_MANIFEST_DIR}" "${SOLID_MANIFEST_DIR}/*")
        message(FATAL_ERROR "${_manifest} was not written (present: ${_present})")
    endif()
    if(EXISTS "${_manifest}.tmp")
        message(FATAL_ERROR "${_manifest}.tmp was left behind")
    endif()
    file(STRINGS "${_manifest}" _listed)
    set(_expected ${files})
    list(TRANSFORM _expected PREPEND "${prefix}/")
    list(SORT _listed)
    list(SORT _expected)
    if(NOT _listed STREQUAL _expected)
        message(FATAL_ERROR "${_manifest} is wrong\n  listed: ${_listed}\n  expected: ${_expected}")
    endif()
    message(STATUS "${name}.txt lists the expected files")
endfunction()

# Fails if <directory> holds anything.
function(solid_check_empty directory)
    file(GLOB _entries "${directory}/*")
    if(_entries)
        message(FATAL_ERROR "${directory} must stay empty, but holds: ${_entries}")
    endif()
endfunction()

# Fails if `ldd <binary>` misses a library, or finds a libsolid that is not below <root>.
# Sets <out> to whether the binary needs libsolid.
function(solid_check_ldd binary root out)
    execute_process(COMMAND ${CMAKE_COMMAND} -E env --unset=LD_LIBRARY_PATH LC_ALL=C
            "${SOLID_LDD}" "${binary}"
        OUTPUT_VARIABLE _output COMMAND_ERROR_IS_FATAL ANY)
    if(_output MATCHES "not found")
        message(FATAL_ERROR "unresolved libraries of ${binary}:\n${_output}")
    endif()
    set(_needs_solid FALSE)
    if(_output MATCHES "libsolid\\.so[.0-9]* => ([^\n]+) \\(0x")
        set(_needs_solid TRUE)
        cmake_path(SET _resolved NORMALIZE "${CMAKE_MATCH_1}")
        cmake_path(IS_PREFIX root "${_resolved}" NORMALIZE _inside)
        if(NOT _inside)
            message(FATAL_ERROR "${binary} loads ${_resolved}, not the libsolid below ${root}")
        endif()
        message(STATUS "${binary} loads ${_resolved}")
    endif()
    set(${out} "${_needs_solid}" PARENT_SCOPE)
endfunction()
