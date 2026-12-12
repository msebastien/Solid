# Fails when a file listed in translations/POTFILES.in does not exist, or when a source file
# of either frontend or of solid_common that holds translatable strings is not listed: _("..."),
# _mark("...") or translatable="yes" (Python and GtkBuilder), Tr.i18n*( (QML). Only the GTK desktop
# entry is listed (the Qt one has the same messages), so the translated keys of the Qt entry must
# equal those of the GTK entry, or the Qt entry would silently stay in English.
file(STRINGS "${POTFILES}" _listed REGEX "^[^#]")
foreach(_entry IN LISTS _listed)
    if(NOT EXISTS "${ROOT}/${_entry}")
        message(FATAL_ERROR "POTFILES.in lists ${_entry}, which does not exist")
    endif()
endforeach()
file(GLOB_RECURSE _candidates
    "${ROOT}/src/gtk/solid_gtk/*.py" "${ROOT}/src/gtk/data/ui/*.ui" "${ROOT}/src/common/solid_common/*.py"
    "${ROOT}/src/qt/solid_qt/*.py" "${ROOT}/src/qt/qml/*.qml")
list(FILTER _candidates EXCLUDE REGEX "/Tr\\.qml$") # defines Tr.i18n, holds no message
foreach(_path IN LISTS _candidates)
    file(READ "${_path}" _text)
    if(_text MATCHES "translatable=\"yes\"" OR _text MATCHES "[^a-zA-Z_.]_\\([\"']"
        OR _text MATCHES "[^a-zA-Z_.]_mark\\([\"']" OR _text MATCHES "Tr\\.i18n[cp]?\\(")
        file(RELATIVE_PATH _relative "${ROOT}" "${_path}")
        if(NOT _relative IN_LIST _listed)
            message(FATAL_ERROR "${_relative} has translatable strings but is not in POTFILES.in")
        endif()
    endif()
endforeach()

file(READ "${ROOT}/src/gtk/data/app.desktop.in" _gtk_desktop)
file(READ "${ROOT}/src/qt/data/app.desktop.in" _qt_desktop)
foreach(_key IN ITEMS Name GenericName Comment Keywords)
    set(_gtk_line "")
    set(_qt_line "")
    if(_gtk_desktop MATCHES "(^|\n)(${_key}=[^\n]*)\n")
        set(_gtk_line "${CMAKE_MATCH_2}")
    endif()
    if(_qt_desktop MATCHES "(^|\n)(${_key}=[^\n]*)\n")
        set(_qt_line "${CMAKE_MATCH_2}")
    endif()
    if(_gtk_line STREQUAL "" OR NOT _gtk_line STREQUAL _qt_line)
        message(FATAL_ERROR "src/qt/data/app.desktop.in must have the line of src/gtk/data/app.desktop.in "
            "for ${_key}, which is the one that POTFILES.in lists: '${_gtk_line}' / '${_qt_line}'")
    endif()
endforeach()
