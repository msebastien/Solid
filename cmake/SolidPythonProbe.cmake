# What a Python interpreter must provide to run a frontend, and the choice of the interpreter of a
# build tree.
#
# The same probes serve two questions:
# - which interpreter runs the application from the build tree (solid_select_frontend_python):
#   the probe runs as the environment of the developer has it;
# - whether SOLID_INSTALL_PYTHON can run an installed application (SolidInstallPython.cmake): the
#   probe runs ISOLATED, so that only what is installed system-wide counts.
#
# A probe never imports f3d or libsolid: it only checks the toolkits, numpy and pydantic. libsolid's
# extension is a stable-ABI module and loads in any Python >= 3.12.
include_guard(GLOBAL)

# The QML modules of Kirigami and its addons that the Qt frontend imports.
function(_solid_qt_qml_modules out)
    set(${out}
        org/kde/kirigami
        org/kde/kirigamiaddons/formcard
        org/kde/kirigamiaddons/components
        org/kde/coreaddons
        org/kde/ki18n
        PARENT_SCOPE)
endfunction()

# GTK >= 4.19 and libadwaita >= 1.8 (AdwShortcutsDialog, which needs GTK 4.19.4) are checked
# through the introspection data the application really uses, so no -dev package is needed. A
# failure exits with a message that says what is missing.
set(_SOLID_GTK_PROBE [=[
import sys
try:
    import gi
    gi.require_version('Gtk', '4.0')
    gi.require_version('Adw', '1')
    from gi.repository import Gtk, Adw
except Exception as error:
    sys.exit('it cannot load PyGObject with GTK 4 and libadwaita: ' + ' '.join(str(error).split()))
missing = []
for name in ('numpy', 'pydantic'):
    try:
        __import__(name)
    except Exception:
        missing.append(name)
if missing:
    sys.exit('it cannot import ' + ' and '.join(missing))
if Gtk.get_minor_version() < 19:
    sys.exit('GTK 4.19 or later is required (found 4.%d)' % Gtk.get_minor_version())
if (Adw.get_major_version(), Adw.get_minor_version()) < (1, 8):
    sys.exit('libadwaita 1.8 or later is required (found %d.%d)'
             % (Adw.get_major_version(), Adw.get_minor_version()))
]=])

# The QML modules to look for are the arguments of the script. Exit status 2 and the missing
# modules on stdout: the QML modules are not installed.
set(_SOLID_QT_PROBE [=[
import os, sys
from pathlib import Path
import numpy, pydantic
from PySide6 import QtCore, QtGui, QtNetwork, QtOpenGL, QtQml, QtQuick, QtQuickControls2, QtWidgets
from PySide6.QtCore import QLibraryInfo
bases = [Path(QLibraryInfo.path(QLibraryInfo.LibraryPath.QmlImportsPath))]
bases += [Path(p) for p in os.environ.get("QML_IMPORT_PATH", "").split(os.pathsep) if p]
missing = [m for m in sys.argv[1:] if not any((b / m / "qmldir").is_file() for b in bases)]
if missing:
    print(" ".join(missing))
    sys.exit(2)
]=])

