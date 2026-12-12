# The rules that install the translations (solid_install_translations(), cmake/SolidTranslations.
# cmake) and that merge them into a metainfo file (solid_translate_file(), cmake/TranslateFile.
# cmake), with a catalog of a made-up language that tests/install/translations compiles, so the
# test does not depend on the languages that are shipped. A project of its own is configured,
# built and installed into DESTDIR under umask 077.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")

solid_test_setup(translations)
set(_build "${SOLID_SCRATCH}/build")
set(_destdir "${SOLID_SCRATCH}/destdir")

foreach(_step IN ITEMS configure build)
    if(_step STREQUAL "configure")
        set(_command ${CMAKE_COMMAND} -S "${CMAKE_CURRENT_LIST_DIR}/translations" -B "${_build}"
            "-DSOLID_REPOSITORY=${SOLID_SOURCE_DIR}")
    else()
        set(_command ${CMAKE_COMMAND} --build "${_build}")
    endif()
    execute_process(COMMAND ${_command}
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR "${_step} of the translations project failed:\n${_output}")
    endif()
endforeach()

set(ENV{DESTDIR} "${_destdir}")
solid_install("${_build}" --prefix /usr/local)
set(_expected "usr/local/share/locale/xx/LC_MESSAGES/solid.mo"
    "usr/local/share/metainfo/test.metainfo.xml" "usr/local/share/applications/test.desktop")
solid_check_files("${_destdir}" "${_expected}")
solid_check_modes("${_destdir}/usr/local" "${_destdir}/usr/local")
solid_check_manifest(install_manifest_destdir /usr/local
    "share/locale/xx/LC_MESSAGES/solid.mo;share/metainfo/test.metainfo.xml;share/applications/test.desktop")

# The catalog is the one that was compiled from the .po.
if(SOLID_MSGUNFMT)
    execute_process(
        COMMAND "${SOLID_MSGUNFMT}" "${_destdir}/usr/local/share/locale/xx/LC_MESSAGES/solid.mo"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _errors)
    if(NOT _result EQUAL 0 OR NOT _output MATCHES "msgstr \"Ouvrir xx\"")
        message(FATAL_ERROR "the installed catalog is not the translation: ${_output}${_errors}")
    endif()
    message(STATUS "the installed solid.mo holds the translation")
endif()

# The metainfo carries the translation next to the original text, which stays.
set(_metainfo "${_destdir}/usr/local/share/metainfo/test.metainfo.xml")
file(READ "${_metainfo}" _text)
foreach(_expected_text IN ITEMS
        "<name>Open</name>" "<name xml:lang=\"xx\">Ouvrir xx</name>"
        "<summary>Open a made-up model</summary>"
        "<summary xml:lang=\"xx\">Ouvrir un modèle xx</summary>"
        "<p xml:lang=\"xx\">Ce composant xx n’existe que pour vérifier")
    string(FIND "${_text}" "${_expected_text}" _found)
    if(_found EQUAL -1)
        message(FATAL_ERROR "the installed metainfo lacks ${_expected_text}:\n${_text}")
    endif()
endforeach()
message(STATUS "the installed metainfo holds the translation")
if(SOLID_APPSTREAMCLI)
    execute_process(COMMAND "${SOLID_APPSTREAMCLI}" validate --no-net "${_metainfo}"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR "appstreamcli rejects the translated metainfo:\n${_output}")
    endif()
endif()

# The desktop entry has the translated keys next to the original ones, in the same file.
file(READ "${_destdir}/usr/local/share/applications/test.desktop" _desktop_text)
foreach(_expected_text IN ITEMS "\nName=Open\n" "\nName[xx]=Ouvrir xx\n"
        "\nComment=Open a made-up model\n" "\nComment[xx]=Ouvrir un modèle xx\n")
    string(FIND "${_desktop_text}" "${_expected_text}" _found)
    if(_found EQUAL -1)
        message(FATAL_ERROR "the installed desktop entry lacks ${_expected_text}:\n${_desktop_text}")
    endif()
endforeach()
if(SOLID_DESKTOP_FILE_VALIDATE)
    execute_process(COMMAND "${SOLID_DESKTOP_FILE_VALIDATE}"
            "${_destdir}/usr/local/share/applications/test.desktop"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR "desktop-file-validate rejects the translated desktop entry:\n${_output}")
    endif()
endif()
message(STATUS "the installed desktop entry holds the translation")

# cmake/TranslateFile.cmake, run by hand on a scratch copy of the translations.
set(_work "${SOLID_SCRATCH}/translate-file")
file(MAKE_DIRECTORY "${_work}/po")
set(_template "${CMAKE_CURRENT_LIST_DIR}/translations/data/test.metainfo.xml.in")
file(COPY "${CMAKE_CURRENT_LIST_DIR}/translations/translations/LINGUAS"
    "${CMAKE_CURRENT_LIST_DIR}/translations/translations/xx.po" DESTINATION "${_work}/po")
function(_translate_file msgfmt output)
    execute_process(
        COMMAND "${CMAKE_COMMAND}" "-DMSGFMT=${msgfmt}" -DTYPE=xml "-DTEMPLATE=${_template}"
            "-DPO_DIR=${_work}/po" "-DOUTPUT=${output}"
            -P "${SOLID_SOURCE_DIR}/cmake/TranslateFile.cmake"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
    set(_result "${_result}" PARENT_SCOPE)
    set(_output "${_output}" PARENT_SCOPE)
endfunction()

# Without msgfmt (or without a language) the output is a copy of the template.
_translate_file("" "${_work}/copy/out.xml")
file(READ "${_template}" _original)
file(READ "${_work}/copy/out.xml" _copy)
if(NOT _result EQUAL 0 OR NOT _copy STREQUAL _original)
    message(FATAL_ERROR "the fallback is not a copy of the template: ${_output}")
endif()

# A translation that holds a placeholder is refused, and leaves no file: configure_file would
# empty it and the install would fail on it, and no validator notices.
file(READ "${_work}/po/xx.po" _po)
string(REPLACE "msgstr \"Ouvrir xx\"" "msgstr \"Ouvrir @SOLID_APP_ID@\"" _po "${_po}")
file(WRITE "${_work}/po/xx.po" "${_po}")
_translate_file("${SOLID_MSGFMT}" "${_work}/guard/out.xml")
if(_result EQUAL 0 OR NOT _output MATCHES "a translation holds @SOLID_APP_ID@")
    message(FATAL_ERROR "a placeholder in a translation was not refused (${_result}): ${_output}")
endif()
if(EXISTS "${_work}/guard/out.xml" OR EXISTS "${_work}/guard/out.xml.tmp")
    message(FATAL_ERROR "a refused translation left a file behind")
endif()
message(STATUS "TranslateFile.cmake copies without msgfmt and refuses a placeholder")
