# The frontend (GTK or Qt) installed into <build>/test-install (made by test_local.cmake) runs.
# Nothing here runs the system interpreter: the probes and the copy of the launcher use the
# interpreter of <build>/test-venv, a virtual environment that sees the system toolkits
# (cmake/SolidTestVenv.cmake). The installed files are only read.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")

solid_unsafe_without_destdir(_unsafe)
if(_unsafe)
    message(STATUS "SOLID_SKIP: no install to use, ${_unsafe}")
    return()
endif()
solid_test_setup(frontend)
set(_prefix "${SOLID_BINARY_DIR}/test-install")
set(_pkgdata "${_prefix}/${SOLID_PKGDATADIR}")
set(_libsolid_python "${_prefix}/${SOLID_PYTHONDIR}")
set(_app_python "${_pkgdata}/python")
set(_package "solid_${SOLID_FRONTEND}")
if(NOT EXISTS "${_app_python}/${_package}/_config.py")
    message(FATAL_ERROR "${_prefix} holds no install: run the test install.local first")
endif()

# An empty environment but the fake directories: no PYTHONPATH, no LD_LIBRARY_PATH, no display.
# PYTHONDONTWRITEBYTECODE: a __pycache__ would be an unexpected file of the installed tree.
set(_environment
    "HOME=$ENV{HOME}"
    "XDG_CONFIG_HOME=$ENV{XDG_CONFIG_HOME}"
    "XDG_DATA_HOME=$ENV{XDG_DATA_HOME}"
    "XDG_STATE_HOME=$ENV{XDG_STATE_HOME}"
    "XDG_CACHE_HOME=$ENV{XDG_CACHE_HOME}"
    "XDG_RUNTIME_DIR=$ENV{XDG_RUNTIME_DIR}"
    "TMPDIR=$ENV{TMPDIR}"
    PYTHONDONTWRITEBYTECODE=1
    PYTHONNOUSERSITE=1)

if(SOLID_FRONTEND STREQUAL "gtk")
    set(_script [==[
import sys
from pathlib import Path

libsolid_python, app_python, app_id, prefix = sys.argv[1:5]
prefix = Path(prefix).resolve()
sys.path[:0] = [libsolid_python, app_python]

import libsolid
import solid_common
import solid_gtk
from solid_common import paths, settings_store
from solid_gtk import _config, bootstrap

for module in (libsolid, solid_common, solid_gtk):
    if not Path(module.__file__).resolve().is_relative_to(prefix):
        sys.exit(f"{module.__name__} comes from {module.__file__}, not from the install")

if paths.APP_DIRECTORY != app_id or _config.APP_ID != app_id:
    sys.exit(f"application ID {paths.APP_DIRECTORY!r}/{_config.APP_ID!r}, expected {app_id!r}")

# The files that _config names are those of the install.
for name in ("RESOURCE_FILE", "DEFAULT_SETTINGS_FILE", "LOCALE_DIR"):
    value = getattr(_config, name)
    if value is None or not Path(value).resolve().is_relative_to(prefix):
        sys.exit(f"{name} is {value!r}, not a path of the install")
for name in ("RESOURCE_FILE", "DEFAULT_SETTINGS_FILE"):
    if not Path(getattr(_config, name)).is_file():
        sys.exit(f"{name} does not exist")
if not Path(_config.LOCALE_DIR).is_dir():
    sys.exit("LOCALE_DIR does not exist")

# The shipped defaults load without a complaint.
loaded = settings_store.load_default_settings(Path(_config.DEFAULT_SETTINGS_FILE))
if loaded.error is not None:
    sys.exit(f"default-settings.json: {loaded.error}")

# bootstrap.prepare() registers the installed bundle: its window template can be read.
bootstrap.prepare()
from gi.repository import Gio

template = _config.RESOURCE_PREFIX + "/ui/window.ui"
if Gio.resources_lookup_data(template, Gio.ResourceLookupFlags.NONE).get_size() == 0:
    sys.exit(f"{template} is empty")
print(solid_gtk.__file__, _config.RESOURCE_FILE, sep="\n")
]==])
    execute_process(
        COMMAND env -i GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096 ${_environment}
            "${SOLID_TEST_VENV_PYTHON}" -I -B -c "${_script}"
            "${_libsolid_python}" "${_app_python}" "${SOLID_APP_ID}" "${_prefix}"
        WORKING_DIRECTORY "${SOLID_SCRATCH}"
        RESULT_VARIABLE _result
        OUTPUT_VARIABLE _output
        ERROR_VARIABLE _output)
    message("${_output}")
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR "the installed frontend does not load: ${_result}")
    endif()
    message(STATUS "the installed solid_common and solid_gtk load, and bootstrap.prepare() registers "
        "the installed resources")
