# The Python package installed into <build>/test-install (made by test_local.cmake) imports and
# initializes in a clean environment: no variable but the ones listed, and in particular no
# PYTHONPATH nor LD_LIBRARY_PATH. Run by SOLID_IMPORT_PYTHON: the interpreter of the virtual
# environment of a development tree, else the test environment (the system packages).
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")

solid_unsafe_without_destdir(_unsafe)
if(_unsafe)
    message(STATUS "SOLID_SKIP: no install to use, ${_unsafe}")
    return()
endif()
solid_test_setup(import)
set(_prefix "${SOLID_BINARY_DIR}/test-install")
set(_packages "${_prefix}/${SOLID_PYTHONDIR}")
if(NOT EXISTS "${_packages}/libsolid/__init__.py")
    message(FATAL_ERROR "${_prefix} holds no install: run the test install.local first")
endif()

# -I ignores PYTHONPATH: the installed directory is the only addition to sys.path. -B: a
# __pycache__ would be an unexpected file for the tests that list the tree.
set(_script [==[
import sys
from pathlib import Path

packages, prefix = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve()
sys.path.insert(0, str(packages))

import libsolid

libsolid.Runtime.initialize()
if not libsolid.Runtime.is_initialized():
    sys.exit("the runtime is not initialized")
if not Path(libsolid.__file__).resolve().is_relative_to(packages):
    sys.exit(f"imported {libsolid.__file__}, not the installed package")
loaded = {
    Path(line.split(maxsplit=5)[5]).resolve()
    for line in Path("/proc/self/maps").read_text().splitlines()
    if "/libsolid.so" in line or "/libsolid/_core." in line
}
outside = [str(path) for path in loaded if not path.is_relative_to(prefix)]
if outside or len(loaded) != 2:
    sys.exit(f"unexpected libraries of libsolid: {sorted(map(str, loaded))}")
print(libsolid.__file__, *sorted(map(str, loaded)), sep="\n")
]==])
execute_process(
    COMMAND env -i
        GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096
        "HOME=$ENV{HOME}"
        "XDG_CONFIG_HOME=$ENV{XDG_CONFIG_HOME}"
        "XDG_DATA_HOME=$ENV{XDG_DATA_HOME}"
        "XDG_STATE_HOME=$ENV{XDG_STATE_HOME}"
        "XDG_CACHE_HOME=$ENV{XDG_CACHE_HOME}"
        "XDG_RUNTIME_DIR=$ENV{XDG_RUNTIME_DIR}"
        "TMPDIR=$ENV{TMPDIR}"
        "${SOLID_IMPORT_PYTHON}" -I -B -c "${_script}" "${_packages}" "${_prefix}"
    WORKING_DIRECTORY "${SOLID_SCRATCH}"
    COMMAND_ECHO NONE
    RESULT_VARIABLE _result
    OUTPUT_VARIABLE _output
    ERROR_VARIABLE _output)
message("${_output}")
if(NOT _result EQUAL 0)
    message(FATAL_ERROR "the installed libsolid package does not import: ${_result}")
endif()
message(STATUS "import libsolid and Runtime.initialize() work from ${_packages}")
