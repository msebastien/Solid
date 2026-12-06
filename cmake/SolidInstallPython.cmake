# The Python side of `cmake --install`: the interpreter of an installed Solid, where the libsolid
# package goes, and what makes a build tree installable.
#
# An install uses the system Python, to build and to run. The interpreter that runs the installed
# package is SOLID_INSTALL_PYTHON, and it is also the build interpreter unless Python_EXECUTABLE
# is given (development, with a virtual environment). A tree built with a virtual environment
# cannot be installed.
#
# The wheel (SKBUILD) keeps its own interpreter: it calls none of the functions that configure.
include_guard(GLOBAL)

# The probe of the toolkits of a frontend, shared with the choice of the build interpreter. By path:
# the tests include this file without CMAKE_MODULE_PATH.
include("${CMAKE_CURRENT_LIST_DIR}/SolidPythonProbe.cmake")

# Sets <out> to TRUE when <interpreter> runs and belongs to a virtual environment. The
# interpreter is asked: the one of a virtual environment is often a link to the system one, so
# its resolved path says nothing.
function(solid_python_is_venv interpreter out)
    execute_process(
        COMMAND "${interpreter}" -I -B -c "import sys\nprint(int(sys.prefix != sys.base_prefix))"
        RESULT_VARIABLE _result
        OUTPUT_VARIABLE _output OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET)
    set(_venv FALSE)
    if(_result EQUAL 0 AND _output STREQUAL "1")
        set(_venv TRUE)
    endif()
    set(${out} ${_venv} PARENT_SCOPE)
endfunction()

# Sets <out> to TRUE when <path> is below the source tree or the build tree.
function(solid_path_in_project path out)
    set(_inside FALSE)
    foreach(_tree IN ITEMS "${PROJECT_SOURCE_DIR}" "${CMAKE_BINARY_DIR}")
        cmake_path(IS_PREFIX _tree "${path}" NORMALIZE _below)
        if(_below)
            set(_inside TRUE)
        endif()
    endforeach()
    set(${out} ${_inside} PARENT_SCOPE)
endfunction()

# Sets <out> to TRUE when <directory> or one of its parents is a virtual environment.
function(solid_path_in_venv directory out)
    set(_venv FALSE)
    cmake_path(SET _directory NORMALIZE "${directory}")
    set(_previous "")
    while(NOT _directory STREQUAL _previous)
        if(EXISTS "${_directory}/pyvenv.cfg")
            set(_venv TRUE)
            break()
        endif()
        set(_previous "${_directory}")
        cmake_path(GET _directory PARENT_PATH _directory)
    endwhile()
    set(${out} ${_venv} PARENT_SCOPE)
endfunction()

# Sets <out> to why <interpreter> cannot run an installed libsolid, else to "". It is probed with
# -I (no PYTHON* variables, no user site-packages): what the package needs must be installed
# system-wide.
function(solid_probe_install_python interpreter out)
    if(NOT IS_ABSOLUTE "${interpreter}" OR NOT EXISTS "${interpreter}"
            OR IS_DIRECTORY "${interpreter}")
        set(${out} "there is no such interpreter" PARENT_SCOPE)
        return()
    endif()
    # As written and with its links followed.
    file(REAL_PATH "${interpreter}" _resolved)
    foreach(_path IN ITEMS "${interpreter}" "${_resolved}")
        solid_path_in_project("${_path}" _inside)
        if(_inside)
            set(${out} "it is inside the source or the build tree" PARENT_SCOPE)
            return()
        endif()
    endforeach()
    execute_process(
        COMMAND "${interpreter}" -I -B -c [==[
import sys
if sys.version_info < (3, 12):
    sys.exit("Python 3.12 or later is required")
if sys.prefix != sys.base_prefix:
    sys.exit("it belongs to a virtual environment")
missing = []
for name in ("numpy", "pydantic"):
    try:
        __import__(name)
    except Exception:
        missing.append(name)
if missing:
    sys.exit("it cannot import " + " and ".join(missing))
]==]
        RESULT_VARIABLE _result
        OUTPUT_QUIET
        ERROR_VARIABLE _error ERROR_STRIP_TRAILING_WHITESPACE)
    set(_problem "")
    if(NOT _result EQUAL 0)
        # The last line says why.
        string(REGEX REPLACE ".*\n" "" _problem "${_error}")
        if(_problem STREQUAL "")
            set(_problem "it does not run (${_result})")
        endif()
    endif()
    set(${out} "${_problem}" PARENT_SCOPE)
