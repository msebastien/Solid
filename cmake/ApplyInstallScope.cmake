# Run by `cmake --install` before anything is copied (see SolidInstallScope.cmake). It decides
# where to install, and defines solid_make_install_directory() for the rules that follow.
#
# Input: CMAKE_INSTALL_PREFIX (configured, or --prefix), SOLID_USER_SCOPE, SOLID_APPLICATION (the
# application is installed), SOLID_GUARDED_DIRS
# (the CMAKE_INSTALL_*DIR values files are installed to), and the DESTDIR environment variable.
# Output: SOLID_INSTALL_SCOPE (destdir, system or local) and, without DESTDIR, the
# CMAKE_INSTALL_PREFIX that every later rule installs to, absolute and normalized.
#
# | DESTDIR set (packaging) | prefix unchanged                              |
# | root                    | prefix unchanged (default /usr/local)         |
# | anyone else             | /usr/local becomes ~/.local, others unchanged |

# Included by several directories of one install: decide once.
if(DEFINED SOLID_INSTALL_SCOPE)
    return()
endif()
cmake_policy(VERSION 3.28)

function(solid_normalize_install_path path out)
    # Repeated slashes are collapsed first: "//usr" must never be read as a network root name.
    string(REGEX REPLACE "//+" "/" path "${path}")
    cmake_path(NORMAL_PATH path)
    string(REGEX REPLACE "(.)/$" "\\1" path "${path}")
    set(${out} "${path}" PARENT_SCOPE)
endfunction()

# Creates <directory> (prefix-relative or absolute) below DESTDIR, with its missing parents, all
# with mode 755. CMake's own default directory permissions are subject to the umask: under 077
# a `sudo` install would create directories that other users cannot enter. Existing directories
# are left as they are.
function(solid_make_install_directory directory)
    # The added slash makes an empty prefix, which is how CMake passes "/", the root.
    cmake_path(ABSOLUTE_PATH directory BASE_DIRECTORY "${CMAKE_INSTALL_PREFIX}/")
    if(NOT "$ENV{DESTDIR}" STREQUAL "" AND NOT IS_ABSOLUTE "${directory}")
        # Appended to DESTDIR, it would name a directory beside it.
        message(FATAL_ERROR
            "Solid: the prefix '${CMAKE_INSTALL_PREFIX}' must be absolute with DESTDIR")
    endif()
    set(_path "$ENV{DESTDIR}${directory}")
    cmake_path(ABSOLUTE_PATH _path BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
    set(_missing "")
    while(NOT EXISTS "${_path}")
        list(PREPEND _missing "${_path}")
        cmake_path(GET _path PARENT_PATH _path)
    endwhile()
    foreach(_path IN LISTS _missing)
        file(MAKE_DIRECTORY "${_path}")
        file(CHMOD "${_path}" PERMISSIONS
            OWNER_READ OWNER_WRITE OWNER_EXECUTE
            GROUP_READ GROUP_EXECUTE
            WORLD_READ WORLD_EXECUTE)
    endforeach()
endfunction()

# The launcher of an installed application holds the prefix in a PYTHONPATH, where a ":" cannot be
# escaped. Refused here, before any file is copied, rather than half way through the install.
function(solid_check_prefix_colon prefix)
    if(SOLID_APPLICATION)
        string(FIND "${prefix}" ":" _colon)
        if(NOT _colon EQUAL -1)
            message(FATAL_ERROR
                "Solid: the prefix '${prefix}' holds a ':', which the launcher of the application "
                "cannot hold in its PYTHONPATH: choose another prefix. Nothing was installed.")
        endif()
    endif()
endfunction()

# DESTDIR first: it also wins under fakeroot.
if(NOT "$ENV{DESTDIR}" STREQUAL "")
    solid_normalize_install_path("$ENV{DESTDIR}" _solid_destdir)
    if(_solid_destdir STREQUAL "/")
        # Counts as unset. Removed, so that the rules write exactly where the checks look.
        unset(ENV{DESTDIR})
    else()
        set(SOLID_INSTALL_SCOPE destdir)
        solid_check_prefix_colon("${CMAKE_INSTALL_PREFIX}")
        return()
    endif()
endif()

execute_process(COMMAND id -u
    OUTPUT_VARIABLE _solid_uid
    OUTPUT_STRIP_TRAILING_WHITESPACE
    RESULT_VARIABLE _solid_id_result)
if(NOT _solid_id_result EQUAL 0 OR NOT _solid_uid MATCHES "^[0-9]+$")
    message(FATAL_ERROR "Solid: `id -u` failed, so the install scope cannot be decided")
endif()

# CMake strips the trailing slash of the prefix, so "/" arrives empty. A relative prefix is
# relative to the current directory, as for the install rules themselves.
set(_solid_prefix "${CMAKE_INSTALL_PREFIX}")
if(_solid_prefix STREQUAL "")
    set(_solid_prefix "/")
endif()
cmake_path(ABSOLUTE_PATH _solid_prefix BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
solid_normalize_install_path("${_solid_prefix}" _solid_prefix)

if(_solid_uid EQUAL 0)
    set(SOLID_INSTALL_SCOPE system)
else()
    set(SOLID_INSTALL_SCOPE local)
    # /usr/local is CMake's default: without root it means that no prefix was given. An explicit
    # `--prefix /usr/local` cannot be told apart from it.
    if(SOLID_USER_SCOPE AND _solid_prefix STREQUAL "/usr/local")
        if(NOT IS_ABSOLUTE "$ENV{HOME}")
            message(FATAL_ERROR
                "Solid: HOME is not set to an absolute path, so there is no ~/.local to install "
                "to: set HOME or pass --prefix")
        endif()
        solid_normalize_install_path("$ENV{HOME}/.local" _solid_prefix)
        message(STATUS
            "Solid: not root, and no prefix given (/usr/local, even through --prefix, counts as "
            "none): installing under ${_solid_prefix}")
    endif()
endif()

# The directories of the distribution's package manager (AGENTS.md section 7).
set(_solid_reserved "")
if(_solid_prefix STREQUAL "/" OR _solid_prefix STREQUAL "/usr")
    set(_solid_reserved "${_solid_prefix}")
endif()
foreach(_solid_dir IN LISTS SOLID_GUARDED_DIRS)
    cmake_path(ABSOLUTE_PATH _solid_dir BASE_DIRECTORY "${_solid_prefix}")
    solid_normalize_install_path("${_solid_dir}" _solid_dir)
    # The first match is reported: the prefix itself, else the first directory.
    if(_solid_reserved STREQUAL "" AND _solid_dir MATCHES
            "^(/bin|/sbin|/lib|/lib64|/etc|/usr/(bin|sbin|lib|lib64|share|include))(/|$)")
        set(_solid_reserved "${_solid_dir}")
    endif()
endforeach()
if(NOT _solid_reserved STREQUAL "")
    message(FATAL_ERROR
        "Solid: '${_solid_reserved}' is reserved for the distribution's package manager "
        "(AGENTS.md section 7, \"Installation\"): an application built by hand must not be "
        "installed there. Prefix received: '${CMAKE_INSTALL_PREFIX}'. Use the default prefix "
        "(~/.local, or /usr/local with sudo), or set DESTDIR when packaging.")
endif()

solid_check_prefix_colon("${_solid_prefix}")
set(CMAKE_INSTALL_PREFIX "${_solid_prefix}")
message(STATUS "Solid: ${SOLID_INSTALL_SCOPE} install, prefix ${CMAKE_INSTALL_PREFIX}")
