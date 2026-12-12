cmake_minimum_required(VERSION 3.28)

project(Solid
    VERSION 0.1.0
    DESCRIPTION "Native 3D model viewer powered by libf3d"
    LANGUAGES CXX)

# The SONAME version of libsolid (libsolid.so.<SOLID_SOVERSION>): an integer, bumped by one on
# every change that breaks the binary interface of libsolid/include/solid/ (a removed or changed
# exported symbol, a changed layout or vtable), and by nothing else. It is independent of the
# project version: a 0.x library breaks its ABI between releases, and an addition does not need a
# bump. Inline and template code of the public headers is compiled into the consumers: a change
# that the exported symbols do not show can still break them, so judge it by hand.
set(SOLID_SOVERSION 0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

option(SOLID_BUILD_PYTHON "Build the nanobind Python module" OFF)
option(SOLID_BUILD_TESTS "Build the test suites" OFF)
option(SOLID_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(SOLID_SWITCHING_TESTS "Register the optional responsiveness tests of model switching" OFF)

set(SOLID_FRONTEND "none" CACHE STRING "Graphical frontend to build: gtk, qt or none")
set_property(CACHE SOLID_FRONTEND PROPERTY STRINGS gtk qt none)
if(NOT SOLID_FRONTEND MATCHES "^(gtk|qt|none)$")
    message(FATAL_ERROR "SOLID_FRONTEND must be 'gtk', 'qt' or 'none' (got '${SOLID_FRONTEND}')")
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(SolidWarnings)

# -- Application identity ------------------------------------------------------------------
# One identifier drives the application name, the resource prefix, the icon, the names of the
# desktop and metainfo files of whichever frontend is built, and the application directories
# (configuration, state, cache and share). Change it here only.
set(SOLID_APP_ID "io.github.msebastien.Solid" CACHE STRING "Reverse-DNS application ID")
if(NOT SOLID_APP_ID MATCHES "^[A-Za-z_][A-Za-z0-9_-]*(\\.[A-Za-z_][A-Za-z0-9_-]*)+$")
    message(FATAL_ERROR "SOLID_APP_ID '${SOLID_APP_ID}' is not a reverse-DNS identifier")
endif()
string(REPLACE "." "/" _app_path "${SOLID_APP_ID}")
set(SOLID_RESOURCE_PREFIX "/${_app_path}" CACHE INTERNAL "Resource base path")

find_package(f3d 4.0 QUIET COMPONENTS library)
if(NOT f3d_FOUND)
    message(FATAL_ERROR
        "libf3d >= 4.0 was not found: install your distribution's `f3d` package "
        "(provides headers + CMake config)")
endif()
message(STATUS "Found f3d ${f3d_VERSION} (${f3d_DIR})")

# Install rules (AGENTS.md section 7), before any add_subdirectory(): the rule that decides where
# `cmake --install` writes must run first.
include(SolidInstallDirs)
include(SolidInstallPython)
include(SolidInstallScope)
include(SolidInstallApp)
include(SolidTestVenv)
# The interpreter of an install, which also builds by default. The wheel keeps its own.
if(SOLID_BUILD_PYTHON AND NOT SKBUILD)
    solid_configure_install_python()
endif()
solid_install_scope()

add_subdirectory(libsolid)

if(SOLID_BUILD_PYTHON AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/libsolid/python/CMakeLists.txt")
    add_subdirectory(libsolid/python)
endif()

# Shared by both frontends and by their tests.
if(SOLID_BUILD_PYTHON)
    add_subdirectory(src/common)
endif()

# The Qt6 + Kirigami frontend: the C++ QML plugin (the only C++ GUI code) and the Python
# application. GTK or no frontend never needs Qt. After src/common, whose staging it uses.
if(SOLID_FRONTEND STREQUAL "qt")
    add_subdirectory(src/qt)
endif()

# The GTK4 + libadwaita frontend is Python only: configuring it only probes the Python
# interpreter for PyGObject (no -dev package). It never needs Qt.
if(SOLID_FRONTEND STREQUAL "gtk")
    add_subdirectory(src/gtk)
endif()

# After every directory that chooses an interpreter or finds nanobind, before the tests that use
# its result.
solid_write_install_check()

if(SOLID_BUILD_TESTS)
    enable_testing()
    # The environment of the tests that need the toolkits (window apps, installed frontends): no
    # test runs the system interpreter. It needs SOLID_INSTALL_PYTHON, so a Python build.
    if(SOLID_BUILD_PYTHON AND NOT SKBUILD)
        solid_configure_test_venv()
    endif()
    add_subdirectory(tests/cpp)
    if(NOT SOLID_FRONTEND STREQUAL "none")
        add_subdirectory(tests/i18n) # the targets that its hints name belong to the frontends
    endif()
    if(SOLID_FRONTEND STREQUAL "qt")
        add_subdirectory(tests/qt)
    endif()
    if(SOLID_BUILD_PYTHON AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/python/CMakeLists.txt")
        add_subdirectory(tests/python)
    endif()
    if(SOLID_FRONTEND STREQUAL "gtk")
        add_subdirectory(tests/gtk)
    endif()
    if(SOLID_BUILD_PYTHON AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/window/CMakeLists.txt")
        add_subdirectory(tests/window)
    endif()
    # The wheel has its own install rules, which these tests do not cover.
    if(NOT SKBUILD)
        add_subdirectory(tests/install)
    endif()
endif()
if(SOLID_SWITCHING_TESTS AND NOT (SOLID_BUILD_TESTS AND SOLID_BUILD_PYTHON
                                  AND NOT SOLID_FRONTEND STREQUAL "none"))
    message(WARNING "SOLID_SWITCHING_TESTS registers no test: it needs SOLID_BUILD_TESTS=ON, "
                    "SOLID_BUILD_PYTHON=ON and SOLID_FRONTEND=gtk or qt.")
endif()

# Last: it lists what all the rules above installed.
solid_install_manifests()
