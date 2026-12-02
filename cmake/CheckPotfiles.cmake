# Fails when a file listed in translations/po/POTFILES.in does not exist, or when a source file
# of either frontend or of solid_common that holds translatable strings is not listed: _("..."),
# _mark("...") or translatable="yes" (Python and GtkBuilder), Tr.i18n*( (QML).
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
