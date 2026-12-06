# Where `cmake --install` writes, decided when it runs: configuring cannot know whether sudo will
# be used. The decision is in ApplyInstallScope.cmake, the manifests in WriteInstallManifest.cmake.
#
# - solid_install_scope() must be the first install rule of every directory that has some, so
#   that installing a single build subdirectory behaves like a full install. It first refuses a
#   build tree that cannot be installed (solid_write_install_check(), SolidInstallPython.cmake).
# - solid_install_directories() must come before the install rules that write into them.
# - solid_install_manifests() must come after every other install rule of the project.
#
# All do nothing for the wheel (SKBUILD).
include_guard(GLOBAL)

option(SOLID_INSTALL_USER_SCOPE
    "Without root, install under ~/.local when the prefix is /usr/local (OFF: keep it)" ON)

function(solid_install_scope)
    if(SKBUILD)
        return()
    endif()
    # The libsolid Python package can be outside every CMAKE_INSTALL_*DIR: guarded like them.
    set(_python_dir "")
    if(NOT "${SOLID_INSTALL_LIBSOLID_PYTHONDIR}" STREQUAL "")
        set(_python_dir "[==[${SOLID_INSTALL_LIBSOLID_PYTHONDIR}]==]")
    endif()
    set(_application OFF)
    if(SOLID_BUILD_PYTHON AND NOT SOLID_FRONTEND STREQUAL "none")
        set(_application ON)
    endif()
    # The install script cannot read the cache: the values are written into it. The check is
    # included from a file written at the end of the configuration, when they are all known.
    install(CODE "
include([==[${CMAKE_BINARY_DIR}/solid_install_check.cmake]==])
set(SOLID_USER_SCOPE [==[${SOLID_INSTALL_USER_SCOPE}]==])
set(SOLID_APPLICATION [==[${_application}]==])
set(SOLID_GUARDED_DIRS
    [==[${CMAKE_INSTALL_BINDIR}]==]
    [==[${CMAKE_INSTALL_LIBDIR}]==]
    [==[${CMAKE_INSTALL_INCLUDEDIR}]==]
    [==[${CMAKE_INSTALL_DATAROOTDIR}]==]
    [==[${CMAKE_INSTALL_DATADIR}]==]
    ${_python_dir})
include([==[${CMAKE_CURRENT_FUNCTION_LIST_DIR}/ApplyInstallScope.cmake]==])"
        ALL_COMPONENTS)
endfunction()

# solid_install_directories(<component> <directory>...)
#
# Declares the directories (prefix-relative or absolute) that the install rules of <component>
# write into: they are created with mode 755 whatever the umask is.
function(solid_install_directories component)
    if(SKBUILD)
        return()
    endif()
    set(_code "")
    foreach(_directory IN LISTS ARGN)
        string(APPEND _code "solid_make_install_directory([==[${_directory}]==])\n")
    endforeach()
    install(CODE "${_code}" COMPONENT ${component})
endfunction()

function(solid_install_manifests)
    if(SKBUILD)
        return()
    endif()
    # `cmake --install` rewrites these: creating them now, as the user who configures, keeps
    # them theirs after a later `sudo cmake --install`.
    foreach(_suffix IN ITEMS "" _Runtime _Development _Python _Application)
        set(_manifest "${CMAKE_BINARY_DIR}/install_manifest${_suffix}.txt")
        if(NOT EXISTS "${_manifest}")
            file(TOUCH "${_manifest}")
        endif()
    endforeach()
    install(CODE "
set(SOLID_MANIFEST_DEFAULT_DIR [==[${CMAKE_BINARY_DIR}]==])
include([==[${CMAKE_CURRENT_FUNCTION_LIST_DIR}/WriteInstallManifest.cmake]==])"
        ALL_COMPONENTS)
endfunction()
