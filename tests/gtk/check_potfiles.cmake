# Fails when a file listed in translations/po/POTFILES.in does not exist, or when a source file
# that calls _() or holds translatable="yes" strings is not listed.
file(STRINGS "${POTFILES}" _listed REGEX "^[^#]")
foreach(_entry IN LISTS _listed)
    if(NOT EXISTS "${ROOT}/${_entry}")
        message(FATAL_ERROR "POTFILES.in lists ${_entry}, which does not exist")
    endif()
endforeach()
file(GLOB_RECURSE _candidates
    "${ROOT}/src/gtk/solid_gtk/*.py" "${ROOT}/src/gtk/data/ui/*.ui" "${ROOT}/src/common/solid_common/*.py")
foreach(_path IN LISTS _candidates)
    file(READ "${_path}" _text)
    if(_text MATCHES "translatable=\"yes\"" OR _text MATCHES "[^a-zA-Z_.]_\\(\"")
        file(RELATIVE_PATH _relative "${ROOT}" "${_path}")
        if(NOT _relative IN_LIST _listed)
            message(FATAL_ERROR "${_relative} has translatable strings but is not in POTFILES.in")
        endif()
    endif()
endforeach()
