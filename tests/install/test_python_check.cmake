# What makes a build tree installable (cmake/SolidInstallPython.cmake and
# cmake/CheckInstallPython.cmake). Nothing is installed. Shell scripts stand for interpreters, so
# the system one is never run; the real probe is only run by the interpreter of a virtual
# environment, when the build has one.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")

solid_test_setup(python_check)

function(solid_expect description value expected)
    if(NOT "${value}" STREQUAL "${expected}")
        message(FATAL_ERROR "${description}: expected '${expected}', got '${value}'")
    endif()
    message(STATUS "ok: ${description}")
endfunction()

# -- The refusal, run by `cmake --install` -------------------------------------------------------
# solid_check_case(<description> <allow> <venv build> <problem> <expected failure or "">)
function(solid_check_case description allow venv problem failure)
    set(ENV{SOLID_INSTALL_ALLOW_VENV_BUILD} "${allow}")
    execute_process(
        COMMAND "${CMAKE_COMMAND}"
            "-DSOLID_VENV_BUILD=${venv}"
            "-DSOLID_INSTALL_PYTHON=/some/python3"
            "-DSOLID_INSTALL_PYTHON_PROBLEM=${problem}"
            -P "${SOLID_SOURCE_DIR}/cmake/CheckInstallPython.cmake"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
    string(REGEX REPLACE "[ \t\r\n]+" " " _output "${_output}")
    if(failure STREQUAL "")
        solid_expect("${description}" "${_result}" 0)
    elseif(_result EQUAL 0 OR NOT _output MATCHES "nothing was installed.*${failure}")
        message(FATAL_ERROR "${description}: expected '${failure}', got ${_result}: ${_output}")
    else()
        message(STATUS "ok: ${description}")
    endif()
endfunction()

solid_check_case("a system tree is accepted" "" "" "" "")
solid_check_case("a venv tree is refused" "" "Python_EXECUTABLE=/v/bin/python" ""
    "Python_EXECUTABLE=/v/bin/python.*--fresh, without -DPython_EXECUTABLE")
solid_check_case("only the value 1 lifts the refusal" yes "nanobind_DIR=/v" "" "nanobind_DIR=/v")
solid_check_case("a venv tree is accepted for the tests" 1 "nanobind_DIR=/v" "" "")
solid_check_case("an unqualified interpreter is refused" "" "" "it cannot import numpy"
    "SOLID_INSTALL_PYTHON=/some/python3.*it cannot import numpy")
solid_check_case("that refusal cannot be lifted" 1 "nanobind_DIR=/v" "it cannot import numpy"
    "it cannot import numpy")

# -- The configure-time probes ------------------------------------------------------------------
# The functions compare with these: trees of their own, inside the scratch directory.
set(PROJECT_SOURCE_DIR "${SOLID_SCRATCH}/source")
set(CMAKE_BINARY_DIR "${SOLID_SCRATCH}/build")
file(MAKE_DIRECTORY "${PROJECT_SOURCE_DIR}" "${CMAKE_BINARY_DIR}")
include("${SOLID_SOURCE_DIR}/cmake/SolidInstallPython.cmake")

function(solid_fake_interpreter path body)
    file(WRITE "${path}" "#!/bin/sh\n${body}\n")
    file(CHMOD "${path}" PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
endfunction()
set(_bin "${SOLID_SCRATCH}/bin")
# Prints the platlib it would answer, and succeeds whatever it is asked.
solid_fake_interpreter("${_bin}/good" "echo /prefix/lib/python9.9/site-packages")
solid_fake_interpreter("${_bin}/missing"
    "echo noise >&2; echo 'it cannot import numpy' >&2; exit 1")
solid_fake_interpreter("${_bin}/broken" "exit 3")
solid_fake_interpreter("${_bin}/venv" "echo 1")
solid_fake_interpreter("${_bin}/system" "echo 0")
solid_fake_interpreter("${PROJECT_SOURCE_DIR}/python" "exit 0")
solid_fake_interpreter("${CMAKE_BINARY_DIR}/python" "exit 0")
file(CREATE_LINK "${PROJECT_SOURCE_DIR}/python" "${_bin}/link-into" SYMBOLIC)
file(CREATE_LINK "${_bin}/good" "${PROJECT_SOURCE_DIR}/link-out" SYMBOLIC)

function(solid_check_probe description interpreter expected)
    solid_probe_install_python("${interpreter}" _problem)
    solid_expect("${description}" "${_problem}" "${expected}")
endfunction()
set(_inside "it is inside the source or the build tree")
solid_check_probe("a good interpreter" "${_bin}/good" "")
solid_check_probe("a relative path is not looked up" "good" "there is no such interpreter")
solid_check_probe("a missing file" "${_bin}/none" "there is no such interpreter")
solid_check_probe("a directory" "${_bin}" "there is no such interpreter")
solid_check_probe("the last error line is the reason" "${_bin}/missing" "it cannot import numpy")
solid_check_probe("a silent failure" "${_bin}/broken" "it does not run (3)")
solid_check_probe("in the source tree" "${PROJECT_SOURCE_DIR}/python" "${_inside}")
solid_check_probe("in the build tree" "${CMAKE_BINARY_DIR}/python" "${_inside}")
solid_check_probe("a link into the source tree" "${_bin}/link-into" "${_inside}")
solid_check_probe("a link of the source tree" "${PROJECT_SOURCE_DIR}/link-out" "${_inside}")

foreach(_case IN ITEMS "venv|TRUE" "system|FALSE" "broken|FALSE" "none|FALSE")
    string(REPLACE "|" ";" _case "${_case}")
    list(GET _case 0 _name)
    list(GET _case 1 _expected)
    solid_python_is_venv("${_bin}/${_name}" _venv)
    solid_expect("solid_python_is_venv: ${_name}" "${_venv}" "${_expected}")
endforeach()

file(WRITE "${SOLID_SCRATCH}/env/pyvenv.cfg" "home = /usr/bin\n")
solid_path_in_venv("${SOLID_SCRATCH}/env/lib/python/nanobind/cmake" _venv)
solid_expect("a directory inside a venv" "${_venv}" TRUE)
solid_path_in_venv("/usr/lib/cmake/nanobind" _venv)
solid_expect("a system directory" "${_venv}" FALSE)

# -- Where the package goes, and the default build interpreter -----------------------------------
set(SOLID_INSTALL_PKGLIBDIR "lib/app.id")
set(CMAKE_INSTALL_LIBDIR "lib")
set(SOLID_INSTALL_PYTHON "${_bin}/good" CACHE FILEPATH "" FORCE)

# solid_check_layout(<description> <frontend> <PYTHONDIR> <given Python_EXECUTABLE>
#                    <expected directory> <expected Python_EXECUTABLE>)
function(solid_check_layout description frontend pythondir given directory executable)
    set(SOLID_FRONTEND "${frontend}")
    set(SOLID_INSTALL_PYTHONDIR "${pythondir}" CACHE STRING "" FORCE)
    set(Python_EXECUTABLE "${given}")
    solid_configure_install_python()
    solid_expect("${description}: directory" "${SOLID_INSTALL_LIBSOLID_PYTHONDIR}" "${directory}")
    solid_expect("${description}: build interpreter" "${Python_EXECUTABLE}" "${executable}")
    solid_expect("${description}: no problem" "${SOLID_INSTALL_PYTHON_PROBLEM}" "")
endfunction()
solid_check_layout("no frontend" none "" "" "lib/python9.9/site-packages" "${_bin}/good")
solid_check_layout("a given interpreter is kept" none "" "/v/bin/python"
    "lib/python9.9/site-packages" "/v/bin/python")
solid_check_layout("SOLID_INSTALL_PYTHONDIR" none "lib/mine" "" "lib/mine" "${_bin}/good")
solid_check_layout("SOLID_INSTALL_PYTHONDIR is normalized" none "lib//mine/" "" "lib/mine"
    "${_bin}/good")
solid_check_layout("GTK keeps it private" gtk "" "" "lib/app.id/python" "${_bin}/good")
solid_check_layout("Qt keeps it private" qt "" "" "lib/app.id/python" "${_bin}/good")

# -- The toolkit probes: the build interpreter and the interpreter of an install -----------------
# A fake interpreter of a system without the toolkits: asked for GTK, it says what is too old; asked
# for Qt, it lists a missing QML module (exit status 2); asked for anything else, it succeeds. When
# it runs isolated (-I -B), the variables that add toolkit directories must be gone.
solid_fake_interpreter("${_bin}/toolkit" [==[
if [ "$1" = "-I" ]; then
    [ "$2" = "-B" ] || exit 5
    [ -z "${QML_IMPORT_PATH+x}${QML2_IMPORT_PATH+x}${GI_TYPELIB_PATH+x}" ] || exit 6
fi
case "$*" in
    *gi.repository*) echo noise >&2; echo "GTK 4.19 or later is required (found 4.14)" >&2; exit 1 ;;
    *PySide6*) echo org/kde/kirigami; exit 2 ;;
    *sysconfig*) echo /prefix/lib/python9.9/site-packages ;;
esac]==])
# Succeeds, but only when it runs isolated.
solid_fake_interpreter("${_bin}/isolated" [==[
[ "$1" = "-I" ] || exit 5
case "$*" in *sysconfig*) echo /prefix/lib/python9.9/site-packages ;; esac]==])
# Succeeds, but only when it runs as the caller has it: the environment is kept, no -I.
solid_fake_interpreter("${_bin}/plain" [==[
[ "$1" = "-c" ] && [ "$QML_IMPORT_PATH" = "/qml" ] && [ "$GI_TYPELIB_PATH" = "/gi" ] || exit 7]==])

