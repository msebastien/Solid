# Static checks of the translation files (label `i18n`). translations/solid.pot is committed,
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

# translations/STATUS.md, the completion of each language, is committed too: the test regenerates
# it (cmake/CheckTranslationStatus.cmake). `solid-translation-status` updates the committed file.
find_program(SOLID_MSGFMT msgfmt)
find_program(SOLID_MSGMERGE msgmerge)

if(SOLID_MSGFMT AND SOLID_MSGMERGE)
    add_test(NAME translations.status
        COMMAND ${CMAKE_COMMAND}
            "-DROOT=${PROJECT_SOURCE_DIR}"
            "-DMSGMERGE=${SOLID_MSGMERGE}"
            "-DMSGFMT=${SOLID_MSGFMT}"
            "-DWORK=${CMAKE_CURRENT_BINARY_DIR}/status"
            -P "${PROJECT_SOURCE_DIR}/cmake/CheckTranslationStatus.cmake")
    set_tests_properties(translations.status PROPERTIES LABELS i18n)
else()
    message(STATUS "msgfmt or msgmerge not found: translations.status is not registered")
endif()
