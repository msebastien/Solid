# The Python modules that an installed Solid imports come from the system, as they will for a
# user: the test virtual environment (cmake/SolidTestVenv.cmake) sees the system site-packages, and
# nothing else may supply them. A module that is missing fails the test, and so does one that
# resolves into the virtual environment itself or into the user site-packages: the tests would
# pass here while the installed application, which runs the system interpreter, could not import
# it. Nothing here runs the system interpreter, and nothing is imported (only located).
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")

solid_test_setup(system_modules)
if(SOLID_TEST_VENV_PYTHON STREQUAL "")
    message(FATAL_ERROR "there is no test virtual environment")
endif()

set(_modules numpy pydantic)
if(SOLID_FRONTEND STREQUAL "gtk")
    list(APPEND _modules gi)
elseif(SOLID_FRONTEND STREQUAL "qt")
    list(APPEND _modules PySide6)
endif()

set(_script [==[
import importlib.util
import site
import sys
from pathlib import Path

venv, base = Path(sys.prefix).resolve(), Path(sys.base_prefix).resolve()
if venv == base:
    sys.exit(f"{sys.executable} is not the interpreter of a virtual environment")
user = Path(site.getusersitepackages()).resolve()
problems = []
for name in sys.argv[1:]:
    try:
        spec = importlib.util.find_spec(name)
    except (ImportError, ValueError):
        spec = None
    if spec is None or spec.origin is None:
        problems.append(f"{name} is missing: install it with the system package manager")
        continue
    origin = Path(spec.origin).resolve()
    if origin.is_relative_to(venv):
        problems.append(f"{name} comes from the test environment itself ({origin}), not the system")
    elif origin.is_relative_to(user):
        problems.append(f"{name} comes from the user site-packages ({origin}), not the system")
    elif not origin.is_relative_to(base):
        problems.append(f"{name} comes from {origin}, outside of {base}")
    else:
        print(f"{name}: {origin}")
if problems:
    sys.exit("\n".join(problems))
]==])
execute_process(
    COMMAND env -i
        "HOME=$ENV{HOME}"
        PYTHONNOUSERSITE=1
        "${SOLID_TEST_VENV_PYTHON}" -I -B -c "${_script}" ${_modules}
    WORKING_DIRECTORY "${SOLID_SCRATCH}"
    RESULT_VARIABLE _result
    OUTPUT_VARIABLE _output
    ERROR_VARIABLE _output)
message("${_output}")
if(NOT _result EQUAL 0)
    message(FATAL_ERROR "the system does not provide every module the application imports")
endif()
message(STATUS "${_modules} come from the system packages")