set(ENV{QML_IMPORT_PATH} "/qml")
set(ENV{QML2_IMPORT_PATH} "/qml2")
set(ENV{GI_TYPELIB_PATH} "/gi")
foreach(_case IN ITEMS
        "gtk|toolkit|ISOLATED|GTK 4.19 or later is required (found 4.14)"
        "qt|toolkit|ISOLATED|missing QML modules: org/kde/kirigami"
        "gtk|toolkit||GTK 4.19 or later is required (found 4.14)"
        "qt|toolkit||missing QML modules: org/kde/kirigami"
        "gtk|good|ISOLATED|"
        "qt|good||"
        "gtk|missing|ISOLATED|it cannot import numpy"
        "qt|broken||it does not run (3)"
        "gtk|isolated|ISOLATED|"
        "qt|isolated|ISOLATED|"
        "gtk|isolated||it does not run (5)"
        "gtk|plain||"
        "qt|plain||"
        "qt|plain|ISOLATED|it does not run (7)")
    string(REPLACE "|" ";" _case "${_case}")
    list(GET _case 0 _frontend)
    list(GET _case 1 _name)
    list(GET _case 2 _mode)
    list(GET _case 3 _expected)
    solid_python_probe(${_frontend} "${_bin}/${_name}" _problem ${_mode})
    solid_expect("probe ${_frontend} with ${_name} ${_mode}" "${_problem}" "${_expected}")
