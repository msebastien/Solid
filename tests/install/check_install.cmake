# Checks of the content of the tree that test_system.cmake installed into <build>/test-destdir.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/check_frontend.cmake")

solid_test_setup(checks)
set(_destdir "${SOLID_BINARY_DIR}/test-destdir")
string(REGEX REPLACE "^/+" "" _relative_prefix "${SOLID_CONFIGURED_PREFIX}")
set(_prefix "${_destdir}/${_relative_prefix}")

solid_expected_files(_files)
solid_check_files("${_prefix}" "${_files}")

# The files that name paths name the install, and the compiled ones (the resource bundle, the
# catalogs) hold no path of the source or the build tree either: the loop below reads the text.
solid_check_frontend("${_prefix}" "${SOLID_CONFIGURED_PREFIX}")
foreach(_directory IN ITEMS "${SOLID_SOURCE_DIR}" "${SOLID_BINARY_DIR}")
    solid_check_no_text("${_prefix}" "${_directory}")
endforeach()

foreach(_file IN LISTS _files)
    set(_path "${_prefix}/${_file}")
    cmake_path(GET _file FILENAME _name)

    # No test file and no private header.
    string(TOLOWER "${_file}" _lower)
    if(_lower MATCHES "(^|[/_.-])(test|tests|testing|gtest|gmock)([/_.-]|$)")
        message(FATAL_ERROR "a test file is installed: ${_file}")
    endif()
    if(_name IN_LIST SOLID_PRIVATE_HEADERS)
        message(FATAL_ERROR "a private header is installed: ${_file}")
    endif()

    if(IS_SYMLINK "${_path}")
        continue()
    endif()
    file(READ "${_path}" _magic LIMIT 4 HEX)
    if(NOT _magic STREQUAL "7f454c46")
        # No file but the ELF ones (Debug information names the sources) may refer to the
        # source or the build tree.
        file(READ "${_path}" _content)
        foreach(_directory IN ITEMS "${SOLID_SOURCE_DIR}" "${SOLID_BINARY_DIR}")
            string(FIND "${_content}" "${_directory}" _found)
            if(NOT _found EQUAL -1)
                message(FATAL_ERROR "${_file} refers to ${_directory}")
            endif()
        endforeach()
        # No f3d type leaks through the public headers.
        if(_file MATCHES "\\.hpp$")
            string(REGEX REPLACE "//[^\n]*" "" _code "${_content}")
            if(_code MATCHES "#[ \t]*include[ \t]*[<\"](f3d|internal)/" OR _code MATCHES "f3d::")
                message(FATAL_ERROR "${_file} exposes f3d or a private header")
            endif()
        endif()
        continue()
    endif()

    # ELF files: run paths relative to themselves (or the directory of libf3d), no dependency
    # named by path, and every dependency found.
    if(SOLID_READELF)
        execute_process(COMMAND ${CMAKE_COMMAND} -E env LC_ALL=C "${SOLID_READELF}" -d "${_path}"
            OUTPUT_VARIABLE _dynamic COMMAND_ERROR_IS_FATAL ANY)
        if(_dynamic MATCHES "\\(NEEDED\\)[^\n]*\\[[^]\n]*/")
            message(FATAL_ERROR "${_file} needs a library by its path:\n${_dynamic}")
        endif()
        string(REGEX MATCHALL "\\((RPATH|RUNPATH)\\)[^\n]*" _run_paths "${_dynamic}")
        foreach(_line IN LISTS _run_paths)
            string(REGEX REPLACE "^[^[]*\\[(.*)\\][ \t]*$" "\\1" _entries "${_line}")
            string(REPLACE ":" ";" _entries "${_entries}")
            foreach(_entry IN LISTS _entries)
                if(NOT _entry MATCHES "^\\$ORIGIN(/|$)"
                        AND NOT _entry STREQUAL SOLID_F3D_RUNPATH_DIR)
                    message(FATAL_ERROR "${_file} has the run path entry '${_entry}'")
                endif()
            endforeach()
        endforeach()
        # What loads libsolid by a run path relative to itself: the plugin has nothing else.
        if(_name STREQUAL SOLID_QT_PLUGIN_LIBRARY AND NOT _run_paths MATCHES "\\$ORIGIN/")
            message(FATAL_ERROR "${_file} has no run path relative to itself: ${_run_paths}")
        endif()
        message(STATUS "${_file}: run paths ${_run_paths}")
    else()
        message(STATUS "readelf not found: run paths of ${_file} not checked")
    endif()
    if(SOLID_LDD)
        solid_check_ldd("${_path}" "${_prefix}" _needs_solid)
        if((_name MATCHES "^_core\\." OR _name STREQUAL SOLID_QT_PLUGIN_LIBRARY)
                AND NOT _needs_solid)
            message(FATAL_ERROR "${_file} does not load libsolid")
        endif()
        message(STATUS "${_file}: every dependency is found")
    else()
        message(STATUS "ldd not found: dependencies of ${_file} not checked")
    endif()
endforeach()

# The CMake package exposes libsolid with its public dependencies only.
file(READ "${_prefix}/${SOLID_CMAKEDIR}/SolidTargets.cmake" _targets)
string(REGEX MATCHALL "INTERFACE_LINK_LIBRARIES \"[^\"]*\"" _links "${_targets}")
if(NOT _links STREQUAL "INTERFACE_LINK_LIBRARIES \"Threads::Threads\"")
    message(FATAL_ERROR "unexpected link interface of Solid::solid: ${_links}")
endif()
# No targets file names a private dependency, with one exception that CMake writes by itself in
# the file of each configuration, for a private shared library: the line below. Consumers need no
# f3d target for it (test_consumer.cmake never looks for f3d).
file(GLOB _target_files "${_prefix}/${SOLID_CMAKEDIR}/SolidTargets*.cmake")
foreach(_target_file IN LISTS _target_files)
    file(READ "${_target_file}" _targets)
    string(REGEX REPLACE "IMPORTED_LINK_DEPENDENT_LIBRARIES_[A-Z]+ \"f3d::libf3d\"" ""
        _targets "${_targets}")
    if(_targets MATCHES "f3d|solid_internal|OpenGL|X11")
        message(FATAL_ERROR "${_target_file} names a private dependency")
    endif()
endforeach()
message(STATUS "Solid::solid links Threads::Threads only")