else()
    # -- The Qt frontend: the plugin is found through the installed _config.py alone ---------------
    # QML_IMPORT_PATH is not set (the environment is empty): the paths are the ones of _config.py. The
    # probe must not import libsolid before the plugin is loaded, or the extension would load
    # libsolid.so first and the run path of the plugin would not be exercised. QQmlComponent is a
    # QQmlApplicationEngine without the window: it loads QML offscreen and reports its errors.
    set(_script [==[
import sys
from pathlib import Path

app_python, app_id, prefix, plugin_library = sys.argv[1:5]
prefix = Path(prefix).resolve()
sys.path[:0] = [app_python]

from solid_qt import _config

if _config.APP_ID != app_id:
    sys.exit(f"application ID {_config.APP_ID!r}, expected {app_id!r}")
for name in ("QML_DIR", "LOCALE_DIR", "ICON_FILE", "DEFAULT_SETTINGS_FILE"):
    value = getattr(_config, name)
    if value is None or not Path(value).resolve().is_relative_to(prefix):
        sys.exit(f"{name} is {value!r}, not a path of the install")
    if not Path(value).exists():
        sys.exit(f"{name} does not exist")
if not (Path(_config.QML_DIR) / "Main.qml").is_file():
    sys.exit("QML_DIR holds no Main.qml")
if len(_config.QML_IMPORT_PATHS) != 2:
    sys.exit(f"QML_IMPORT_PATHS is {_config.QML_IMPORT_PATHS!r}")
for path in _config.QML_IMPORT_PATHS:
    if not Path(path).resolve().is_relative_to(prefix) or not Path(path).is_dir():
        sys.exit(f"the import path {path!r} is not a directory of the install")
if "libsolid" in sys.modules:
    sys.exit("libsolid was imported before the plugin")

from PySide6.QtCore import QObject, QUrl
from PySide6.QtGui import QGuiApplication
from PySide6.QtQml import QQmlComponent, QQmlEngine

application = QGuiApplication([])
engine = QQmlEngine()
for path in _config.QML_IMPORT_PATHS:
    engine.addImportPath(path)
component = QQmlComponent(engine)
component.setData(
    b"import QtQuick\nimport Solid.Viewer\nItem { SolidView { objectName: 'view' } }",
    QUrl("file:///probe.qml"),
)
if component.status() != QQmlComponent.Status.Ready:
    sys.exit("import Solid.Viewer failed: " + "; ".join(e.toString() for e in component.errors()))
item = component.create()
if item is None or item.findChild(QObject, "view") is None:
    sys.exit("SolidView was not created: " + "; ".join(e.toString() for e in component.errors()))
if engine.singletonInstance("Solid.Viewer", "SolidGraphics") is None:
    sys.exit("the singleton SolidGraphics is not registered")

# Both libraries come from the install: the plugin by the import path, libsolid by the run path
# of the plugin (no LD_LIBRARY_PATH, no earlier import of libsolid).
loaded = {}
for line in Path("/proc/self/maps").read_text().splitlines():
    parts = line.split(maxsplit=5)
    if len(parts) == 6 and ("/libsolid.so" in parts[5] or parts[5].endswith("/" + plugin_library)):
        loaded[Path(parts[5]).name.split(".so")[0]] = Path(parts[5]).resolve()
if sorted(loaded) != sorted(["libsolid", plugin_library.split(".so")[0]]):
    sys.exit(f"unexpected libraries: {loaded}")
outside = [str(path) for path in loaded.values() if not path.is_relative_to(prefix)]
if outside:
    sys.exit(f"libraries outside of the install: {outside}")
print(*sorted(map(str, loaded.values())), sep="\n")
del item, component, engine, application
]==])
    # QT_QPA_PLATFORM: no display. QML_DISABLE_DISK_CACHE: the cache is not an installed file.
    execute_process(
        COMMAND env -i GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096 ${_environment}
            QT_QPA_PLATFORM=offscreen QML_DISABLE_DISK_CACHE=1
            "${SOLID_TEST_VENV_PYTHON}" -I -B -c "${_script}"
            "${_app_python}" "${SOLID_APP_ID}" "${_prefix}" "${SOLID_QT_PLUGIN_LIBRARY}"
        WORKING_DIRECTORY "${SOLID_SCRATCH}"
        RESULT_VARIABLE _result
        OUTPUT_VARIABLE _output
        ERROR_VARIABLE _output)
    message("${_output}")
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR "the installed plugin does not load: ${_result}")
    endif()
    message(STATUS "import Solid.Viewer works offscreen from the install, with the import path of "
        "the installed _config.py, and loads the libsolid of the install")
endif()

# -- The installed launcher, on a copy that starts the interpreter of the test environment ---
set(_launcher "${_prefix}/${SOLID_BINDIR}/solid")
file(READ "${_launcher}" _text)
set(_system_exec "exec \"${SOLID_INSTALL_PYTHON}\" -P -m ${_package}")
string(FIND "${_text}" "${_system_exec}" _found)
if(_found EQUAL -1)
    message(FATAL_ERROR "${_launcher} does not start ${SOLID_INSTALL_PYTHON} with -P -m ${_package}")
endif()
string(REPLACE "${_system_exec}"
    "exec \"${SOLID_TEST_VENV_PYTHON}\" -P -m ${_package}" _copy "${_text}")
if(_copy STREQUAL _text)
    message(FATAL_ERROR "the interpreter of the launcher was not replaced")
endif()
set(_launcher_copy "${SOLID_SCRATCH}/solid-launcher")
file(WRITE "${_launcher_copy}" "${_copy}")
file(CHMOD "${_launcher_copy}" PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

# --help needs no display: GApplication (GTK) or argparse (Qt) answers before any window is made.
execute_process(
    COMMAND env -i ${_environment} "${_launcher_copy}" --help
    WORKING_DIRECTORY "${SOLID_SCRATCH}"
    RESULT_VARIABLE _result
    OUTPUT_VARIABLE _output
    ERROR_VARIABLE _errors)
message("${_output}${_errors}")
if(NOT _result EQUAL 0 OR NOT _output MATCHES "[Uu]sage:")
    message(FATAL_ERROR "the installed launcher does not answer --help: ${_result}")
endif()
message(STATUS "the installed launcher, on the interpreter of the test environment, answers --help")

# Nothing was written: not in the preferences, not in the installed tree.
solid_check_empty("$ENV{XDG_CONFIG_HOME}")
solid_check_empty("$ENV{XDG_STATE_HOME}")
file(GLOB_RECURSE _caches "${_prefix}/*/__pycache__/*")
if(_caches)
    message(FATAL_ERROR "the run left bytecode in the installed tree: ${_caches}")
endif()
