# The virtual environment of the tests that need the system toolkits (PyGObject, PySide6): the
# window apps, and later the frontends of an installed tree.
#
# No test runs the system interpreter. pytest and the packages of the project stay in the `.venv`
# (Python_EXECUTABLE), which has neither GTK nor Qt. The apps run in <build>/test-venv instead: a
# virtual environment of SOLID_INSTALL_PYTHON that sees the system site-packages (the toolkits,
# numpy and pydantic), created without pip. Nothing is downloaded, installed or written outside
# the build tree.
#
# Only the creation of the environment runs the system interpreter (`-m venv`), besides the probes
# of cmake/SolidPythonProbe.cmake and cmake/SolidInstallPython.cmake.
include_guard(GLOBAL)

# solid_python_probe() and solid_python_is_venv().
include("${CMAKE_CURRENT_LIST_DIR}/SolidInstallPython.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/SolidPythonProbe.cmake")

# Sets <out> to TRUE when <venv> is a test environment that SOLID_INSTALL_PYTHON would create
# again as it is: it sees the system site-packages, its interpreter runs, and the interpreter it
# was created from is still SOLID_INSTALL_PYTHON (a system upgrade moves it).
function(_solid_test_venv_is_current venv out)
    set(${out} FALSE PARENT_SCOPE)
    if(NOT EXISTS "${venv}/pyvenv.cfg" OR NOT EXISTS "${venv}/bin/python")
        return()
    endif()
    file(STRINGS "${venv}/pyvenv.cfg" _lines)
    set(_executable "")
    set(_system_site FALSE)
    foreach(_line IN LISTS _lines)
        if(_line MATCHES "^executable *= *(.+)$")
            set(_executable "${CMAKE_MATCH_1}")
        elseif(_line MATCHES "^include-system-site-packages *= *true$")
            set(_system_site TRUE)
        endif()
    endforeach()
    if(NOT _system_site OR _executable STREQUAL "" OR NOT EXISTS "${_executable}")
        return()
    endif()
    file(REAL_PATH "${_executable}" _created_from)
    file(REAL_PATH "${SOLID_INSTALL_PYTHON}" _wanted)
    if(NOT _created_from STREQUAL _wanted)
        return()
    endif()
    execute_process(
        COMMAND "${venv}/bin/python" -I -B -c "import sys"
        RESULT_VARIABLE _result OUTPUT_QUIET ERROR_QUIET)
    if(_result EQUAL 0)
        set(${out} TRUE PARENT_SCOPE)
    endif()
endfunction()

