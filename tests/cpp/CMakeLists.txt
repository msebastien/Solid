find_package(GTest REQUIRED)
find_package(OpenGL COMPONENTS EGL GLX)
find_package(X11 REQUIRED)
include(GoogleTest)

# Tests must not write outside the build tree: caches (f3d, Mesa) and temporary files.
set(_cache_dir "${CMAKE_BINARY_DIR}/test-cache")
set(_tmp_dir "${CMAKE_BINARY_DIR}/test-tmp")
file(MAKE_DIRECTORY "${_cache_dir}" "${_tmp_dir}")

set(_test_environment
    "XDG_CACHE_HOME=${_cache_dir}"
    "TMPDIR=${_tmp_dir}"
    "UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1")
# VTK's thread pool (oneTBB) is not instrumented: ThreadSanitizer would report its work.
if(CMAKE_CXX_FLAGS MATCHES "-fsanitize=thread")
    list(APPEND _test_environment "VTK_SMP_BACKEND_IN_USE=Sequential")
endif()

function(solid_add_test_executable name)
    cmake_parse_arguments(ARG "" "PREFIX;LABEL" "SOURCES;LIBRARIES" ${ARGN})
    add_executable(${name} ${ARG_SOURCES} sanitizer_options.cpp render_thread_environment.cpp)
    target_link_libraries(${name} PRIVATE Solid::solid GTest::gtest_main ${ARG_LIBRARIES})
    target_compile_definitions(${name} PRIVATE
        SOLID_TEST_DATA_DIR="${PROJECT_SOURCE_DIR}/tests/data"
        SOLID_LSAN_SUPPRESSIONS="${PROJECT_SOURCE_DIR}/cmake/lsan.supp"
        SOLID_TSAN_SUPPRESSIONS="${PROJECT_SOURCE_DIR}/cmake/tsan.supp")
    solid_set_warnings(${name})
    gtest_discover_tests(${name}
        TEST_PREFIX "${ARG_PREFIX}"
        TEST_LIST ${name}_TESTS
        DISCOVERY_MODE PRE_TEST
        PROPERTIES
            LABELS "${ARG_LABEL}"
            TIMEOUT 300)
    # gtest_discover_tests() cannot forward a list as a property value, hence this script,
    # which ctest includes after the discovery one.
    set(_script "${CMAKE_CURRENT_BINARY_DIR}/${name}_environment.cmake")
    file(WRITE "${_script}"
        "if(${name}_TESTS)\n"
        "  set_tests_properties(\${${name}_TESTS} PROPERTIES ENVIRONMENT \"${_test_environment}\")\n"
        "endif()\n")
    set_property(DIRECTORY APPEND PROPERTY TEST_INCLUDE_FILES "${_script}")
endfunction()

# locale_test calls libf3d directly to prove that the locale hazard is real.
solid_add_test_executable(solid_unit_tests
    PREFIX "unit." LABEL unit
    SOURCES
        camera_math_test.cpp
        engine_open_test.cpp
        locale_test.cpp
        model_navigator_test.cpp
        render_settings_test.cpp
        runtime_test.cpp
    LIBRARIES f3d::libf3d)

# No GPU involved (headless engines only): this is the suite run under ThreadSanitizer. The
# private headers of libsolid are needed for the test hook of its render threads.
solid_add_test_executable(solid_viewer_tests
    PREFIX "viewer." LABEL viewer
    SOURCES viewer_test.cpp)
target_include_directories(solid_viewer_tests PRIVATE "${PROJECT_SOURCE_DIR}/libsolid/src")

set(_gpu_sources gpu_engine_test.cpp)
set(_gpu_libraries "")
if(TARGET OpenGL::EGL)
    list(APPEND _gpu_sources gpu_external_test.cpp)
    set(_gpu_libraries OpenGL::EGL)
else()
    message(STATUS "EGL development files not found: external context tests disabled")
endif()
solid_add_test_executable(solid_gpu_tests
    PREFIX "gpu." LABEL gpu
    SOURCES ${_gpu_sources}
    LIBRARIES ${_gpu_libraries})
target_include_directories(solid_gpu_tests PRIVATE "${PROJECT_SOURCE_DIR}/libsolid/src")

# libsolid's private OpenGL code, which libsolid hides: linked from its object library. With
# EGL on a headless display, and with GLX when there is an X server (skipped without DISPLAY).
solid_add_test_executable(solid_internal_tests
    PREFIX "gpu.internal." LABEL gpu
    SOURCES
        frame_ring_test.cpp
        gl_toolkit_egl.cpp
        gl_toolkit_glx.cpp
        shared_gl_context_test.cpp
    LIBRARIES solid_internal OpenGL::EGL OpenGL::GLX X11::X11)

# A Viewer drawing for a toolkit context on its render thread, with the same stand-in toolkits.
# The prefix matches `ctest -R viewer`, which the sanitizer builds run.
solid_add_test_executable(solid_viewer_gpu_tests
    PREFIX "gpu.viewer." LABEL gpu
    SOURCES
        viewer_gpu_test.cpp
        gl_toolkit_egl.cpp
        gl_toolkit_glx.cpp
    LIBRARIES solid_internal OpenGL::EGL OpenGL::GLX X11::X11)
