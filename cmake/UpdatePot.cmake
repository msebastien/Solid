# Regenerates translations/po/solid.pot from translations/po/POTFILES.in. Run by the target
# solid-pot (cmake -P): the QML files of the Qt frontend need another xgettext language than the
# rest, so the list is split in two passes whose catalogs are merged. msgcat is run without
# --use-first: it would keep one occurrence of the messages that both passes found and drop the
# source references of the other (there are no translations whose text could conflict).
#
#   Python, GtkBuilder, metainfo: _("text"), translate("text"), ngettext("one", "many", n),
#     _mark("text") (a message that is translated later)
#   QML (read as JavaScript):     Tr.i18n("text"), Tr.i18nc("context", "text"),
#     Tr.i18np("one", "%1 many", n)
#
# Required: XGETTEXT, MSGCAT, ROOT, VERSION.
file(STRINGS "${ROOT}/translations/po/POTFILES.in" _entries REGEX "^[^#]")
set(_other "")
set(_qml "")
foreach(_entry IN LISTS _entries)
    if(_entry MATCHES "\\.qml$")
        list(APPEND _qml "${_entry}")
    else()
        list(APPEND _other "${_entry}")
    endif()
endforeach()

set(_work "${ROOT}/translations/po")
set(_common --from-code=UTF-8 --add-comments --package-name=Solid "--package-version=${VERSION}")
execute_process(
    COMMAND "${XGETTEXT}" ${_common}
        --keyword=_ --keyword=_mark --keyword=translate --keyword=ngettext:1,2
        -o "${_work}/.solid-main.pot" ${_other}
    WORKING_DIRECTORY "${ROOT}" RESULT_VARIABLE _result)
if(NOT _result EQUAL 0)
    message(FATAL_ERROR "xgettext failed on the Python and UI files")
endif()

if(_qml)
    execute_process(
        COMMAND "${XGETTEXT}" ${_common} -L JavaScript --keyword=
            --keyword=i18n:1 --keyword=i18nc:1c,2 --keyword=i18np:1,2
            -o "${_work}/.solid-qml.pot" ${_qml}
        WORKING_DIRECTORY "${ROOT}" RESULT_VARIABLE _result)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR "xgettext failed on the QML files")
    endif()
    execute_process(
        COMMAND "${MSGCAT}" --sort-by-file
            -o "${_work}/solid.pot" "${_work}/.solid-main.pot" "${_work}/.solid-qml.pot"
        WORKING_DIRECTORY "${ROOT}" RESULT_VARIABLE _result)
    file(REMOVE "${_work}/.solid-main.pot" "${_work}/.solid-qml.pot")
else()
    file(RENAME "${_work}/.solid-main.pot" "${_work}/solid.pot")
    set(_result 0)
endif()
if(NOT _result EQUAL 0)
    message(FATAL_ERROR "msgcat failed")
endif()
