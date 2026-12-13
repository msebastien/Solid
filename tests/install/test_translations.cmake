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
function(_translate_file msgfmt type template output)
    execute_process(
        COMMAND "${CMAKE_COMMAND}" "-DMSGFMT=${msgfmt}" "-DTYPE=${type}" "-DTEMPLATE=${template}"
            "-DPO_DIR=${_work}/po" "-DOUTPUT=${output}"
            -P "${SOLID_SOURCE_DIR}/cmake/TranslateFile.cmake"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
    # CMake wraps a long message at a column that depends on the paths in it: the checks below
    # look for words, whatever line they ended up on.
    string(REGEX REPLACE "[ \t\r\n]+" " " _output "${_output}")
    set(_result "${_result}" PARENT_SCOPE)
    set(_output "${_output}" PARENT_SCOPE)
endfunction()

# Without msgfmt (or without a language) the output is a copy of the template.
_translate_file("" xml "${_template}" "${_work}/copy/out.xml")
file(READ "${_template}" _original)
file(READ "${_work}/copy/out.xml" _copy)
if(NOT _result EQUAL 0 OR NOT _copy STREQUAL _original)
    message(FATAL_ERROR "the fallback is not a copy of the template: ${_output}")
endif()

# A translation that makes a placeholder appear where the template has fewer of it is refused,
# and leaves no file: configure_file would empty it, or the build would fill it in in the middle of
# a translated line, and no validator notices. The desktop template holds @LAUNCHER@ itself (the
# real ones hold @SOLID_MIME_TYPES@ and, for the install, @SOLID_LAUNCHER@): a name check alone
# would let a translation copy it.
file(WRITE "${_work}/desktop.in" "[Desktop Entry]\nName=Open\nComment=Open a made-up model\nExec=@LAUNCHER@ %F\n")
function(_expect_refused type template current translation pattern)
    file(READ "${_work}/po/xx.po" _po)
    string(REPLACE "${current}" "${translation}" _changed "${_po}")
    if(_changed STREQUAL _po)
        message(FATAL_ERROR "the test catalog has no '${current}'")
    endif()
    file(WRITE "${_work}/po/xx.po" "${_changed}")
    file(REMOVE_RECURSE "${_work}/guard")
    _translate_file("${SOLID_MSGFMT}" "${type}" "${template}" "${_work}/guard/out")
    file(WRITE "${_work}/po/xx.po" "${_po}")
    if(_result EQUAL 0 OR NOT _output MATCHES "${pattern}")
        message(FATAL_ERROR "'${translation}' was not refused (${_result}): ${_output}")
    endif()
    if(EXISTS "${_work}/guard/out" OR EXISTS "${_work}/guard/out.tmp")
        message(FATAL_ERROR "a refused translation left a file behind")
    endif()
endfunction()
_expect_refused(xml "${_template}" "Ouvrir xx" "Ouvrir @SOLID_APP_ID@" "a translation holds @SOLID_APP_ID@")
_expect_refused(desktop "${_work}/desktop.in" "Ouvrir xx" "Ouvrir @LAUNCHER@" "a translation holds @LAUNCHER@")

# Whatever the "&" of a message of the metainfo looks like, it is refused before msgfmt runs:
# msgfmt --xml drops most (R&D gives RD, A & B gives A  B), and leaves others unescaped. An entity
# is no better: the desktop entry, which shares the message, would show it as it is.
set(_ampersand "holds a \"&\"")
_expect_refused(xml "${_template}" "Ouvrir xx" "R&D" "${_ampersand}")
_expect_refused(xml "${_template}" "Ouvrir un modèle xx" "A & B" "${_ampersand}")
_expect_refused(xml "${_template}" "Ouvrir un modèle xx" "Ouvrir & voir <3D>" "${_ampersand}")
_expect_refused(xml "${_template}" "Ouvrir un modèle xx" "Ouvrir &amp; voir" "${_ampersand}")
_expect_refused(xml "${_template}" "n’existe que pour" "n’existe que &#38; pour" "${_ampersand}")

# The text of the template may write the "&" as an entity, and the message may be wrapped or hold
# escapes of the .po format: it is still the text of the template.
file(WRITE "${_work}/entity.metainfo.xml.in" "<component>\n  <summary>Fish &amp;\n    chips</summary>\n</component>\n")
file(APPEND "${_work}/po/xx.po" "\nmsgid \"\"\n\"Fish & \"\n\"chips\"\nmsgstr \"\"\n\"Poisson & \"\n\"frites\"\n")
_translate_file("${SOLID_MSGFMT}" xml "${_work}/entity.metainfo.xml.in" "${_work}/entity/out.xml")
if(_result EQUAL 0 OR NOT _output MATCHES "${_ampersand}")
    message(FATAL_ERROR "a \"&\" in a wrapped message of an entity was not refused (${_result}): ${_output}")
endif()
file(READ "${_work}/po/xx.po" _po)
string(REPLACE "\nmsgid \"\"\n\"Fish & \"\n\"chips\"\nmsgstr \"\"\n\"Poisson & \"\n\"frites\"\n" "" _po "${_po}")
file(WRITE "${_work}/po/xx.po" "${_po}")
file(APPEND "${_work}/po/xx.po" "\nmsgid \"Fish &\\n  chips\"\nmsgstr \"Poisson & frites\"\n")
_translate_file("${SOLID_MSGFMT}" xml "${_work}/entity.metainfo.xml.in" "${_work}/entity/out.xml")
if(_result EQUAL 0 OR NOT _output MATCHES "${_ampersand}")
    message(FATAL_ERROR "a \"&\" in a message with an escape was not refused (${_result}): ${_output}")
endif()
file(READ "${_work}/po/xx.po" _po)
string(REPLACE "\nmsgid \"Fish &\\n  chips\"\nmsgstr \"Poisson & frites\"\n" "" _po "${_po}")
file(WRITE "${_work}/po/xx.po" "${_po}")

# Only what msgfmt merges counts: a language that LINGUAS does not list, and a fuzzy entry, may
# hold a "&" in a message of the template (README.md of translations/ says they are not merged).
file(READ "${_work}/po/xx.po" _po)
string(REPLACE "msgstr \"Ouvrir un modèle xx\"" "msgstr \"A & B\"" _unlisted "${_po}")
file(WRITE "${_work}/po/de.po" "${_unlisted}")
_translate_file("${SOLID_MSGFMT}" xml "${_template}" "${_work}/unlisted/out.xml")
file(REMOVE "${_work}/po/de.po")
if(NOT _result EQUAL 0)
    message(FATAL_ERROR "a language that LINGUAS does not list was refused: ${_output}")
endif()
string(REPLACE "msgid \"Open a made-up model\"" "#, fuzzy\nmsgid \"Open a made-up model\"" _fuzzy "${_po}")
string(REPLACE "msgstr \"Ouvrir un modèle xx\"" "msgstr \"A & B\"" _fuzzy "${_fuzzy}")
file(WRITE "${_work}/po/xx.po" "${_fuzzy}")
_translate_file("${SOLID_MSGFMT}" xml "${_template}" "${_work}/fuzzy/out.xml")
file(WRITE "${_work}/po/xx.po" "${_po}")
if(NOT _result EQUAL 0)
    message(FATAL_ERROR "a fuzzy entry was refused: ${_output}")
endif()
file(READ "${_work}/fuzzy/out.xml" _merged)
if(_merged MATCHES "A &" OR _merged MATCHES "A  B")
    message(FATAL_ERROR "msgfmt merged a fuzzy entry: ${_merged}")
endif()

# A message that is not in the template may have one (the windows do: Qt mnemonics), as may a
# desktop entry.
file(APPEND "${_work}/po/xx.po" "\nmsgid \"Save & close\"\nmsgstr \"Fermer & sauver\"\n")
_translate_file("${SOLID_MSGFMT}" xml "${_template}" "${_work}/other/out.xml")
if(NOT _result EQUAL 0)
    message(FATAL_ERROR "a \"&\" in a message of the windows was refused: ${_output}")
endif()
_translate_file("${SOLID_MSGFMT}" desktop "${_work}/desktop.in" "${_work}/other/out.desktop")
if(NOT _result EQUAL 0)
    message(FATAL_ERROR "a desktop entry was refused: ${_output}")
endif()
message(STATUS "TranslateFile.cmake copies without msgfmt and refuses a placeholder and a &")

# cmake/Linguas.cmake reads translations/LINGUAS as msgfmt does: a comment is a line of its own,
# whatever it holds (a "[" must not swallow the next language), and any other "#" is refused.
set(_linguas_script "${SOLID_SCRATCH}/read-linguas.cmake")
file(WRITE "${_linguas_script}" "include(\"${SOLID_SOURCE_DIR}/cmake/Linguas.cmake\")
solid_read_linguas(_languages \"\${LINGUAS_FILE}\")
list(JOIN _languages \"|\" _joined)
message(\"languages=[\${_joined}]\")
")
function(_read_linguas content out_result out_text)
    file(WRITE "${SOLID_SCRATCH}/LINGUAS" "${content}")
    execute_process(COMMAND "${CMAKE_COMMAND}" "-DLINGUAS_FILE=${SOLID_SCRATCH}/LINGUAS"
            -P "${_linguas_script}"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
    string(REGEX REPLACE "[ \t\r\n]+" " " _output "${_output}")
    set(${out_result} "${_result}" PARENT_SCOPE)
    set(${out_text} "${_output}" PARENT_SCOPE)
endfunction()
function(_expect_languages content wanted)
    _read_linguas("${content}" _result _output)
    if(NOT _result EQUAL 0 OR NOT _output MATCHES "languages=\\[${wanted}\\]")
        message(FATAL_ERROR "LINGUAS '${content}' did not give '${wanted}' (${_result}): ${_output}")
    endif()
endfunction()
_expect_languages("#c [x\nfr\n" "fr")
_expect_languages("# one\r\n\r\nfr de\tnl\r\n# two ; x\n  es\nit" "fr\\|de\\|nl\\|es\\|it")
_expect_languages("#only\n" "")
_expect_languages("" "")
foreach(_content IN ITEMS "fr # x\n" "  # x\nfr\n")
    _read_linguas("${_content}" _result _output)
    if(_result EQUAL 0 OR NOT _output MATCHES "msgfmt only reads a comment")
        message(FATAL_ERROR "a LINGUAS comment that msgfmt cannot read was accepted (${_result}): ${_output}")
    endif()
endforeach()
message(STATUS "Linguas.cmake reads LINGUAS as msgfmt does")