endforeach()

# The build interpreter of a frontend: the first candidate that passes, in the order of the cache
# variable, then Python_EXECUTABLE. The system interpreter, the last one, is never reached here.
set(Python_EXECUTABLE "${_bin}/good")
set(SOLID_GTK_PYTHON "${_bin}/toolkit" CACHE FILEPATH "" FORCE)
solid_select_frontend_python(gtk)
solid_expect("the build interpreter skips a candidate that fails" "${SOLID_GTK_PYTHON}"
    "${_bin}/good")
set(SOLID_QT_PYTHON "${_bin}/plain" CACHE FILEPATH "" FORCE)
solid_select_frontend_python(qt)
solid_expect("the cache variable comes first" "${SOLID_QT_PYTHON}" "${_bin}/plain")
unset(ENV{QML_IMPORT_PATH})
unset(ENV{QML2_IMPORT_PATH})
unset(ENV{GI_TYPELIB_PATH})

# SOLID_INSTALL_PYTHON is probed for the toolkit of the frontend that is built, isolated, and only
# when it qualifies otherwise.
# solid_check_toolkit(<description> <frontend> <interpreter> <expected problem>)
function(solid_check_toolkit description frontend interpreter expected)
    set(SOLID_FRONTEND "${frontend}")
    set(SOLID_INSTALL_PYTHON "${interpreter}" CACHE FILEPATH "" FORCE)
    set(Python_EXECUTABLE "")
    solid_configure_install_python()
    solid_expect("${description}" "${SOLID_INSTALL_PYTHON_PROBLEM}" "${expected}")
