# pytest suites of the Python binding, run through ctest with the environment libsolid needs.
if(CMAKE_CXX_FLAGS MATCHES "-fsanitize=[a-z,]*(address|thread|memory|leak)")
    # An extension built with ASan/TSan/MSan cannot be loaded by an unsanitized interpreter
    # without LD_PRELOAD of the sanitizer runtime, which the project does not use.
    # UndefinedBehaviorSanitizer alone links its runtime into the extension and is supported.
    message(STATUS "Sanitizer build: the Python tests are not registered")
    return()
endif()

# No test runs the system interpreter, which is the default one of a build.
solid_python_is_venv("${Python_EXECUTABLE}" _solid_venv)
if(NOT _solid_venv)
    message(WARNING
        "${Python_EXECUTABLE} is not the interpreter of a virtual environment: run "
        "`uv sync --no-install-project` and configure with "
        "-DPython_EXECUTABLE=${PROJECT_SOURCE_DIR}/.venv/bin/python. The Python tests are not "
        "registered.")
    return()
endif()

execute_process(
    COMMAND "${Python_EXECUTABLE}" -c "import pytest, numpy"
    RESULT_VARIABLE _pytest_result
    OUTPUT_QUIET ERROR_QUIET)
if(NOT _pytest_result EQUAL 0)
    message(WARNING
        "pytest or numpy is missing for ${Python_EXECUTABLE}: run `uv sync --no-install-project`. "
        "The Python tests are not registered.")
    return()
endif()

# Caches (f3d, Mesa) and temporary files must stay inside the build tree.
set(_cache_dir "${CMAKE_BINARY_DIR}/test-cache")
set(_tmp_dir "${CMAKE_BINARY_DIR}/test-tmp")
set(_pycache_dir "${CMAKE_BINARY_DIR}/test-pycache")
file(MAKE_DIRECTORY "${_cache_dir}" "${_tmp_dir}" "${_pycache_dir}")

set(_python_tests
    test_import
    test_runtime
    test_navigator
    test_filenames
    test_settings
    test_viewer_settings
    test_solid_common
    test_app_state
    test_engine
    test_viewer
    test_lifetime
    test_stubs)

# The frontends' toolkit-free logic and their tests (solid_common serves both frontends).
set(_python_path "${SOLID_PYTHON_STAGING}:${SOLID_COMMON_STAGING}")
if(SOLID_FRONTEND STREQUAL "gtk")
    list(APPEND _python_tests test_gestures test_gtk_opengl)
    set(_python_path "${_python_path}:${SOLID_GTK_STAGING}")
elseif(SOLID_FRONTEND STREQUAL "qt")
    # solid_qt imports no Qt unless a Qt module is imported explicitly, so these run in the venv.
    list(APPEND _python_tests test_qt_input test_qt_options)
    set(_python_path "${_python_path}:${SOLID_QT_STAGING}")
endif()

foreach(_test IN LISTS _python_tests)
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${_test}.py")
        continue()
    endif()
    add_test(NAME python.${_test}
        COMMAND "${Python_EXECUTABLE}" -m pytest
            "${CMAKE_CURRENT_SOURCE_DIR}/${_test}.py"
            -p no:cacheprovider --rootdir "${PROJECT_SOURCE_DIR}" -ra -q)
    set_tests_properties(python.${_test} PROPERTIES
        LABELS python
        TIMEOUT 600
        ENVIRONMENT
            "${SOLID_PYTHON_ENVIRONMENT};PYTHONPATH=${_python_path};XDG_CONFIG_HOME=${_cache_dir}/config;XDG_STATE_HOME=${_cache_dir}/state;SOLID_PYTHON_STAGING=${SOLID_PYTHON_STAGING};SOLID_APP_ID=${SOLID_APP_ID};SOLID_FRONTEND=${SOLID_FRONTEND};UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1;XDG_CACHE_HOME=${_cache_dir};TMPDIR=${_tmp_dir};PYTHONPYCACHEPREFIX=${_pycache_dir}")
endforeach()
