# The files that the install generates (cmake/GenerateInstallFile.cmake): the escaping of the
# values for each language, the refusal of what cannot be embedded, and what an install does with
# a prefix that holds characters that need escaping. Every program that runs is a cmake -P script,
# the interpreter of the test virtual environment or a fake interpreter: never the system Python.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")

solid_test_setup(generated)
set(_helper "${SOLID_SOURCE_DIR}/cmake/GenerateInstallFile.cmake")

# -- The helper alone ----------------------------------------------------------------------
# solid_generate_case(<description> TEMPLATE <text> [ESCAPE <language>] [PATH_LISTS <name>...]
#     [PREFIX <prefix>] VARIABLES <NAME=value>... (EXPECT <content> | FAIL <regex>))
# Writes a template and a script that calls the helper with a stand-in for the directories of the
# scope, and runs the script with DESTDIR=<scratch>/unit: <content> is what <prefix>/d/f holds.
set(_case 0)
function(solid_generate_case description)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "" "TEMPLATE;ESCAPE;PREFIX;EXPECT;FAIL"
        "PATH_LISTS;VARIABLES")
    math(EXPR _case "${_case} + 1")
    set(_case "${_case}" PARENT_SCOPE)
    set(_directory "${SOLID_SCRATCH}/unit${_case}")
    file(MAKE_DIRECTORY "${_directory}")
    file(WRITE "${_directory}/template" "${ARG_TEMPLATE}")
    set(_variables "")
    foreach(_variable IN LISTS ARG_VARIABLES)
        string(APPEND _variables "\n        [==[${_variable}]==]")
    endforeach()
    if(NOT ARG_PREFIX)
        set(ARG_PREFIX /p)
    endif()
    set(_escape "")
    if(ARG_ESCAPE)
        set(_escape "ESCAPE ${ARG_ESCAPE}")
    endif()
    file(WRITE "${_directory}/script.cmake" "
function(solid_make_install_directory directory)
    file(MAKE_DIRECTORY \"\$ENV{DESTDIR}\${directory}\")
endfunction()
include([==[${_helper}]==])
solid_generate_install_file(
    TEMPLATE [==[${_directory}/template]==]
    DESTINATION d NAME f
    ${_escape}
    PATH_LISTS ${ARG_PATH_LISTS}
    VARIABLES ${_variables})
message(STATUS \"MANIFEST=\${CMAKE_INSTALL_MANIFEST_FILES}\")
")
    execute_process(
        COMMAND ${CMAKE_COMMAND} -E env "DESTDIR=${_directory}/root"
            ${CMAKE_COMMAND} "-DCMAKE_INSTALL_PREFIX=${ARG_PREFIX}" -P "${_directory}/script.cmake"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
    string(REGEX REPLACE "[ \t\r\n]+" " " _output "${_output}")
    set(_file "${_directory}/root${ARG_PREFIX}/d/f")
    if(DEFINED ARG_FAIL)
        if(_result EQUAL 0)
            message(FATAL_ERROR "${description}: accepted")
        endif()
        if(NOT _output MATCHES "${ARG_FAIL}")
            message(FATAL_ERROR "${description}: failed for another reason: ${_output}")
        endif()
        if(EXISTS "${_file}")
            message(FATAL_ERROR "${description}: failed, but wrote ${_file}")
        endif()
    else()
        if(NOT _result EQUAL 0)
            message(FATAL_ERROR "${description}: failed: ${_output}")
        endif()
        file(READ "${_file}" _content)
        if(NOT _content STREQUAL ARG_EXPECT)
            message(FATAL_ERROR "${description}: wrote\n${_content}\nexpected\n${ARG_EXPECT}")
        endif()
        string(REGEX REPLACE "/+$" "" _manifest_prefix "${ARG_PREFIX}")
        if(NOT _output MATCHES "MANIFEST=${_manifest_prefix}/d/f")
            message(FATAL_ERROR "${description}: the manifest lacks ${_manifest_prefix}/d/f: ${_output}")
        endif()
    endif()
    message(STATUS "ok: ${description}")
endfunction()

solid_generate_case("no escaping, the prefix replaces @PREFIX@"
    TEMPLATE "a=@A@ b=@B@\n"
    VARIABLES "A=x\"y" "B=@PREFIX@/z"
    EXPECT "a=x\"y b=/p/z\n")
solid_generate_case("the root prefix"
    TEMPLATE "@A@\n" PREFIX / VARIABLES "A=@PREFIX@/bin"
    EXPECT "/bin\n")
solid_generate_case("a value is not expanded twice"
    TEMPLATE "@A@ @B@\n" VARIABLES "A=@B@" "B=1"
    EXPECT "@B@ 1\n")
solid_generate_case("python"
    TEMPLATE "X = \"@A@\"\n" ESCAPE python VARIABLES "A=a\\b\"c$d`e"
    EXPECT "X = \"a\\\\b\\\"c$d`e\"\n")
solid_generate_case("shell"
    TEMPLATE "x=\"@A@\"\n" ESCAPE shell VARIABLES "A=a\\b\"c$d`e'f"
    EXPECT "x=\"a\\\\b\\\"c\\$d\\`e'f\"\n")
solid_generate_case("desktop: nothing to quote"
    TEMPLATE "Exec=@A@ %F\n" ESCAPE desktop VARIABLES "A=/usr/local/bin/solid"
    EXPECT "Exec=/usr/local/bin/solid %F\n")
solid_generate_case("desktop: a space"
    TEMPLATE "Exec=@A@ %F\n" ESCAPE desktop VARIABLES "A=/my prefix/bin/solid"
    EXPECT "Exec=\"/my prefix/bin/solid\" %F\n")
solid_generate_case("desktop: a percent"
    TEMPLATE "Exec=@A@\n" ESCAPE desktop VARIABLES "A=/100%/solid"
    EXPECT "Exec=/100%%/solid\n")
solid_generate_case("desktop: a quote, a backslash and a dollar"
    TEMPLATE "Exec=@A@\n" ESCAPE desktop VARIABLES "A=/q\"u/a\\b/$c"
    EXPECT "Exec=\"/q\\\\\"u/a\\\\\\\\b/\\\\$c\"\n")
solid_generate_case("a path list with a colon in the prefix"
    TEMPLATE "@A@\n" PREFIX "/a:b" PATH_LISTS A VARIABLES "A=@PREFIX@/x:@PREFIX@/y"
    FAIL "holds a ':'")
solid_generate_case("a colon elsewhere is not a path list"
    TEMPLATE "@A@\n" PREFIX "/a:b" VARIABLES "A=@PREFIX@/x"
    EXPECT "/a:b/x\n")
solid_generate_case("a placeholder without a value"
    TEMPLATE "@A@ @NOBODY@\n" VARIABLES "A=1"
    FAIL "placeholders that nothing gives a value to: @NOBODY@")
solid_generate_case("a value with a line break"
    TEMPLATE "@A@\n" VARIABLES "A=one\ntwo"
    FAIL "holds a line break")
solid_generate_case("a value with a semicolon"
    TEMPLATE "@A@\n" VARIABLES "A=one;two"
    EXPECT "one;two\n")
solid_generate_case("an argument that is not NAME=value"
    TEMPLATE "@A@\n" VARIABLES "one"
    FAIL "is not NAME=value")

# -- An install into a prefix with characters that need escaping ----------------------------
# A space, quotes, a dollar, a backquote, a placeholder, a percent sign and a shell operator. No
# ':' (the launcher cannot hold one), no ';' (a CMake list separator of the arguments below) and no
# backslash (CMake's own file commands read it as a separator): the escaping of those is covered by
# the cases above.
set(_prefix "/we ird \"q\" $x `b` @SOLID_APP_ID@ 100%f it's&co")
set(_destdir "${SOLID_SCRATCH}/destdir")
set(_root "${_destdir}${_prefix}")
set(_victim "${SOLID_SCRATCH}/victim")
file(WRITE "${_victim}" "keep")
# A symlink where the launcher goes: writing through it would change the victim.
file(MAKE_DIRECTORY "${_root}/${SOLID_BINDIR}")
# Whatever the umask of the test run is: the modes are checked below.
file(CHMOD "${_root}" "${_root}/${SOLID_BINDIR}" PERMISSIONS
    OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)
file(CREATE_LINK "${_victim}" "${_root}/${SOLID_BINDIR}/solid" SYMBOLIC)

set(_package "solid_${SOLID_FRONTEND}")
set(ENV{DESTDIR} "${_destdir}")
solid_install("${SOLID_BINARY_DIR}" --prefix "${_prefix}" --component Application)
set(_first "${SOLID_INSTALL_OUTPUT}")
foreach(_name IN ITEMS "${SOLID_BINDIR}/solid"
        "${SOLID_DATAROOTDIR}/applications/${SOLID_APP_ID}.desktop"
        "${SOLID_PKGDATADIR}/python/${_package}/_config.py")
    string(FIND "${_first}" "-- Installing: ${_root}/${_name}" _found)
    if(_found EQUAL -1)
        message(FATAL_ERROR "${_name} was not announced as Installing: ${_first}")
    endif()
endforeach()
file(READ "${_victim}" _kept)
if(NOT _kept STREQUAL "keep" OR IS_SYMLINK "${_root}/${SOLID_BINDIR}/solid")
    message(FATAL_ERROR "the symlink at the launcher was followed or kept")
endif()
message(STATUS "a symlink at the destination is replaced, not followed")

# The same install again: the generated files are up to date.
solid_install("${SOLID_BINARY_DIR}" --prefix "${_prefix}" --component Application)
foreach(_name IN ITEMS "${SOLID_BINDIR}/solid" "${SOLID_DATAROOTDIR}/applications/${SOLID_APP_ID}.desktop"
        "${SOLID_PKGDATADIR}/python/${_package}/_config.py")
    string(FIND "${SOLID_INSTALL_OUTPUT}" "-- Up-to-date: ${_root}/${_name}" _up_to_date)
    string(FIND "${SOLID_INSTALL_OUTPUT}" "-- Installing: ${_root}/${_name}" _installing)
    if(_up_to_date EQUAL -1 OR NOT _installing EQUAL -1)
        message(FATAL_ERROR "${_name} is not reported as up to date by a second install")
    endif()
endforeach()
message(STATUS "a second install finds the generated files up to date")

solid_check_modes("${_root}" "${_root}")

# _config.py, run by a Python interpreter: its values are the paths of the prefix.
set(_config_check [==[
import sys
from pathlib import Path

root, prefix, app_id, pkgdata, datarootdir, pkglibdir, frontend = sys.argv[1:8]
source = Path(root, pkgdata, "python", f"solid_{frontend}", "_config.py").read_text(
    encoding="utf-8"
)
values: dict[str, object] = {}
exec(compile(source, "_config.py", "exec"), values)
expected: dict[str, object] = {
    "LOCALE_DIR": f"{prefix}/{datarootdir}/locale",
    "DEFAULT_SETTINGS_FILE": f"{prefix}/{pkgdata}/default-settings.json",
}
if frontend == "gtk":
    expected["RESOURCE_FILE"] = f"{prefix}/{pkgdata}/solid.gresource"
else:
    expected["QML_DIR"] = f"{prefix}/{pkgdata}/qml"
    expected["ICON_FILE"] = f"{prefix}/{datarootdir}/icons/hicolor/scalable/apps/{app_id}.svg"
    expected["QML_IMPORT_PATHS"] = (f"{prefix}/{pkglibdir}/qml", f"{prefix}/{pkgdata}/qml")
for name, value in expected.items():
    if values.get(name) != value:
        sys.exit(f"{name} is {values.get(name)!r}, expected {value!r}")


# The Exec= of the desktop file, read as the Desktop Entry specification says.
def unescape(value: str) -> str:
    table = {"s": " ", "n": "\n", "t": "\t", "r": "\r", "\\": "\\"}
    out, index = [], 0
    while index < len(value):
        if value[index] == "\\" and index + 1 < len(value):
            out.append(table.get(value[index + 1], value[index + 1]))
            index += 2
        else:
            out.append(value[index])
            index += 1
    return "".join(out)


def split(command: str) -> list[str]:
    arguments, current, quoted, started, index = [], [], False, False, 0
    while index < len(command):
        character = command[index]
        if quoted and character == "\\" and command[index + 1 : index + 2] in ('"', "`", "$", "\\"):
            current.append(command[index + 1])
            index += 2
            continue
        if character == '"':
            quoted, started = not quoted, True
        elif not quoted and character in " \t":
            if started or current:
                arguments.append("".join(current))
            current, started = [], False
        else:
            current.append(character)
        index += 1
    if started or current:
        arguments.append("".join(current))
    return arguments


desktop = Path(root, datarootdir, "applications", f"{app_id}.desktop")
lines = [l for l in desktop.read_text(encoding="utf-8").splitlines() if l.startswith("Exec=")]
if len(lines) != 1:
    sys.exit(f"{len(lines)} Exec= lines")
arguments = [a.replace("%%", "%") if a != "%F" else a for a in split(unescape(lines[0][5:]))]
if arguments != [f"{prefix}/bin/solid", "%F"]:
    sys.exit(f"Exec= parses as {arguments!r}")
]==])
execute_process(
    COMMAND "${SOLID_TEST_VENV_PYTHON}" -I -B -c "${_config_check}"
        "${_root}" "${_prefix}" "${SOLID_APP_ID}" "${SOLID_PKGDATADIR}" "${SOLID_DATAROOTDIR}"
        "${SOLID_PKGLIBDIR}" "${SOLID_FRONTEND}"
    RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
if(NOT _result EQUAL 0)
    message(FATAL_ERROR "the generated files of '${_prefix}' are wrong: ${_output}")
endif()
message(STATUS "_config.py and Exec= of '${_prefix}' read back as the paths of the prefix")
if(SOLID_DESKTOP_FILE_VALIDATE)
    execute_process(
        COMMAND "${SOLID_DESKTOP_FILE_VALIDATE}"
            "${_root}/${SOLID_DATAROOTDIR}/applications/${SOLID_APP_ID}.desktop"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR "desktop-file-validate rejects the desktop file: ${_output}")
    endif()
endif()

# The launcher, on a fake interpreter that prints what it receives.
file(READ "${_root}/${SOLID_BINDIR}/solid" _launcher)
set(_system_exec "exec \"${SOLID_INSTALL_PYTHON}\" -P -m ${_package}")
string(FIND "${_launcher}" "${_system_exec}" _found)
if(_found EQUAL -1)
    message(FATAL_ERROR "the launcher does not start ${SOLID_INSTALL_PYTHON}")
endif()
set(_fake "${SOLID_SCRATCH}/fake-python")
file(WRITE "${_fake}" "#!/bin/sh
echo \"PYTHONPATH=$PYTHONPATH\"
echo \"XDG_DATA_DIRS=$XDG_DATA_DIRS\"
for a in \"$@\"; do echo \"arg=$a\"; done
")
file(CHMOD "${_fake}" PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
string(REPLACE "${_system_exec}" "exec \"${_fake}\" -P -m ${_package}" _launcher "${_launcher}")
set(_launcher_copy "${SOLID_SCRATCH}/solid-launcher")
file(WRITE "${_launcher_copy}" "${_launcher}")
file(CHMOD "${_launcher_copy}" PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

# solid_check_launcher(<description> <XDG_DATA_DIRS it hands over> [<NAME=value>...]): runs the
# launcher in an empty environment but the variables given, with two arguments that need quoting.
set(_python_path
    "${_prefix}/${SOLID_PYTHONDIR}:${_prefix}/${SOLID_PKGDATADIR}/python")
function(solid_check_launcher description data_dirs)
    execute_process(COMMAND env -i ${ARGN} "${_launcher_copy}" "a b" "\$c"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _errors)
    set(_expected "PYTHONPATH=${_python_path}\nXDG_DATA_DIRS=${data_dirs}\n"
        "arg=-P\narg=-m\narg=${_package}\narg=a b\narg=$c\n")
    string(CONCAT _expected ${_expected})
    if(NOT _result EQUAL 0 OR NOT _output STREQUAL _expected)
        message(FATAL_ERROR
            "the launcher of '${_prefix}' (${description}) ran as:\n${_output}${_errors}\n"
            "expected:\n${_expected}")
    endif()
    message(STATUS "the launcher of '${_prefix}' (${description}) is right")
endfunction()
if(SOLID_FRONTEND STREQUAL "gtk")
    solid_check_launcher("paths of the prefix" "")
else()
    # The Qt launcher puts the data directory of the install (translations, icon) first in
    # XDG_DATA_DIRS, unless it is already searched: listed there, or the user data directory.
    set(_datadir "${_prefix}/${SOLID_DATAROOTDIR}")
    solid_check_launcher("no XDG_DATA_DIRS" "${_datadir}:/usr/local/share:/usr/share")
    solid_check_launcher("XDG_DATA_DIRS without it" "${_datadir}:/x:/y" "XDG_DATA_DIRS=/x:/y")
    solid_check_launcher("XDG_DATA_DIRS with it" "/x:${_datadir}:/y"
        "XDG_DATA_DIRS=/x:${_datadir}:/y")
    solid_check_launcher("it is the user data directory" "/usr/local/share:/usr/share"
        "XDG_DATA_HOME=${_datadir}")
endif()

# A prefix with a ':' cannot be in a PYTHONPATH.
solid_remove("${_destdir}")
solid_try_install("${SOLID_BINARY_DIR}" _result _output --prefix "/with:colon" --component Application)
if(_result EQUAL 0 OR NOT _output MATCHES "holds a ':'")
    message(FATAL_ERROR "a prefix with a ':' was not refused: ${_output}")
endif()
message(STATUS "a prefix with a ':' is refused")