endfunction()

# Sets <out> to the platlib of <interpreter> relative to an installation prefix, else to "". The
# "posix_prefix" scheme is named: it matches what Python searches under ~/.local, while the
# default scheme of some distributions adds directories of their own.
function(solid_python_platlib interpreter out)
    execute_process(
        COMMAND "${interpreter}" -I -B -c [==[
import sysconfig
print(sysconfig.get_path("platlib", "posix_prefix", {"base": "/prefix", "platbase": "/prefix"}))
]==]
        RESULT_VARIABLE _result
        OUTPUT_VARIABLE _output OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET)
    set(_platlib "")
    if(_result EQUAL 0 AND _output MATCHES "^/prefix/(.+)$")
        set(_platlib "${CMAKE_MATCH_1}")
    endif()
    set(${out} "${_platlib}" PARENT_SCOPE)
endfunction()

# Called before any add_subdirectory(), and so before find_package(Python). Sets in the caller:
# - Python_EXECUTABLE, when it is not given, to SOLID_INSTALL_PYTHON: this keeps an activated
#   virtual environment out;
# - SOLID_INSTALL_PYTHON_PROBLEM: why SOLID_INSTALL_PYTHON does not qualify, else "". Besides numpy
#   and pydantic, it must provide the toolkit of the frontend that is built, probed in isolation
#   (-I, no variable that adds toolkit directories): an installed GTK or Qt tree runs with it;
# - SOLID_INSTALL_LIBSOLID_PYTHONDIR: the prefix-relative directory that receives libsolid/.
# All are normal variables, so that none goes stale in the cache.
function(solid_configure_install_python)
    # Not looked up on PATH, and no other interpreter is tried.
    set(SOLID_INSTALL_PYTHON "/usr/bin/python3" CACHE FILEPATH
        "Python interpreter that runs an installed Solid, and builds it by default")
    set(SOLID_INSTALL_PYTHONDIR "" CACHE STRING
        "With SOLID_FRONTEND=none, directory of the libsolid Python package, relative to the \
prefix (empty: the platlib of SOLID_INSTALL_PYTHON)")
    if(IS_ABSOLUTE "${SOLID_INSTALL_PYTHONDIR}")
        message(FATAL_ERROR
            "SOLID_INSTALL_PYTHONDIR must be relative to the installation prefix (got "
            "'${SOLID_INSTALL_PYTHONDIR}')")
    endif()

    if("${Python_EXECUTABLE}" STREQUAL "")
        set(Python_EXECUTABLE "${SOLID_INSTALL_PYTHON}" PARENT_SCOPE)
    endif()

    solid_probe_install_python("${SOLID_INSTALL_PYTHON}" _problem)
    # Only an interpreter that qualifies so far is worth asking for the toolkit: otherwise the
    # answer would repeat or hide the first problem.
    if(_problem STREQUAL "" AND SOLID_FRONTEND MATCHES "^(gtk|qt)$")
        solid_python_probe(${SOLID_FRONTEND} "${SOLID_INSTALL_PYTHON}" _toolkit_problem ISOLATED)
        if(NOT _toolkit_problem STREQUAL "")
            if(SOLID_FRONTEND STREQUAL "gtk")
                set(_problem "GTK frontend: ${_toolkit_problem}")
            else()
                set(_problem "Qt frontend: ${_toolkit_problem}")
            endif()
        endif()
    endif()
    if(NOT _problem STREQUAL "")
        message(WARNING
            "SOLID_INSTALL_PYTHON=${SOLID_INSTALL_PYTHON} cannot run an installed Solid: "
            "${_problem}. The build tree is usable, but `cmake --install` will refuse it.")
    endif()
    set(SOLID_INSTALL_PYTHON_PROBLEM "${_problem}" PARENT_SCOPE)

    if(NOT SOLID_FRONTEND STREQUAL "none")
        # Private to the application.
        if(NOT SOLID_INSTALL_PYTHONDIR STREQUAL "")
            message(WARNING "SOLID_INSTALL_PYTHONDIR is only used with SOLID_FRONTEND=none")
        endif()
        set(_directory "${SOLID_INSTALL_PKGLIBDIR}/python")
    elseif(NOT SOLID_INSTALL_PYTHONDIR STREQUAL "")
        cmake_path(SET _directory NORMALIZE "${SOLID_INSTALL_PYTHONDIR}")
        string(REGEX REPLACE "/$" "" _directory "${_directory}")
    else()
        solid_python_platlib("${SOLID_INSTALL_PYTHON}" _directory)
        if(_directory STREQUAL "")
            # Only possible with a problem above, which already forbids the install.
            if(_problem STREQUAL "")
                message(FATAL_ERROR
                    "The platlib of ${SOLID_INSTALL_PYTHON} cannot be determined: set "
                    "SOLID_INSTALL_PYTHONDIR")
            endif()
            set(_directory "${CMAKE_INSTALL_LIBDIR}/python3/site-packages")
        endif()
    endif()
    set(SOLID_INSTALL_LIBSOLID_PYTHONDIR "${_directory}" PARENT_SCOPE)
