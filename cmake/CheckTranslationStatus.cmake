# Fails when translations/STATUS.md is out of date: regenerates it (the code of
# cmake/TranslationStatus.cmake, into WORK) and compares it with the committed file.
#
# Required: ROOT, MSGMERGE, MSGFMT, WORK (a directory for the temporary files).
set(OUTPUT "${WORK}/STATUS.md")
include("${CMAKE_CURRENT_LIST_DIR}/TranslationStatus.cmake")

file(READ "${ROOT}/translations/STATUS.md" _committed)
file(READ "${OUTPUT}" _fresh)
if(NOT _committed STREQUAL _fresh)
    find_program(_diff diff)
    set(_changes "")
    if(_diff)
        execute_process(
            COMMAND "${_diff}" -u "${ROOT}/translations/STATUS.md" "${OUTPUT}"
            OUTPUT_VARIABLE _changes)
        string(SUBSTRING "${_changes}" 0 4000 _changes)
    endif()
    message(FATAL_ERROR
        "translations/STATUS.md is out of date: run `cmake --build <build> --target "
        "solid-translation-status` and commit it.\n(committed on the left, regenerated on the "
        "right)\n${_changes}")
endif()
message(STATUS "translations/STATUS.md is up to date")