endfunction()
solid_check_toolkit("GTK is missing" gtk "${_bin}/toolkit"
    "GTK frontend: GTK 4.19 or later is required (found 4.14)")
solid_check_toolkit("Qt is missing" qt "${_bin}/toolkit"
    "Qt frontend: missing QML modules: org/kde/kirigami")
solid_check_toolkit("no frontend, no toolkit is needed" none "${_bin}/toolkit" "")
solid_check_toolkit("the toolkits are installed" gtk "${_bin}/good" "")
solid_check_toolkit("the probe is isolated" qt "${_bin}/isolated" "")
solid_check_toolkit("numpy comes first" qt "${_bin}/missing" "it cannot import numpy")

# What `cmake --install` does with it: it fails, naming the toolkit, and an install never runs an
# interpreter (the generated script only holds the answer).
set(SOLID_BUILD_PYTHON ON)
set(SOLID_FRONTEND qt)
set(Python_EXECUTABLE "${_bin}/system")
set(SOLID_QT_PYTHON "${_bin}/system")
set(nanobind_DIR "/usr/lib/cmake/nanobind")
set(SOLID_INSTALL_PYTHON "${_bin}/toolkit" CACHE FILEPATH "" FORCE)
solid_configure_install_python()
solid_write_install_check()
set(ENV{SOLID_INSTALL_ALLOW_VENV_BUILD} 1)
execute_process(COMMAND "${CMAKE_COMMAND}" -P "${CMAKE_BINARY_DIR}/solid_install_check.cmake"
    RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
string(REGEX REPLACE "[ \t\r\n]+" " " _output "${_output}")
if(_result EQUAL 0 OR NOT _output MATCHES
        "nothing was installed.*SOLID_INSTALL_PYTHON=${_bin}/toolkit.*Qt frontend: missing QML modules: org/kde/kirigami")
    message(FATAL_ERROR "a missing toolkit was not refused (${_result}): ${_output}")
endif()
message(STATUS "ok: an install is refused for a missing toolkit")
set(SOLID_INSTALL_PYTHON "${_bin}/good" CACHE FILEPATH "" FORCE)
solid_configure_install_python()
solid_write_install_check()
execute_process(COMMAND "${CMAKE_COMMAND}" -P "${CMAKE_BINARY_DIR}/solid_install_check.cmake"
    RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
solid_expect("an install is accepted when the toolkit is there" "${_result}" 0)

# -- The real probe ------------------------------------------------------------------------------
if(SOLID_PYTHON_IS_VENV)
    solid_python_is_venv("${SOLID_PYTHON_EXECUTABLE}" _venv)
    solid_expect("the interpreter of the build is a venv one" "${_venv}" TRUE)
    # The trees are faked above, so only the interpreter itself can say what it is.
    solid_check_probe("a virtual environment is rejected" "${SOLID_PYTHON_EXECUTABLE}"
        "it belongs to a virtual environment")
    solid_python_platlib("${SOLID_PYTHON_EXECUTABLE}" _platlib)
    if(NOT _platlib MATCHES "^lib(64)?/python3\\.[0-9]+t?/site-packages$")
        message(FATAL_ERROR "unexpected platlib: '${_platlib}'")
    endif()
    message(STATUS "ok: platlib ${_platlib}")
endif()
