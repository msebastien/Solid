# Regenerates translations/solid.pot from translations/POTFILES.in. Run by the target
# solid-pot (cmake -P): the QML files of the Qt frontend need another xgettext language than the
# rest, so the list is split in two passes. The second one adds to the catalog of the first
# (--join-existing), which keeps a single header and the source references of both passes. The
# result is written to a temporary file and moved over solid.pot only when both passes succeed.
#
#   Python, GtkBuilder, metainfo: _("text"), translate("text"), ngettext("one", "many", n),
#     pgettext("context", "text"), _mark("text") (a message that is translated later)
#   A comment block that starts with "TRANSLATORS:", right above a message, goes to the
#   translators: the whole block, up to the message, so a note for developers must not follow it.
#   Any other comment of the code does not. In a GtkBuilder file, the attribute comments="..." is
#   always extracted: it is for the translators too.
#   QML (read as JavaScript):     Tr.i18n("text"), Tr.i18nc("context", "text"),
#     Tr.i18np("one", "%1 many", n)
#
# Required: XGETTEXT, ROOT, VERSION. Optional: OUTPUT, the catalog to write (default
# translations/solid.pot); cmake/CheckPotUpToDate.cmake sets it to compare with the committed one.
if(NOT DEFINED OUTPUT)
    set(OUTPUT "${ROOT}/translations/solid.pot")
endif()
file(STRINGS "${ROOT}/translations/POTFILES.in" _entries REGEX "^[^#]")
set(_other "")
set(_qml "")
foreach(_entry IN LISTS _entries)
    if(_entry MATCHES "\\.qml$")
        list(APPEND _qml "${_entry}")
    else()
        list(APPEND _other "${_entry}")
    endif()
endforeach()

cmake_path(GET OUTPUT PARENT_PATH _work)
cmake_path(GET OUTPUT FILENAME _name)
set(_tmp "${_work}/.${_name}")
file(MAKE_DIRECTORY "${_work}")
set(_common --from-code=UTF-8 --add-comments=TRANSLATORS: --sort-by-file --package-name=Solid
    "--package-version=${VERSION}")
execute_process(
    COMMAND "${XGETTEXT}" ${_common} --force-po
        --keyword=_ --keyword=_mark --keyword=translate --keyword=ngettext:1,2
        --keyword=pgettext:1c,2
        -o "${_tmp}" ${_other}
    WORKING_DIRECTORY "${ROOT}" RESULT_VARIABLE _result)
if(NOT _result EQUAL 0)
    file(REMOVE "${_tmp}")
    message(FATAL_ERROR "xgettext failed on the Python and UI files")
endif()

if(_qml)
    execute_process(
        COMMAND "${XGETTEXT}" ${_common} --join-existing -L JavaScript --keyword=
            --keyword=i18n:1 --keyword=i18nc:1c,2 --keyword=i18np:1,2
            -o "${_tmp}" ${_qml}
        WORKING_DIRECTORY "${ROOT}" RESULT_VARIABLE _result)
    if(NOT _result EQUAL 0)
        file(REMOVE "${_tmp}")
        message(FATAL_ERROR "xgettext failed on the QML files")
    endif()
endif()
file(RENAME "${_tmp}" "${OUTPUT}")
