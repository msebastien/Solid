# Window tests: libsolid rendering from Python in real GTK4 and Qt Quick windows.
#
# Label `window`. These need a graphical session (Wayland and/or X11) and the toolkits' Python
# bindings (PyGObject with GTK4, PySide6). A test that finds no display or no toolkit is
# SKIPPED with its reason, and a skip is not a pass. ctest still exits with 0 when tests are
# skipped: the gate is `ctest -L window` AND an empty "The following tests did not run" list in
# its summary (--no-tests=error only catches a label that matches no test).
#
# Each app runs in its own subprocess with a hard timeout (see test_windows.py). No test runs the
# system interpreter: pytest runs in the virtual environment of the build (Python_EXECUTABLE, the
# project .venv), which has no toolkit, and the apps run in <build>/test-venv
# (cmake/SolidTestVenv.cmake), a virtual environment that sees the system packages. It is passed
# as SOLID_WINDOW_PYTHON, and test_windows.py rejects any other interpreter. The cells of a
# toolkit that the environment cannot import are not registered, with a warning.
if(CMAKE_CXX_FLAGS MATCHES "-fsanitize=[a-z,]*(address|thread|memory|leak)")
    message(STATUS "Sanitizer build: the window tests are not registered")
    return()
endif()

# No test runs the system interpreter, which is the default one of a build.
solid_python_is_venv("${Python_EXECUTABLE}" _solid_venv)
if(NOT _solid_venv)
    message(WARNING
        "${Python_EXECUTABLE} is not the interpreter of a virtual environment: run "
        "`uv sync --no-install-project` and configure with "
        "-DPython_EXECUTABLE=${PROJECT_SOURCE_DIR}/.venv/bin/python. The window tests are not "
        "registered.")
    return()
endif()

execute_process(
    COMMAND "${Python_EXECUTABLE}" -c "import pytest, numpy, pydantic"
    RESULT_VARIABLE _pytest_result
    OUTPUT_QUIET ERROR_QUIET)
if(NOT _pytest_result EQUAL 0)
    message(WARNING
        "pytest, numpy or pydantic is missing for ${Python_EXECUTABLE}: run "
        "`uv sync --no-install-project`. The window tests are not registered.")
    return()
endif()

# The environment of the apps and the toolkits it provides (cmake/SolidTestVenv.cmake). A toolkit
# that is missing leaves its cells out, so that no app ever falls back to a system interpreter.
set(_toolkit_gtk TRUE)
set(_toolkit_qt TRUE)
set(_toolkits gtk)
if(TARGET solid_qt_viewer)
    list(APPEND _toolkits qt)
endif()
foreach(_toolkit IN LISTS _toolkits)
    solid_test_venv_probe(${_toolkit} _problem)
    if(NOT _problem STREQUAL "")
        set(_toolkit_${_toolkit} FALSE)
        message(WARNING
            "The test virtual environment cannot run the ${_toolkit} window tests: ${_problem}. "
            "The ${_toolkit} window tests are not registered.")
    endif()
endforeach()

set(_cache_dir "${CMAKE_BINARY_DIR}/test-cache")
set(_tmp_dir "${CMAKE_BINARY_DIR}/test-tmp")
set(_pycache_dir "${CMAKE_BINARY_DIR}/test-pycache")
file(MAKE_DIRECTORY "${_cache_dir}" "${_tmp_dir}" "${_pycache_dir}")

set(_window_environment
    "${SOLID_PYTHON_ENVIRONMENT}"
    "SOLID_PYTHON_STAGING=${SOLID_PYTHON_STAGING}"
    "SOLID_APP_ID=${SOLID_APP_ID}"
    # The interpreter of the apps, and no user site-packages: the environment sees the system ones.
    "SOLID_WINDOW_PYTHON=${SOLID_TEST_VENV_PYTHON}"
    "PYTHONNOUSERSITE=1"
    "XDG_CACHE_HOME=${_cache_dir}"
    "TMPDIR=${_tmp_dir}"
    "PYTHONPYCACHEPREFIX=${_pycache_dir}")

# The frontends (SOLID_FRONTEND=gtk or qt): their packages are imported from the build tree.
if(TARGET solid_gtk_package)
    list(APPEND _window_environment
        "SOLID_COMMON_STAGING=${SOLID_COMMON_STAGING}"
        "SOLID_GTK_STAGING=${SOLID_GTK_STAGING}")
endif()
# The Qt application also needs its catalogs and its icon: the build tree's share directory goes
# in front of XDG_DATA_DIRS (test_windows.py does it, it cannot be written here).
if(TARGET solid_qt_package)
    list(APPEND _window_environment
        "SOLID_COMMON_STAGING=${SOLID_COMMON_STAGING}"
        "SOLID_QT_STAGING=${SOLID_QT_STAGING}"
        "SOLID_QT_DATA_DIR=${CMAKE_BINARY_DIR}/share")
endif()

