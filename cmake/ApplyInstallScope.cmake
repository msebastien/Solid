# Run by `cmake --install` before anything is copied (see SolidInstallScope.cmake). It decides
# where to install, and defines solid_make_install_directory() for the rules that follow.
#
# Input: CMAKE_INSTALL_PREFIX (configured, or --prefix), SOLID_USER_SCOPE, SOLID_APPLICATION (the
# application is installed), SOLID_GUARDED_DIRS
# (the CMAKE_INSTALL_*DIR values files are installed to), SOLID_RUNPATH_DIRS (the directories
# outside of the prefix that the installed libraries load libf3d from), and the DESTDIR environment
# variable.
# Output: SOLID_INSTALL_SCOPE (destdir, system or local) and, without DESTDIR, the
# CMAKE_INSTALL_PREFIX that every later rule installs to, absolute and normalized.
#
# | DESTDIR set (packaging) | prefix unchanged                              |
# | root                    | prefix unchanged (default /usr/local), refused in a directory of a user |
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

# Sets <out> to <path> with every symbolic link resolved (absolute, normalized). The part that does
# not exist yet is appended to its closest existing parent, and a link that leads nowhere is
# followed to where the install would create files through it. A path relative to the current
# directory stays relative to it, as for the install rules.
function(solid_real_install_path path out)
    cmake_path(ABSOLUTE_PATH path BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
    set(_tail "")
    set(_hops 0)
    while(NOT EXISTS "${path}")
        cmake_path(GET path PARENT_PATH _parent)
        if(IS_SYMLINK "${path}")
            # A dangling link: the install would create its target.
            math(EXPR _hops "${_hops} + 1")
            if(_hops GREATER 40)
                break()
            endif()
            file(READ_SYMLINK "${path}" _target)
            cmake_path(ABSOLUTE_PATH _target BASE_DIRECTORY "${_parent}")
            set(path "${_target}")
        elseif(_parent STREQUAL "" OR _parent STREQUAL path)
            break()
        else()
            cmake_path(GET path FILENAME _name)
            set(_tail "/${_name}${_tail}")
            set(path "${_parent}")
        endif()
    endwhile()
    set(_real "${path}")
    if(EXISTS "${path}")
        file(REAL_PATH "${path}" _real)
    endif()
    solid_normalize_install_path("${_real}${_tail}" _resolved)
    set(${out} "${_resolved}" PARENT_SCOPE)
endfunction()

# Sets <out> to the numeric owner of <path>, or, when it does not exist yet, of its closest
# existing parent (what the install would create files in), and <out>_PATH to that directory.
# Symbolic links are followed: a prefix that points into a user's directory belongs to the user.
function(solid_path_owner path out)
    cmake_path(ABSOLUTE_PATH path BASE_DIRECTORY "/")
    while(NOT EXISTS "${path}")
        cmake_path(GET path PARENT_PATH _parent)
        if(_parent STREQUAL "" OR _parent STREQUAL path)
            break()
        endif()
        set(path "${_parent}")
    endwhile()
    execute_process(COMMAND stat -L -c "%u %a" "${path}"
        OUTPUT_VARIABLE _stat OUTPUT_STRIP_TRAILING_WHITESPACE
        RESULT_VARIABLE _result ERROR_QUIET)
    if(NOT _result EQUAL 0 OR NOT _stat MATCHES "^([0-9]+) ([0-7]+)$")
        message(FATAL_ERROR
            "Solid: `stat` failed on '${path}', so the owner of the install directory cannot be "
            "checked")
    endif()
    set(${out} "${CMAKE_MATCH_1}" PARENT_SCOPE)
    set(${out}_MODE "${CMAKE_MATCH_2}" PARENT_SCOPE)
    set(${out}_PATH "${path}" PARENT_SCOPE)
endfunction()

# Sets <out> to why <path> cannot be trusted to hold libraries that every user of a system-wide
# install loads, else to "". Every directory from it up to / must belong to root: the owner of
# one of them can rename the directory below it and put a library of their own in its place. A
# directory that anyone can write to is not trusted either, unless it is sticky (/tmp), where
# nobody can rename what another user owns. Group permissions are not judged: a group of
# administrators owns /usr/local on some distributions. Links are resolved first.
function(solid_untrusted_directory path out)
    solid_real_install_path("${path}" _real)
    set(_dir "${_real}")
    set(_problem "")
    while(_problem STREQUAL "")
        if(EXISTS "${_dir}")
            solid_path_owner("${_dir}" _owner)
            string(REGEX MATCH "([0-7])([0-7])([0-7])$" _unused "${_owner_MODE}")
            set(_other "${CMAKE_MATCH_3}")
            set(_sticky FALSE)
            if(_owner_MODE MATCHES "^[1357][0-7][0-7][0-7]$")
                set(_sticky TRUE)
            endif()
            if(NOT _owner EQUAL 0)
                set(_problem "'${_dir}' belongs to the user with id ${_owner}")
            elseif(_other MATCHES "^[2367]$" AND NOT _sticky)
                set(_problem "'${_dir}' can be written by anyone")
            endif()
        endif()
        if(_dir STREQUAL "/" OR _dir STREQUAL "")
            break()
        endif()
        cmake_path(GET _dir PARENT_PATH _parent)
        if(_parent STREQUAL _dir)
            break()
        endif()
        set(_dir "${_parent}")
    endwhile()
    set(${out} "${_problem}" PARENT_SCOPE)
endfunction()

# A ";" ends an element of a CMake list: it would split the paths that are checked below, and
# the symbolic-link check could be passed by a prefix that leads to a reserved directory.
function(solid_check_prefix_semicolon prefix)
    string(FIND "${prefix}" ";" _semicolon)
    if(NOT _semicolon EQUAL -1)
        message(FATAL_ERROR
            "Solid: the prefix '${prefix}' holds a ';', which CMake cannot handle in the "
            "list of the directories it checks: choose another prefix. Nothing was installed.")
    endif()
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
    solid_real_install_path("$ENV{DESTDIR}" _solid_destdir_real)
    if(_solid_destdir STREQUAL "/" OR _solid_destdir_real STREQUAL "/")
        # Counts as unset. Removed, so that the rules write exactly where the checks look.
        unset(ENV{DESTDIR})
    else()
        set(SOLID_INSTALL_SCOPE destdir)
        solid_check_prefix_semicolon("${CMAKE_INSTALL_PREFIX}")
        solid_check_prefix_colon("${CMAKE_INSTALL_PREFIX}")
        return()
    endif()
endif()

solid_check_prefix_semicolon("${CMAKE_INSTALL_PREFIX}")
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
# Not normalized: ".." after a symbolic link leaves the directory the link leads to, not the
# directory that holds the link. Only the real path (solid_real_install_path) is right for it.
string(REGEX REPLACE "//+" "/" _solid_prefix_raw "${_solid_prefix}")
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
        set(_solid_prefix_raw "${_solid_prefix}")
        message(STATUS
            "Solid: not root, and no prefix given (/usr/local, even through --prefix, counts as "
            "none): installing under ${_solid_prefix}")
    endif()
endif()

# The directories of the distribution's package manager (AGENTS.md section 7). A directory is
# reserved when it is, or when a symbolic link leads to, one of them: a prefix that is a link to
# /usr is /usr.
set(_solid_candidates "${_solid_prefix}")
set(_solid_candidates_raw "${_solid_prefix_raw}")
foreach(_solid_dir IN LISTS SOLID_GUARDED_DIRS)
    set(_solid_raw "${_solid_dir}")
    cmake_path(ABSOLUTE_PATH _solid_raw BASE_DIRECTORY "${_solid_prefix_raw}")
    list(APPEND _solid_candidates_raw "${_solid_raw}")
    cmake_path(ABSOLUTE_PATH _solid_dir BASE_DIRECTORY "${_solid_prefix}")
    solid_normalize_install_path("${_solid_dir}" _solid_dir)
    list(APPEND _solid_candidates "${_solid_dir}")
endforeach()
set(_solid_reserved "")
set(_solid_reserved_from "")
set(_solid_first TRUE)
foreach(_solid_dir _solid_raw IN ZIP_LISTS _solid_candidates _solid_candidates_raw)
    solid_real_install_path("${_solid_raw}" _solid_real)
    # The first match is reported: the prefix itself, else the first directory.
    foreach(_solid_form IN ITEMS "${_solid_dir}" "${_solid_real}")
        if(_solid_reserved STREQUAL "" AND (
                (_solid_first AND (_solid_form STREQUAL "/" OR _solid_form STREQUAL "/usr"))
                OR _solid_form MATCHES
                "^(/bin|/sbin|/lib|/lib64|/etc|/usr/(bin|sbin|lib|lib64|share|include))(/|$)"))
            set(_solid_reserved "${_solid_form}")
            if(NOT _solid_form STREQUAL _solid_dir)
                set(_solid_reserved_from "${_solid_dir}")
            endif()
        endif()
    endforeach()
    set(_solid_first FALSE)
endforeach()
if(NOT _solid_reserved STREQUAL "")
    if(_solid_reserved_from STREQUAL "")
        set(_solid_what "'${_solid_reserved}' is reserved")
    else()
        set(_solid_what
            "'${_solid_reserved_from}' leads to '${_solid_reserved}', which is reserved")
    endif()
    message(FATAL_ERROR
        "Solid: ${_solid_what} for the distribution's package manager "
        "(AGENTS.md section 7, \"Installation\"): an application built by hand must not be "
        "installed there. Prefix received: '${CMAKE_INSTALL_PREFIX}'. Use the default prefix "
        "(~/.local, or /usr/local with sudo), or set DESTDIR when packaging.")
endif()

# As root, nothing may be created in a directory of another user: the files would belong to root
# there, and the user could neither change nor remove them (`sudo cmake --install --prefix
# ~/.local`). The directories checked are the ones the install creates files in.
if(_solid_uid EQUAL 0 AND NOT "$ENV{SOLID_INSTALL_ALLOW_USER_OWNED_PREFIX}" STREQUAL "1")
    # The raw forms: the real directory of "link/.." is not the one that holds the link.
    set(_solid_checked ${_solid_candidates_raw})
    list(REMOVE_DUPLICATES _solid_checked)
    foreach(_solid_dir IN LISTS _solid_checked)
        solid_path_owner("${_solid_dir}" _solid_owner)
        if(NOT _solid_owner EQUAL 0)
            message(FATAL_ERROR
                "Solid: refusing to install as root into '${_solid_dir}': '${_solid_owner_PATH}' "
                "belongs to the user with id ${_solid_owner}, and the files would be created "
                "there as root, where that user could not change or remove them. Run the install "
                "without sudo (it installs under ~/.local by default), or choose a directory "
                "that belongs to root. Prefix received: '${CMAKE_INSTALL_PREFIX}'. Nothing was "
                "installed. To install here anyway, run it as `sudo "
                "SOLID_INSTALL_ALLOW_USER_OWNED_PREFIX=1 cmake --install ...` (sudo does not pass "
                "the variables of its caller).")
        endif()
    endforeach()
    # The installed libraries would load libf3d from a directory that a user can write to: that
    # user could plant a library there, which runs as whoever starts Solid, and the other users
    # may not be able to read it at all. A system-wide install needs libf3d in a directory of root.
    foreach(_solid_dir IN LISTS SOLID_RUNPATH_DIRS)
        solid_untrusted_directory("${_solid_dir}" _solid_problem)
        if(NOT _solid_problem STREQUAL "")
            message(FATAL_ERROR
                "Solid: refusing to install as root: the installed libraries load libf3d, or its "
                "plugins, from '${_solid_dir}', and ${_solid_problem}. Whoever owns or can write "
                "that directory could replace the libraries there, which would then run as every "
                "user of Solid, and the other users may not be able to read them. Install libf3d "
                "in a directory of root (for example under /usr/local, with every directory above "
                "it owned by root) and configure this tree again, or install Solid without sudo. "
                "Nothing was installed. To install anyway, run it as `sudo "
                "SOLID_INSTALL_ALLOW_USER_OWNED_PREFIX=1 cmake --install ...`.")
        endif()
    endforeach()
endif()

solid_check_prefix_colon("${_solid_prefix}")
set(CMAKE_INSTALL_PREFIX "${_solid_prefix}")
message(STATUS "Solid: ${SOLID_INSTALL_SCOPE} install, prefix ${CMAKE_INSTALL_PREFIX}")