# solid_python_probe(<gtk|qt> <interpreter> <out> [ISOLATED])
#
# Sets <out> to why <interpreter> cannot run the frontend, as one line, else to "".
#
# Without ISOLATED, the interpreter is run as is: the environment of the caller applies (a
# PYTHONPATH, the user site-packages, QML_IMPORT_PATH). With ISOLATED it is run with -I -B and
# without the variables that point the toolkits at more directories (QML_IMPORT_PATH,
# QML2_IMPORT_PATH, GI_TYPELIB_PATH), so that a configure-time environment cannot hide what is
# missing system-wide.
function(solid_python_probe frontend interpreter out)
    cmake_parse_arguments(PARSE_ARGV 3 _arg ISOLATED "" "")
    if(frontend STREQUAL "gtk")
        set(_code "${_SOLID_GTK_PROBE}")
        set(_arguments "")
    elseif(frontend STREQUAL "qt")
        set(_code "${_SOLID_QT_PROBE}")
        _solid_qt_qml_modules(_arguments)
    else()
        message(FATAL_ERROR "solid_python_probe: unknown frontend '${frontend}'")
    endif()

    set(_command "${interpreter}")
    if(_arg_ISOLATED)
        set(_command ${CMAKE_COMMAND} -E env
            --unset=QML_IMPORT_PATH --unset=QML2_IMPORT_PATH --unset=GI_TYPELIB_PATH
            "${interpreter}" -I -B)
    endif()
    execute_process(
        COMMAND ${_command} -c "${_code}" ${_arguments}
        RESULT_VARIABLE _result
        OUTPUT_VARIABLE _output ERROR_VARIABLE _error
        OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_STRIP_TRAILING_WHITESPACE)

    set(_problem "")
    if(_result EQUAL 0)
        # Nothing is missing.
    elseif(frontend STREQUAL "qt" AND _result EQUAL 2)
        set(_problem "missing QML modules: ${_output}")
    else()
        # The last line says why.
        string(REGEX REPLACE ".*\n" "" _problem "${_error}")
        if(_problem STREQUAL "")
            set(_problem "it does not run (${_result})")
        endif()
    endif()
    set(${out} "${_problem}" PARENT_SCOPE)
endfunction()

# solid_select_frontend_python(<gtk|qt>)
#
# Chooses the interpreter that runs the frontend from the build tree: the first of the cache
# variable SOLID_GTK_PYTHON or SOLID_QT_PYTHON, the interpreter of the binding (Python_EXECUTABLE)
# and the system one that passes solid_python_probe(). The project .venv has neither PyGObject nor
# PySide6 (system packages). Stops with an error when none does, and records the choice in the
# cache variable.
function(solid_select_frontend_python frontend)
    string(TOUPPER "${frontend}" _upper)
    set(_variable "SOLID_${_upper}_PYTHON")
    set(_found "")
    set(_problems "")
    foreach(_candidate IN ITEMS "${${_variable}}" "${Python_EXECUTABLE}" "/usr/bin/python3")
        if(_candidate AND EXISTS "${_candidate}")
            solid_python_probe(${frontend} "${_candidate}" _problem)
            if(_problem STREQUAL "")
                set(_found "${_candidate}")
                break()
            endif()
            list(APPEND _problems "${_candidate}: ${_problem}")
        endif()
    endforeach()

    if(NOT _found)
        if(frontend STREQUAL "gtk")
            message(FATAL_ERROR
                "No Python interpreter provides PyGObject with GTK 4 and libadwaita, numpy and "
                "pydantic. Install python-gobject (and numpy, pydantic) or pass "
                "-DSOLID_GTK_PYTHON=<interpreter>.")
        else()
            _solid_qt_qml_modules(_modules)
            string(REPLACE ";" "\n  " _problems_text "${_problems}")
            message(FATAL_ERROR
                "No Python interpreter provides what the Qt frontend needs: PySide6 (Core, Gui, "
                "Network, Qml, Quick, QuickControls2, Widgets, OpenGL), numpy, pydantic, and the "
                "QML modules ${_modules} (Kirigami, Kirigami Addons, KI18n, KCoreAddons).\n"
                "Tried:\n  ${_problems_text}\n"
                "Install the missing packages or pass -DSOLID_QT_PYTHON=<interpreter>.")
        endif()
    endif()
    if(frontend STREQUAL "gtk")
        set(_label "GTK")
    else()
        set(_label "Qt")
    endif()
    set(${_variable} "${_found}" CACHE FILEPATH "Python interpreter of the ${_label} frontend" FORCE)
    message(STATUS "${_label} frontend interpreter: ${_found}")
endfunction()
