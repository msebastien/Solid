# Run by `cmake --install` after every other rule (see SolidInstallScope.cmake).
#
# Writes install_manifest_<scope>[_<component>].txt, the list of the installed files (without
# DESTDIR), so that installs of different scopes do not overwrite each other's list. It goes to
# $SOLID_INSTALL_MANIFEST_DIR when set, else to the build directory.
#
# Input: SOLID_INSTALL_SCOPE, SOLID_MANIFEST_DEFAULT_DIR, CMAKE_INSTALL_COMPONENT,
# CMAKE_INSTALL_MANIFEST_FILES.
cmake_policy(VERSION 3.28)

set(_solid_manifest "install_manifest_${SOLID_INSTALL_SCOPE}")
if(CMAKE_INSTALL_COMPONENT)
    # The same naming as CMake's own install_manifest_<component>.txt.
    if(CMAKE_INSTALL_COMPONENT MATCHES "^[a-zA-Z0-9_.+-]+$")
        string(APPEND _solid_manifest "_${CMAKE_INSTALL_COMPONENT}")
    else()
        string(MD5 _solid_component_hash "${CMAKE_INSTALL_COMPONENT}")
        string(APPEND _solid_manifest "_${_solid_component_hash}")
    endif()
endif()

set(_solid_manifest_dir "$ENV{SOLID_INSTALL_MANIFEST_DIR}")
if(_solid_manifest_dir STREQUAL "")
    set(_solid_manifest_dir "${SOLID_MANIFEST_DEFAULT_DIR}")
endif()
set(_solid_manifest "${_solid_manifest_dir}/${_solid_manifest}.txt")

list(JOIN CMAKE_INSTALL_MANIFEST_FILES "\n" _solid_manifest_content)
if(NOT _solid_manifest_content STREQUAL "")
    string(APPEND _solid_manifest_content "\n")
endif()
# Through a temporary file and a rename: this replaces a list left by another user (a previous
# sudo install), which could not be rewritten in place.
# A leftover, possibly a symlink, must not be followed.
file(REMOVE "${_solid_manifest}.tmp")
file(WRITE "${_solid_manifest}.tmp" "${_solid_manifest_content}")
# Readable by the user who removes the files with it, also after a sudo install under umask 077.
file(CHMOD "${_solid_manifest}.tmp" PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ)
file(RENAME "${_solid_manifest}.tmp" "${_solid_manifest}")

# Written by root (sudo), the list would belong to root in the directory of the user who built
# the tree. Deleting it only needs write access to that directory, which the user has, except in
# a sticky one (/tmp). Whoever owns the directory owns the list, so that it is theirs to keep or
# remove. A failure is only a warning: the installed files do not depend on it.
execute_process(COMMAND id -u OUTPUT_VARIABLE _solid_manifest_uid
    OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
if(_solid_manifest_uid STREQUAL "0")
    # --no-dereference: a link put in place of the list is given away, never what it points to.
    execute_process(COMMAND chown --no-dereference "--reference=${_solid_manifest_dir}"
            "${_solid_manifest}"
        RESULT_VARIABLE _solid_chown_result ERROR_VARIABLE _solid_chown_error
        ERROR_STRIP_TRAILING_WHITESPACE)
    if(NOT _solid_chown_result EQUAL 0)
        message(WARNING "Solid: the list of installed files ${_solid_manifest} stays owned by "
            "root (chown: ${_solid_chown_error}): remove it with sudo if needed")
    endif()
endif()
