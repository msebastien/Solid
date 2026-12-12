# Static check of the translation template (label `i18n`): translations/solid.pot is committed,
# so it must follow the sources. The test regenerates it into the build tree and compares it with
# the committed one (cmake/CheckPotUpToDate.cmake); `cmake --build <build> --target solid-pot`
# updates the committed file.
find_program(SOLID_XGETTEXT xgettext)
find_program(SOLID_MSGCAT msgcat)

if(SOLID_XGETTEXT AND SOLID_MSGCAT)
    add_test(NAME pot.uptodate
        COMMAND ${CMAKE_COMMAND}
            "-DROOT=${PROJECT_SOURCE_DIR}"
            "-DXGETTEXT=${SOLID_XGETTEXT}"
            "-DMSGCAT=${SOLID_MSGCAT}"
            "-DVERSION=${PROJECT_VERSION}"
            "-DWORK=${CMAKE_CURRENT_BINARY_DIR}/pot"
            -P "${PROJECT_SOURCE_DIR}/cmake/CheckPotUpToDate.cmake")
    set_tests_properties(pot.uptodate PROPERTIES LABELS i18n)
else()
    message(STATUS "xgettext or msgcat not found: pot.uptodate is not registered")
endif()
