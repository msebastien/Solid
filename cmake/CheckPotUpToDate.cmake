# Fails when translations/solid.pot is out of date: regenerates the catalog from the sources (the
# code of cmake/UpdatePot.cmake, into WORK) and compares it with the committed one.
#
# Only what a translator sees is compared: the messages, their contexts, plural forms, flags and
# the comments for translators (those that start with "TRANSLATORS:", see UpdatePot.cmake). The
# source references (#:) and the order are not: an edit that only moves a string to another line,
# or above another string, does not need a new catalog. The header lines that change by
# themselves (the creation date, the version) are left out too. Obsolete entries (#~) are an
# error: a template has none.
#
# Required: ROOT, XGETTEXT, MSGCAT, VERSION, WORK (a directory for the temporary files).
set(OUTPUT "${WORK}/fresh.pot")
include("${CMAKE_CURRENT_LIST_DIR}/UpdatePot.cmake")

function(_normalize input output)
    execute_process(
        COMMAND "${MSGCAT}" --no-location --sort-output --width=200 -o "${output}.tmp" "${input}"
        RESULT_VARIABLE _result ERROR_VARIABLE _errors)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR "msgcat failed on ${input}: ${_errors}")
    endif()
    file(READ "${output}.tmp" _text)
    string(REGEX REPLACE "\"(POT-Creation-Date|Project-Id-Version): [^\n]*\n" "" _text "${_text}")
    file(WRITE "${output}" "${_text}")
    file(REMOVE "${output}.tmp")
endfunction()

file(READ "${ROOT}/translations/solid.pot" _raw)
if(_raw MATCHES "(^|\n)#~ ")
    message(FATAL_ERROR "translations/solid.pot has obsolete entries (#~): a template has none, "
        "run `cmake --build <build> --target solid-pot` and commit it.")
endif()

_normalize("${ROOT}/translations/solid.pot" "${WORK}/committed.norm.pot")
_normalize("${OUTPUT}" "${WORK}/fresh.norm.pot")

file(READ "${WORK}/committed.norm.pot" _committed)
file(READ "${WORK}/fresh.norm.pot" _fresh)
if(NOT _committed STREQUAL _fresh)
    find_program(_diff diff)
    set(_changes "")
    if(_diff)
        execute_process(
            COMMAND "${_diff}" -u "${WORK}/committed.norm.pot" "${WORK}/fresh.norm.pot"
            OUTPUT_VARIABLE _changes)
        string(SUBSTRING "${_changes}" 0 4000 _changes)
    endif()
    message(FATAL_ERROR
        "translations/solid.pot is out of date: run `cmake --build <build> --target solid-pot` "
        "and commit it.\n(committed on the left, regenerated on the right)\n${_changes}")
endif()
message(STATUS "translations/solid.pot is up to date")