# The Qt plugin (SOLID_FRONTEND=qt) is imported from the build tree: the Qt app adds this
# directory to the QML import path (`import Solid.Viewer`).
if(TARGET solid_qt_viewer)
    list(APPEND _window_environment "SOLID_QML_IMPORT_PATH=${SOLID_QML_IMPORT_PATH}")
endif()

# The pixel checks run anywhere (synthetic images): they are part of the gate.
add_test(NAME window.pixel_checks
    COMMAND "${Python_EXECUTABLE}" -m pytest "${CMAKE_CURRENT_SOURCE_DIR}/test_pixel_checks.py"
        -p no:cacheprovider --rootdir "${PROJECT_SOURCE_DIR}" -ra -q)
set_tests_properties(window.pixel_checks PROPERTIES
    LABELS window TIMEOUT 120 ENVIRONMENT "${_window_environment}")

# One ctest entry per cell of the matrix, so that each cell is reported (and can be skipped)
# separately.
set(_cells
    "gtk_window|wayland"
    "gtk_window|x11"
    "gtk_window|x11-scale2")
if(TARGET solid_gtk_package)
    list(APPEND _cells
        "gtk_app|wayland"
        "gtk_app|x11"
        "gtk_app|x11-scale2"
        "gtk_app_close|wayland"
        "gtk_app_loading|wayland"
        "gtk_app_loading|x11"
        "gtk_app_renderer|wayland-gl"
        "gtk_app_renderer|wayland-vulkan"
        "gtk_app_renderer|wayland-cairo"
        "gtk_app_renderer|x11-gl"
        "gtk_app_renderer|x11-vulkan"
        "gtk_app_renderer|x11-cairo"
        "gtk_app_user_disable|wayland-vulkan"
        "gtk_app_no_gl|wayland"
        "gtk_app_no_gl|x11"
        "gtk_app_prime|wayland-gl"
        "gtk_app_prime|wayland-vulkan"
        "gtk_app_prime|x11-gl"
        "gtk_app_prime|x11-vulkan")
endif()
# The Qt cells need the QML plugin of the build tree: a build without it (SOLID_FRONTEND=gtk)
# must not list them, not even as skipped.
if(TARGET solid_qt_viewer)
    list(APPEND _cells
        "qt_window|wayland"
        "qt_window|xcb"
        "qt_window|wayland-scale2"
        "qt_window|xcb-scale2")
endif()
# The real Qt application (needs the Python package, so not with -DSOLID_BUILD_PYTHON=OFF).
if(TARGET solid_qt_package)
    list(APPEND _cells
        "qt_app|wayland"
        "qt_app|xcb"
        "qt_app|xcb-scale2"
        "qt_app_close|wayland"
        "qt_app_processes|wayland"
        "qt_app_loading|wayland"
        "qt_app_loading|xcb")
endif()
# Optional: quick browsing through very large models, to check that the application stays
# responsive. They take about half a minute each and write hundreds of megabytes.
set(_switching_tests)
if(SOLID_SWITCHING_TESTS)
    foreach(_frontend IN ITEMS gtk qt)
        if(TARGET solid_${_frontend}_package AND _toolkit_${_frontend})
            foreach(_format IN ITEMS obj glb)
                list(APPEND _cells "${_frontend}_app_switching|wayland-${_format}")
                list(APPEND _switching_tests window.${_frontend}_app_switching.wayland-${_format})
            endforeach()
        endif()
    endforeach()
endif()
foreach(_cell IN LISTS _cells)
    string(REPLACE "|" ";" _parts "${_cell}")
    list(GET _parts 0 _function)
    list(GET _parts 1 _id)
    string(REGEX REPLACE "_.*" "" _cell_toolkit "${_function}")
    if(NOT _toolkit_${_cell_toolkit})
        continue()
    endif()
    string(REPLACE "_window" "" _toolkit "${_function}")
    add_test(NAME window.${_toolkit}.${_id}
        COMMAND "${Python_EXECUTABLE}" -m pytest
            "${CMAKE_CURRENT_SOURCE_DIR}/test_windows.py::test_${_function}[${_id}]"
            -p no:cacheprovider --rootdir "${PROJECT_SOURCE_DIR}" -ra -q)
    set_tests_properties(window.${_toolkit}.${_id} PROPERTIES
        LABELS window
        TIMEOUT 240
        # pytest reports a skipped test with exit status 0: make ctest report it as skipped.
        SKIP_REGULAR_EXPRESSION "[0-9]+ skipped"
        # Windows of different tests must not be on screen together.
        RUN_SERIAL TRUE
        ENVIRONMENT "${_window_environment}")
endforeach()
if(_switching_tests)
    # `ctest -L responsiveness` runs them alone.
    set_property(TEST ${_switching_tests} APPEND PROPERTY LABELS responsiveness)
    # test_windows.py skips them without this, also when pytest runs it directly.
    set_property(TEST ${_switching_tests} APPEND PROPERTY ENVIRONMENT "SOLID_SWITCHING_TESTS=1")
    # Above the time limit the test gives the application, for slow machines.
    set_tests_properties(${_switching_tests} PROPERTIES TIMEOUT 600)
endif()