# solid_configure_test_venv()
#
# Creates <build>/test-venv with SOLID_INSTALL_PYTHON, unless it is current (recreated with
# --clear when it is not: --fresh keeps the directory). Sets in the caller:
# - SOLID_TEST_VENV_PYTHON: the interpreter of the environment, or "" when it cannot be created;
# - SOLID_TEST_VENV_PROBLEM: why, else "".
# Meant for the top-level directory, after solid_configure_install_python(). Never fatal: the
# tests that need the environment are not registered, with a warning, without it.
function(solid_configure_test_venv)
    set(_venv "${CMAKE_BINARY_DIR}/test-venv")
    set(_python "${_venv}/bin/python")
    set(_problem "")

    if("${SOLID_INSTALL_PYTHON}" STREQUAL "" OR NOT EXISTS "${SOLID_INSTALL_PYTHON}"
            OR IS_DIRECTORY "${SOLID_INSTALL_PYTHON}")
        set(_problem "SOLID_INSTALL_PYTHON=${SOLID_INSTALL_PYTHON} is not an interpreter")
    else()
        _solid_test_venv_is_current("${_venv}" _current)
        if(NOT _current)
            # A fake home: whatever the interpreter or the module may read stays in the build tree.
            set(_home "${CMAKE_BINARY_DIR}/test-venv-home")
            file(MAKE_DIRECTORY "${_home}/config" "${_home}/data" "${_home}/state" "${_home}/cache")
            set(_options --system-site-packages --without-pip)
            if(EXISTS "${_venv}")
                list(APPEND _options --clear)
            endif()
            execute_process(
                COMMAND ${CMAKE_COMMAND} -E env
                    --unset=PYTHONPATH --unset=PYTHONHOME --unset=VIRTUAL_ENV
                    PYTHONNOUSERSITE=1
                    "HOME=${_home}"
                    "XDG_CONFIG_HOME=${_home}/config"
                    "XDG_DATA_HOME=${_home}/data"
                    "XDG_STATE_HOME=${_home}/state"
                    "XDG_CACHE_HOME=${_home}/cache"
                    "${SOLID_INSTALL_PYTHON}" -I -B -m venv ${_options} "${_venv}"
                RESULT_VARIABLE _result
                OUTPUT_QUIET
                ERROR_VARIABLE _error ERROR_STRIP_TRAILING_WHITESPACE)
            if(NOT _result EQUAL 0)
                string(REGEX REPLACE ".*\n" "" _last "${_error}")
                set(_problem
                    "${SOLID_INSTALL_PYTHON} -m venv failed (${_result}): ${_last}")
            else()
                solid_python_is_venv("${_python}" _is_venv)
                if(NOT _is_venv)
                    set(_problem "${_python} is not the interpreter of a virtual environment")
                endif()
            endif()
        endif()
    endif()

    if(_problem STREQUAL "")
        message(STATUS "Test virtual environment: ${_python}")
        set(SOLID_TEST_VENV_PYTHON "${_python}" PARENT_SCOPE)
    else()
        set(SOLID_TEST_VENV_PYTHON "" PARENT_SCOPE)
    endif()
    set(SOLID_TEST_VENV_PROBLEM "${_problem}" PARENT_SCOPE)
endfunction()

# solid_test_venv_probe(<gtk|qt> <out>)
#
# Sets <out> to why the test environment cannot run the apps of a toolkit, as one line, else to "".
#
# The toolkit of the frontend that is built must satisfy what the application needs (the probe
# that decides whether an interpreter can run it). Another toolkit only has to import, as the
# window tests of it do: they open a plain GTK 4 or Qt Quick window.
function(solid_test_venv_probe toolkit out)
    if("${SOLID_TEST_VENV_PYTHON}" STREQUAL "")
        set(${out} "there is no test virtual environment (${SOLID_TEST_VENV_PROBLEM})"
            PARENT_SCOPE)
        return()
    endif()
    if(toolkit STREQUAL SOLID_FRONTEND)
        solid_python_probe(${toolkit} "${SOLID_TEST_VENV_PYTHON}" _problem ISOLATED)
        set(${out} "${_problem}" PARENT_SCOPE)
        return()
    endif()
    if(toolkit STREQUAL "gtk")
        set(_code "import gi; gi.require_version('Gtk', '4.0'); gi.require_version('Gdk', '4.0'); \
gi.require_version('Graphene', '1.0'); gi.require_version('Adw', '1'); \
from gi.repository import Gtk, Gdk, Graphene, Adw")
    elseif(toolkit STREQUAL "qt")
        set(_code "import shiboken6; from PySide6 import QtGui, QtQml, QtQuick, QtOpenGL")
    else()
        message(FATAL_ERROR "solid_test_venv_probe: unknown toolkit '${toolkit}'")
    endif()
    execute_process(
        COMMAND ${CMAKE_COMMAND} -E env
            --unset=QML_IMPORT_PATH --unset=QML2_IMPORT_PATH --unset=GI_TYPELIB_PATH
            "${SOLID_TEST_VENV_PYTHON}" -I -B -c "${_code}"
        RESULT_VARIABLE _result
        OUTPUT_QUIET
        ERROR_VARIABLE _error ERROR_STRIP_TRAILING_WHITESPACE)
    set(_problem "")
    if(NOT _result EQUAL 0)
        string(REGEX REPLACE ".*\n" "" _problem "${_error}")
        if(_problem STREQUAL "")
            set(_problem "it does not run (${_result})")
        endif()
    endif()
    set(${out} "${_problem}" PARENT_SCOPE)
endfunction()
