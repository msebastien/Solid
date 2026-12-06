# cmake/WriteInstallManifest.cmake alone: the list of the installed files, and its owner. A fake
# `id` and a fake `chown` on PATH stand for root and for a normal user, and record what is asked of
# chown (nobody is made the owner of anything), so that the result does not depend on who runs the
# tests.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")

solid_test_setup(manifest)
set(_path "$ENV{PATH}")

# solid_manifest_case(<name> UID <uid> CHOWN_STATUS <status> EXPECT_CHOWN <ON|OFF> [EXPECT_WARNING])
function(solid_manifest_case name)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "EXPECT_WARNING" "UID;CHOWN_STATUS;EXPECT_CHOWN" "")
    set(_bin "${SOLID_SCRATCH}/${name}/bin")
    set(_dir "${SOLID_SCRATCH}/${name}/lists")
    set(_log "${SOLID_SCRATCH}/${name}/chown.log")
    file(MAKE_DIRECTORY "${_bin}" "${_dir}")
    file(WRITE "${_bin}/id" "#!/bin/sh\necho ${ARG_UID}\n")
    file(WRITE "${_bin}/chown" "#!/bin/sh\necho \"$@\" >> '${_log}'\nexit ${ARG_CHOWN_STATUS}\n")
    file(CHMOD "${_bin}/id" "${_bin}/chown" PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
    set(ENV{PATH} "${_bin}:${_path}")
    set(ENV{SOLID_INSTALL_MANIFEST_DIR} "${_dir}")
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -DSOLID_INSTALL_SCOPE=system -DCMAKE_INSTALL_COMPONENT=Runtime
            "-DCMAKE_INSTALL_MANIFEST_FILES=/p/a;/p/b"
            -P "${SOLID_SOURCE_DIR}/cmake/WriteInstallManifest.cmake"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
    string(REGEX REPLACE "[ \t\r\n]+" " " _output "${_output}")
    set(_manifest "${_dir}/install_manifest_system_Runtime.txt")
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR "${name}: status ${_result}: ${_output}")
    endif()
    file(READ "${_manifest}" _content)
    if(NOT _content STREQUAL "/p/a\n/p/b\n")
        message(FATAL_ERROR "${name}: the list holds '${_content}'")
    endif()
    if(EXISTS "${_manifest}.tmp")
        message(FATAL_ERROR "${name}: ${_manifest}.tmp was left behind")
    endif()
    set(_asked "")
    if(EXISTS "${_log}")
        file(READ "${_log}" _asked)
        string(STRIP "${_asked}" _asked)
    endif()
    if(ARG_EXPECT_CHOWN)
        if(NOT _asked STREQUAL "--no-dereference --reference=${_dir} ${_manifest}")
            message(FATAL_ERROR "${name}: chown was asked '${_asked}', expected the list to be "
                "given to the owner of ${_dir}")
        endif()
    elseif(NOT _asked STREQUAL "")
        message(FATAL_ERROR "${name}: chown must not run, was asked '${_asked}'")
    endif()
    if(ARG_EXPECT_WARNING AND NOT _output MATCHES "stays owned by root")
        message(FATAL_ERROR "${name}: expected a warning, got: ${_output}")
    endif()
    if(NOT ARG_EXPECT_WARNING AND _output MATCHES "stays owned by root")
        message(FATAL_ERROR "${name}: unexpected warning: ${_output}")
    endif()
    message(STATUS "ok: ${name}")
endfunction()

solid_manifest_case(root_gives_the_list_back UID 0 CHOWN_STATUS 0 EXPECT_CHOWN ON)
solid_manifest_case(user_does_not_chown UID 1000 CHOWN_STATUS 0 EXPECT_CHOWN OFF)
# The list is written either way: not being able to chown is a warning.
solid_manifest_case(root_chown_fails UID 0 CHOWN_STATUS 1 EXPECT_CHOWN ON EXPECT_WARNING)
