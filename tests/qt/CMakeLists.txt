# Tests of the Qt plugin (SOLID_FRONTEND=qt). Headless: the offscreen Qt platform, no OpenGL,
# no window. The rendering of SolidView is covered by the window tests (tests/window).
find_package(GTest REQUIRED)
include(GoogleTest)

set(_cache_dir "${CMAKE_BINARY_DIR}/test-cache")
set(_tmp_dir "${CMAKE_BINARY_DIR}/test-tmp")
file(MAKE_DIRECTORY "${_cache_dir}" "${_tmp_dir}")

add_executable(solid_qt_tests main.cpp conversions_test.cpp view_test.cpp
    ../cpp/sanitizer_options.cpp)
target_link_libraries(solid_qt_tests PRIVATE solid_qt_viewer GTest::gtest)
target_compile_definitions(solid_qt_tests PRIVATE
    SOLID_TEST_DATA_DIR="${PROJECT_SOURCE_DIR}/tests/data"
    SOLID_QML_IMPORT_PATH="${SOLID_QML_IMPORT_PATH}"
    SOLID_LSAN_SUPPRESSIONS="${PROJECT_SOURCE_DIR}/cmake/lsan.supp"
    SOLID_TSAN_SUPPRESSIONS="${PROJECT_SOURCE_DIR}/cmake/tsan.supp")
solid_set_warnings(solid_qt_tests)

gtest_discover_tests(solid_qt_tests
    TEST_PREFIX "qt."
    TEST_LIST solid_qt_tests_TESTS
    DISCOVERY_MODE PRE_TEST
    PROPERTIES
        LABELS qt
        TIMEOUT 120)
set(_script "${CMAKE_CURRENT_BINARY_DIR}/solid_qt_tests_environment.cmake")
file(WRITE "${_script}"
    "if(solid_qt_tests_TESTS)\n"
    "  set_tests_properties(\${solid_qt_tests_TESTS} PROPERTIES ENVIRONMENT "
    "\"QT_QPA_PLATFORM=offscreen;QML_DISABLE_DISK_CACHE=1;XDG_CACHE_HOME=${_cache_dir};"
    "TMPDIR=${_tmp_dir};XDG_RUNTIME_DIR=${_tmp_dir};UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1\")\n"
    "endif()\n")
set_property(DIRECTORY APPEND PROPERTY TEST_INCLUDE_FILES "${_script}")
