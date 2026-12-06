# The decision of cmake/ApplyInstallScope.cmake for each kind of user, prefix and environment.
# Nothing is installed. A fake `id` on PATH stands for root and for a normal user, so that the
# result does not depend on who runs the tests.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")

solid_test_setup(scope)
# The root cases rely on the usual owner of these two: a host where a user owns them cannot run
# them (nor install system-wide without the override).
foreach(_dir IN ITEMS /usr/local /opt)
    if(EXISTS "${_dir}")
        execute_process(COMMAND stat -c %u "${_dir}" OUTPUT_VARIABLE _owner
            OUTPUT_STRIP_TRAILING_WHITESPACE RESULT_VARIABLE _status ERROR_QUIET)
        if(NOT _status EQUAL 0 OR NOT _owner STREQUAL "0")
            message(STATUS "SOLID_SKIP: ${_dir} does not belong to root on this host")
            return()
        endif()
    endif()
endforeach()
set(_path "$ENV{PATH}")
execute_process(COMMAND id -u OUTPUT_VARIABLE _real_uid OUTPUT_STRIP_TRAILING_WHITESPACE)
foreach(_uid IN ITEMS 0 1000)
    file(WRITE "${SOLID_SCRATCH}/uid${_uid}/id" "#!/bin/sh\necho ${_uid}\n")
    file(CHMOD "${SOLID_SCRATCH}/uid${_uid}/id"
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
endforeach()
# A fake `stat` for root: the directories named "rootlib" belong to root, whatever their parents are
# (nobody may be made the owner of anything for real). The others are the real ones.
find_program(_real_stat stat REQUIRED)
file(WRITE "${SOLID_SCRATCH}/uid0/stat" "#!/bin/sh
for last; do :; done
case \"$last\" in */rootlib) echo '0 755'; exit 0 ;; esac
exec '${_real_stat}' \"$@\"
")
file(CHMOD "${SOLID_SCRATCH}/uid0/stat" PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
set(_home "$ENV{HOME}")
set(_default_dirs "bin;lib;include;share;share")

# solid_case(<description> UID <uid> [PREFIX <prefix>] [DESTDIR <dir>] [HOME <dir>|NOHOME] [APPLICATION]
#            [ALLOW_USER_OWNED] [USER_SCOPE <ON|OFF>] [DIRS <dir>...] [RUNPATH <dir>] EXPECT <regex>|FAIL <regex>)
# Without PREFIX the prefix is empty, as CMake passes "/".
function(solid_case description)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "NOHOME;APPLICATION;ALLOW_USER_OWNED" "UID;PREFIX;DESTDIR;HOME;USER_SCOPE;EXPECT;FAIL"
        "DIRS;RUNPATH")
    if(NOT DEFINED ARG_USER_SCOPE)
        set(ARG_USER_SCOPE ON)
    endif()
    if(NOT ARG_DIRS)
        set(ARG_DIRS "${_default_dirs}")
    endif()
    set(ENV{PATH} "${SOLID_SCRATCH}/uid${ARG_UID}:${_path}")
    unset(ENV{DESTDIR})
    if(DEFINED ARG_DESTDIR)
        set(ENV{DESTDIR} "${ARG_DESTDIR}")
    endif()
    unset(ENV{SOLID_INSTALL_ALLOW_USER_OWNED_PREFIX})
    if(ARG_ALLOW_USER_OWNED)
        set(ENV{SOLID_INSTALL_ALLOW_USER_OWNED_PREFIX} 1)
    endif()
    set(ENV{HOME} "${_home}")
    if(DEFINED ARG_HOME)
        set(ENV{HOME} "${ARG_HOME}")
    elseif(ARG_NOHOME)
        unset(ENV{HOME})
    endif()
    execute_process(
        COMMAND "${CMAKE_COMMAND}"
            "-DSOLID_APPLY_SCRIPT=${SOLID_SOURCE_DIR}/cmake/ApplyInstallScope.cmake"
            "-DSOLID_USER_SCOPE=${ARG_USER_SCOPE}"
            "-DSOLID_APPLICATION=${ARG_APPLICATION}"
            "-DSOLID_GUARDED_DIRS=${ARG_DIRS}"
            "-DSOLID_RUNPATH_DIRS=${ARG_RUNPATH}"
            "-DCMAKE_INSTALL_PREFIX=${ARG_PREFIX}"
            -P "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/apply_scope.cmake"
        WORKING_DIRECTORY "${SOLID_SCRATCH}"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
    string(REGEX REPLACE "[ \t\r\n]+" " " _output "${_output}")
    if(DEFINED ARG_FAIL)
        if(_result EQUAL 0 OR NOT _output MATCHES "${ARG_FAIL}")
            message(FATAL_ERROR "${description}: expected a failure matching '${ARG_FAIL}', got "
                "status ${_result}: ${_output}")
        endif()
    elseif(NOT _result EQUAL 0 OR NOT _output MATCHES "${ARG_EXPECT}")
        message(FATAL_ERROR "${description}: expected '${ARG_EXPECT}', got status ${_result}: "
            "${_output}")
    endif()
    message(STATUS "ok: ${description}")
endfunction()

solid_case("user, /usr/local becomes ~/.local" UID 1000 PREFIX /usr/local
    EXPECT "RESULT scope=local prefix=${_home}/\\.local destdir= END")
solid_case("user, /usr/local/ with extra slashes too" UID 1000 PREFIX //usr/local/
    EXPECT "scope=local prefix=${_home}/\\.local ")
solid_case("user, another prefix is kept" UID 1000 PREFIX /opt/solid
    EXPECT "scope=local prefix=/opt/solid ")
solid_case("user, a relative prefix is relative to the current directory" UID 1000 PREFIX some/dir
    EXPECT "scope=local prefix=${SOLID_SCRATCH}/some/dir ")
solid_case("user without user scope keeps /usr/local" UID 1000 PREFIX /usr/local USER_SCOPE OFF
    EXPECT "scope=local prefix=/usr/local ")
solid_case("user without HOME" UID 1000 PREFIX /usr/local NOHOME FAIL "HOME is not set")
solid_case("user with a relative HOME" UID 1000 PREFIX /usr/local HOME home
    FAIL "HOME is not set")
solid_case("user without HOME, with a prefix" UID 1000 PREFIX /opt/solid NOHOME
    EXPECT "scope=local prefix=/opt/solid ")
solid_case("root, /usr/local is kept" UID 0 PREFIX /usr/local
    EXPECT "scope=system prefix=/usr/local ")
solid_case("root, another prefix is kept" UID 0 PREFIX /opt/solid
    EXPECT "scope=system prefix=/opt/solid ")
solid_case("root, /usr is reserved and named" UID 0 PREFIX /usr FAIL "'/usr' is reserved")
solid_case("user, / is reserved (CMake passes it empty)" UID 1000 FAIL "reserved")
solid_case("user, /bin/.. is reserved" UID 1000 PREFIX /bin/.. FAIL "reserved")
solid_case("DESTDIR keeps the prefix" UID 1000 PREFIX /usr/local DESTDIR /some/stage
    EXPECT "scope=destdir prefix=/usr/local destdir=/some/stage END")
solid_case("DESTDIR allows /usr, also as root" UID 0 PREFIX /usr DESTDIR /some/stage
    EXPECT "scope=destdir prefix=/usr ")
foreach(_destdir IN ITEMS / // /./ /home/..)
    solid_case("DESTDIR=${_destdir} counts as unset" UID 1000 PREFIX /usr DESTDIR "${_destdir}"
        FAIL "reserved")
    solid_case("DESTDIR=${_destdir} is removed" UID 1000 PREFIX /opt/solid DESTDIR "${_destdir}"
        EXPECT "scope=local prefix=/opt/solid destdir= END")
endforeach()
# CMAKE_INSTALL_*DIR may be absolute.
foreach(_dir IN ITEMS /bin /sbin /lib /lib64 /lib/x /etc /etc/solid /usr/bin /usr/sbin /usr/lib
        /usr/lib64/x /usr/share /usr/include //usr//lib)
    solid_case("a directory below ${_dir} is reserved" UID 0 PREFIX /usr/local
        DIRS bin "${_dir}" include FAIL "reserved")
endforeach()
solid_case("a relative directory that leaves the prefix for /etc" UID 0 PREFIX /opt/solid
    DIRS ../../etc FAIL "reserved")
solid_case("absolute directories elsewhere are accepted" UID 0 PREFIX /usr/local
    DIRS /opt/bin /usr/local/lib /libexec /usr/lib32x EXPECT "scope=system prefix=/usr/local ")
# The launcher cannot hold a ":" of the prefix: refused first, only when an application is installed.
solid_case("a ':' in the prefix is refused for the application" UID 1000 PREFIX /opt/a:b APPLICATION
    FAIL "holds a ':'.*Nothing was installed")
solid_case("a ':' in a prefix with DESTDIR is refused too" UID 1000 PREFIX /opt/a:b APPLICATION
    DESTDIR /some/stage FAIL "holds a ':'")
solid_case("a ':' in the prefix is fine for the library alone" UID 1000 PREFIX /opt/a:b
    EXPECT "scope=local prefix=/opt/a:b ")

# As root, files must not be created in the directory of a user. The scratch directory belongs to
# whoever runs the tests, which stands for that user (the cases are skipped when it is root).
if(_real_uid EQUAL 0)
    message(STATUS "SOLID: the tests run as root, so the directories of a user cannot be made: "
        "the cases of a root install into them are not run")
else()
    file(MAKE_DIRECTORY "${SOLID_SCRATCH}/userdir/.local")
    file(CREATE_LINK "${SOLID_SCRATCH}/userdir" "${SOLID_SCRATCH}/userlink" SYMBOLIC)
    solid_case("root refuses a prefix in the directory of a user" UID 0
        PREFIX "${SOLID_SCRATCH}/userdir/.local"
        FAIL "refusing to install as root into '${SOLID_SCRATCH}/userdir/.local'.*Nothing was installed")
    solid_case("root refuses a prefix that does not exist yet below one" UID 0
        PREFIX "${SOLID_SCRATCH}/userdir/new/a/b" FAIL "refusing to install as root")
    solid_case("root refuses a prefix that is a link into one" UID 0
        PREFIX "${SOLID_SCRATCH}/userlink/.local" FAIL "refusing to install as root")
    solid_case("root refuses a library directory in one, with a prefix of root" UID 0
        PREFIX /usr/local DIRS bin "${SOLID_SCRATCH}/userdir/lib" include
        FAIL "refusing to install as root into '${SOLID_SCRATCH}/userdir/lib'")
    file(MAKE_DIRECTORY "${SOLID_SCRATCH}/userdir/f3d/lib")
    solid_case("root refuses libf3d in the directory of a user (the run path)" UID 0
        PREFIX /usr/local RUNPATH "${SOLID_SCRATCH}/userdir/f3d/lib"
        FAIL "refusing to install as root: .*load libf3d, or its plugins, from '${SOLID_SCRATCH}/userdir/f3d/lib', and '${SOLID_SCRATCH}/userdir/f3d/lib' belongs to the user.*Nothing was installed")
    # Only the last directory belongs to root: the owner of a directory above it can rename it.
    file(MAKE_DIRECTORY "${SOLID_SCRATCH}/userdir/f3d/rootlib")
    solid_case("root refuses libf3d in a directory of root below one of a user" UID 0
        PREFIX /usr/local RUNPATH "${SOLID_SCRATCH}/userdir/f3d/rootlib"
        FAIL "from '${SOLID_SCRATCH}/userdir/f3d/rootlib', and '${SOLID_SCRATCH}/userdir/f3d' belongs to the user")
    solid_case("the message names how to pass the override through sudo" UID 0 PREFIX /usr/local
        RUNPATH "${SOLID_SCRATCH}/userdir/f3d/rootlib"
        FAIL "sudo SOLID_INSTALL_ALLOW_USER_OWNED_PREFIX=1 cmake --install")
    solid_case("root may be told that it is meant, for a directory below one of a user" UID 0
        PREFIX /usr/local RUNPATH "${SOLID_SCRATCH}/userdir/f3d/rootlib" ALLOW_USER_OWNED
        EXPECT "scope=system ")
    solid_case("root accepts libf3d in a directory of root" UID 0 PREFIX /usr/local RUNPATH /opt/f3d/lib
        EXPECT "scope=system prefix=/usr/local ")
    solid_case("root may be told that libf3d of a user is meant" UID 0 PREFIX /usr/local
        RUNPATH "${SOLID_SCRATCH}/userdir/f3d/lib" ALLOW_USER_OWNED EXPECT "scope=system ")
    solid_case("a user installs with libf3d in their own directory" UID 1000
        PREFIX "${SOLID_SCRATCH}/userdir/.local" RUNPATH "${SOLID_SCRATCH}/userdir/f3d/lib" EXPECT "scope=local ")
    solid_case("root with DESTDIR is not checked for libf3d (packaging)" UID 0 PREFIX /usr/local
        DESTDIR /some/stage RUNPATH "${SOLID_SCRATCH}/userdir/f3d/lib" EXPECT "scope=destdir ")
    solid_case("root may be told that it is meant" UID 0 PREFIX "${SOLID_SCRATCH}/userdir/.local"
        ALLOW_USER_OWNED EXPECT "scope=system prefix=${SOLID_SCRATCH}/userdir/\\.local ")
    solid_case("root with DESTDIR may write below a user's directory (packaging)" UID 0
        PREFIX /usr/local DESTDIR "${SOLID_SCRATCH}/userdir" EXPECT "scope=destdir ")
    solid_case("a user may install in their own directory" UID 1000
        PREFIX "${SOLID_SCRATCH}/userdir/.local"
        EXPECT "scope=local prefix=${SOLID_SCRATCH}/userdir/\\.local ")
endif()

# Symbolic links are followed: a prefix that is a link to a reserved directory is that directory.
# The links are made in the scratch directory, and point at directories of the system that exist
# everywhere (nothing is written there: the decision alone is run).
set(_links "${SOLID_SCRATCH}/links")
file(MAKE_DIRECTORY "${_links}")
foreach(_pair IN ITEMS "usr=/usr" "etc=/etc" "usrlib=/usr/lib" "root=/" "dangling=/usr/share/solid-test-none")
    string(REGEX MATCH "^([^=]+)=(.*)$" _unused "${_pair}")
    file(CREATE_LINK "${CMAKE_MATCH_2}" "${_links}/${CMAKE_MATCH_1}" SYMBOLIC)
endforeach()
solid_case("a prefix that is a link to /usr is reserved" UID 1000 PREFIX "${_links}/usr"
    FAIL "'${_links}/usr' leads to '/usr', which is reserved")
solid_case("a prefix that is a link to /etc is reserved" UID 0 PREFIX "${_links}/etc"
    FAIL "leads to '/etc', which is reserved")
solid_case("a prefix below a link to /usr/lib is reserved" UID 1000 PREFIX "${_links}/usrlib/solid/x"
    FAIL "leads to '/usr/lib/solid/x', which is reserved")
solid_case("a link that does not lead anywhere is followed" UID 1000 PREFIX "${_links}/dangling"
    FAIL "leads to '/usr/share/solid-test-none', which is reserved")
solid_case("a link followed by .. is resolved first" UID 1000 PREFIX "${_links}/usrlib/.."
    FAIL "leads to '/usr', which is reserved")
solid_case("a directory below a link to /usr/lib is reserved" UID 0 PREFIX /usr/local
    DIRS bin "${_links}/usrlib" include FAIL "leads to '/usr/lib', which is reserved")
solid_case("a prefix below a link to /usr, but outside of its reserved directories, is accepted"
    UID 0 PREFIX "${_links}/usr/local" EXPECT "scope=system prefix=${_links}/usr/local ")
solid_case("a DESTDIR that is a link to / counts as unset" UID 1000 PREFIX /usr DESTDIR "${_links}/root"
    FAIL "'/usr' is reserved")
solid_case("a DESTDIR that is a link to /usr is a staging root, as any directory" UID 1000
    PREFIX /usr DESTDIR "${_links}/usr" EXPECT "scope=destdir prefix=/usr ")

# The owner of a link is not the owner of what it leads to, and ".." follows the real directory:
# a root install through a link to /usr/local (a directory of root, below a directory of the user)
# is accepted. Checked on the link itself, or on the path without its ".." resolved, it would not be.
file(CREATE_LINK /usr/local "${_links}/usrlocal" SYMBOLIC)
solid_case("root accepts a prefix that is a link to a directory of root" UID 0
    PREFIX "${_links}/usrlocal" EXPECT "scope=system ")
solid_case("root accepts a prefix that reaches a directory of root through a link and .." UID 0
    PREFIX "${_links}/usrlib/../local" EXPECT "scope=system ")

# A ";" would split the lists of the directories that are checked.
foreach(_uid IN ITEMS 0 1000)
    solid_case("a ';' in the prefix is refused (uid ${_uid})" UID ${_uid} PREFIX "/opt/a;b"
        FAIL "holds a ';'.*Nothing was installed")
endforeach()
solid_case("a ';' in the prefix is refused with DESTDIR too" UID 1000 PREFIX "/opt/a;b"
    DESTDIR /some/stage FAIL "holds a ';'")
solid_case("a ';' in the prefix of a link to /usr is refused, not passed" UID 1000
    PREFIX "${_links}/semi;/x" FAIL "holds a ';'")
