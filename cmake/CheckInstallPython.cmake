# Run by `cmake --install` before anything is copied (see SolidInstallScope.cmake): refuses a
# build tree whose installed Python package would not work. Nothing runs an interpreter here: the
# answers were collected when the tree was configured (SolidInstallPython.cmake).
#
# Input: SOLID_VENV_BUILD (what ties the tree to a virtual environment, or ""),
# SOLID_INSTALL_PYTHON, SOLID_INSTALL_PYTHON_PROBLEM (or ""), and the environment variable
# SOLID_INSTALL_ALLOW_VENV_BUILD: set to 1 by tests/install only, whose trees are built with the
# development environment. It lifts the first refusal, never the second.
cmake_policy(VERSION 3.28)

if(NOT "${SOLID_VENV_BUILD}" STREQUAL ""
        AND NOT "$ENV{SOLID_INSTALL_ALLOW_VENV_BUILD}" STREQUAL "1")
    list(JOIN SOLID_VENV_BUILD ", " _solid_venv_build)
    message(FATAL_ERROR
        "Solid: nothing was installed. This build tree was built with a virtual environment "
        "(${_solid_venv_build}), and an install uses the system Python only. Configure it again "
        "with --fresh, without -DPython_EXECUTABLE (nor an interpreter or a nanobind of a "
        "virtual environment), then build and install.")
endif()
if(NOT "${SOLID_INSTALL_PYTHON_PROBLEM}" STREQUAL "")
    message(FATAL_ERROR
        "Solid: nothing was installed. SOLID_INSTALL_PYTHON=${SOLID_INSTALL_PYTHON} cannot run "
        "an installed Solid: ${SOLID_INSTALL_PYTHON_PROBLEM}. Install the missing system "
        "packages or pass -DSOLID_INSTALL_PYTHON=<system interpreter>, then configure again.")
endif()
