# The GTK frontend installed into <build>/test-install (made by test_local.cmake) runs. Nothing
# here runs the system interpreter: the probes and the copy of the launcher use the interpreter of
# <build>/test-venv, a virtual environment that sees the system toolkits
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
if(NOT EXISTS "${_app_python}/solid_gtk/_config.py")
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

# -- The modules of the install, with the paths of the install ------------------------------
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

# -- The installed launcher, on a copy that starts the interpreter of the test environment ---
set(_launcher "${_prefix}/${SOLID_BINDIR}/solid")
file(READ "${_launcher}" _text)
set(_system_exec "exec \"${SOLID_INSTALL_PYTHON}\" -P -m solid_gtk")
string(FIND "${_text}" "${_system_exec}" _found)
if(_found EQUAL -1)
    message(FATAL_ERROR "${_launcher} does not start ${SOLID_INSTALL_PYTHON} with -P -m solid_gtk")
endif()
string(REPLACE "${_system_exec}"
    "exec \"${SOLID_TEST_VENV_PYTHON}\" -P -m solid_gtk" _copy "${_text}")
if(_copy STREQUAL _text)
    message(FATAL_ERROR "the interpreter of the launcher was not replaced")
endif()
set(_launcher_copy "${SOLID_SCRATCH}/solid-launcher")
file(WRITE "${_launcher_copy}" "${_copy}")
file(CHMOD "${_launcher_copy}" PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

# --help needs no display: GApplication answers before the window is made.
execute_process(
    COMMAND env -i ${_environment} "${_launcher_copy}" --help
    WORKING_DIRECTORY "${SOLID_SCRATCH}"
    RESULT_VARIABLE _result
    OUTPUT_VARIABLE _output
    ERROR_VARIABLE _errors)
message("${_output}${_errors}")
if(NOT _result EQUAL 0 OR NOT _output MATCHES "Usage:")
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