endfunction()

# Called once every directory that chooses an interpreter or finds nanobind has been added. Writes
# <build>/solid_install_check.cmake, which solid_install_scope() runs before anything is copied
# (SolidInstallScope.cmake), and sets SOLID_VENV_BUILD in the caller: what ties this tree to a
# virtual environment, else "". Does nothing for the wheel.
function(solid_write_install_check)
    if(SKBUILD)
        return()
    endif()
    set(_venv "")
    set(_problem "")
    if(SOLID_BUILD_PYTHON)
        set(_interpreters Python_EXECUTABLE)
        if(SOLID_FRONTEND STREQUAL "gtk")
            list(APPEND _interpreters SOLID_GTK_PYTHON)
        elseif(SOLID_FRONTEND STREQUAL "qt")
            list(APPEND _interpreters SOLID_QT_PYTHON)
        endif()
        foreach(_variable IN LISTS _interpreters)
            solid_python_is_venv("${${_variable}}" _is_venv)
            if(_is_venv)
                list(APPEND _venv "${_variable}=${${_variable}}")
            endif()
        endforeach()
        solid_path_in_venv("${nanobind_DIR}" _in_venv)
        solid_path_in_project("${nanobind_DIR}" _in_project)
        if(_in_venv OR _in_project)
            list(APPEND _venv "nanobind_DIR=${nanobind_DIR}")
        endif()
        set(_problem "${SOLID_INSTALL_PYTHON_PROBLEM}")
    endif()
    # Where the installed libsolid loads libraries of f3d from, outside of its own prefix: the run
    # path, and the plugins (compiled in). A system-wide install refuses them in a user's directory.
    set(_runpath_dirs "")
    foreach(_dir IN ITEMS "${SOLID_F3D_RUNPATH_DIR}" "${SOLID_F3D_PLUGIN_DIR}")
        if(NOT "${_dir}" STREQUAL "")
            list(APPEND _runpath_dirs "${_dir}")
        endif()
    endforeach()
    list(REMOVE_DUPLICATES _runpath_dirs)
    file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/solid_install_check.cmake" CONTENT
"set(SOLID_VENV_BUILD [==[@_venv@]==])
set(SOLID_INSTALL_PYTHON [==[@SOLID_INSTALL_PYTHON@]==])
set(SOLID_INSTALL_PYTHON_PROBLEM [==[@_problem@]==])
set(SOLID_RUNPATH_DIRS [==[@_runpath_dirs@]==])
include([==[@CMAKE_CURRENT_FUNCTION_LIST_DIR@/CheckInstallPython.cmake]==])
" @ONLY)
    set(SOLID_VENV_BUILD "${_venv}" PARENT_SCOPE)
endfunction()
