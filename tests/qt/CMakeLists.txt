# Tests of the Qt plugin (SOLID_FRONTEND=qt). Headless: the offscreen Qt platform, no OpenGL,
# no window. The rendering of SolidView is covered by the window tests (tests/window).
find_package(GTest REQUIRED)
include(GoogleTest)

set(_cache_dir "${CMAKE_BINARY_DIR}/test-cache")
set(_tmp_dir "${CMAKE_BINARY_DIR}/test-tmp")
file(MAKE_DIRECTORY "${_cache_dir}" "${_tmp_dir}")

add_executable(solid_qt_tests main.cpp conversions_test.cpp file_chooser_portal_test.cpp view_test.cpp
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

# Static checks of the Qt application's data files (label `qt`): nothing graphical. They exist
# only when the application itself is built (the interpreter and the Python binding are there).
if(TARGET solid_qt_package)
    find_program(SOLID_DESKTOP_FILE_VALIDATE desktop-file-validate)
    find_program(SOLID_APPSTREAMCLI appstreamcli)
    find_program(SOLID_QMLLINT qmllint)

    if(SOLID_DESKTOP_FILE_VALIDATE)
        add_test(NAME qt.desktop_file
            COMMAND "${SOLID_DESKTOP_FILE_VALIDATE}" "${SOLID_DESKTOP_FILE}")
        set_tests_properties(qt.desktop_file PROPERTIES LABELS qt)
    else()
        message(STATUS "desktop-file-validate not found: qt.desktop_file is not registered")
    endif()

    if(SOLID_APPSTREAMCLI)
        add_test(NAME qt.metainfo
            COMMAND "${SOLID_APPSTREAMCLI}" validate --no-net "${SOLID_METAINFO_FILE}")
        set_tests_properties(qt.metainfo PROPERTIES LABELS qt)
    else()
        message(STATUS "appstreamcli not found: qt.metainfo is not registered")
    endif()

    add_test(NAME qt.potfiles
        COMMAND ${CMAKE_COMMAND}
            "-DROOT=${PROJECT_SOURCE_DIR}"
            "-DPOTFILES=${PROJECT_SOURCE_DIR}/translations/POTFILES.in"
            -P "${PROJECT_SOURCE_DIR}/cmake/CheckPotfiles.cmake")
    set_tests_properties(qt.potfiles PROPERTIES LABELS qt)

    # Syntax and type errors of the QML files, with the Kirigami modules and the plugin on the
    # import path. qmllint reports problems in its exit status.
    if(SOLID_QMLLINT)
        file(GLOB _qml_sources CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/src/qt/qml/*.qml")
        add_test(NAME qt.qmllint
            COMMAND "${SOLID_QMLLINT}"
                -I "${SOLID_QML_IMPORT_PATH}" -I "${SOLID_QT_QML_STAGING}"
                ${_qml_sources}
            WORKING_DIRECTORY "${SOLID_QT_QML_STAGING}")
        set_tests_properties(qt.qmllint PROPERTIES LABELS qt)
    else()
        message(STATUS "qmllint not found: qt.qmllint is not registered")
    endif()
endif()
