# Translations shared by both frontends: one gettext catalog, translations/solid.pot.
#
# The catalog is updated by hand with the target solid-pot, and translations/STATUS.md (the
# completion of each language) with solid-translation-status. Each language listed in
# translations/LINGUAS is compiled to <build>/share/locale/<lang>/LC_MESSAGES/solid.mo.
# GTK reads it through gettext (Python and GtkBuilder), Qt through KI18n (QML) and gettext
# (Python): both look under XDG_DATA_DIRS or the directory bound by the frontend.
#
# The desktop entry and the metainfo are not read from a catalog: msgfmt merges the translations of
# the .po files into them at build time (solid_translate_file()).

include("${CMAKE_CURRENT_LIST_DIR}/Linguas.cmake")

set(SOLID_LOCALE_DIR "${CMAKE_BINARY_DIR}/share/locale" CACHE INTERNAL
    "Directory receiving the compiled catalogs")

# _solid_translation_languages(<languages-var> <po-files-var>)
#   The languages of translations/LINGUAS and their .po files (empty without a LINGUAS file). It
#   fails when a listed language has no .po, and makes the build tree reconfigure when LINGUAS
#   changes: adding a language only edits that file.
function(_solid_translation_languages out_languages out_po_files)
    set(_po_dir "${PROJECT_SOURCE_DIR}/translations")
    set(_linguas "")
    set(_po_files "")
    if(EXISTS "${_po_dir}/LINGUAS")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_po_dir}/LINGUAS")
        solid_read_linguas(_linguas "${_po_dir}/LINGUAS")
        foreach(_lang IN LISTS _linguas)
            if(NOT EXISTS "${_po_dir}/${_lang}.po")
                message(FATAL_ERROR "translations/LINGUAS lists ${_lang}, which has no "
                    "translations/${_lang}.po")
            endif()
            list(APPEND _po_files "${_po_dir}/${_lang}.po")
        endforeach()
    endif()
    set(${out_languages} "${_linguas}" PARENT_SCOPE)
    set(${out_po_files} "${_po_files}" PARENT_SCOPE)
endfunction()

# solid_translate_file(OUTPUT <file> TEMPLATE <file> TYPE <desktop|xml>)
#   Adds the rule that writes OUTPUT: TEMPLATE with the translations of every language of
#   translations/LINGUAS merged in (msgfmt --desktop for a desktop entry, --xml for a metainfo
#   file), run by cmake/TranslateFile.cmake. The rule depends on the template, LINGUAS and the
#   .po files, so a new translation rebuilds the file. Both paths are absolute and the caller adds
#   OUTPUT to a target of its directory.
#   Without msgfmt (a message says so, once) or without a language, OUTPUT is a copy of TEMPLATE:
#   the build works, in English, as it does for the .mo files.
#   An XML TEMPLATE must be named *.metainfo.xml[.in]: msgfmt finds the rules that tell it which
#   text is translatable (ITS rules, from the installed appstream or gettext packages) by name.
function(solid_translate_file)
    cmake_parse_arguments(PARSE_ARGV 0 _arg "" "OUTPUT;TEMPLATE;TYPE" "")
    if(_arg_UNPARSED_ARGUMENTS OR _arg_KEYWORDS_MISSING_VALUES)
        message(FATAL_ERROR "solid_translate_file: unexpected arguments "
            "${_arg_UNPARSED_ARGUMENTS} ${_arg_KEYWORDS_MISSING_VALUES}")
    endif()
    foreach(_name IN ITEMS OUTPUT TEMPLATE TYPE)
        if("${_arg_${_name}}" STREQUAL "")
            message(FATAL_ERROR "solid_translate_file: ${_name} is required")
        endif()
    endforeach()
    if(NOT _arg_TYPE MATCHES "^(desktop|xml)$")
        message(FATAL_ERROR "solid_translate_file: TYPE is desktop or xml, not ${_arg_TYPE}")
    endif()
    if(NOT IS_ABSOLUTE "${_arg_OUTPUT}" OR NOT IS_ABSOLUTE "${_arg_TEMPLATE}")
        message(FATAL_ERROR "solid_translate_file: OUTPUT and TEMPLATE are absolute paths")
    endif()
    if(_arg_OUTPUT STREQUAL _arg_TEMPLATE)
        message(FATAL_ERROR "solid_translate_file: OUTPUT is the TEMPLATE")
    endif()
    if(_arg_TYPE STREQUAL "xml" AND NOT _arg_TEMPLATE MATCHES "\\.metainfo\\.xml(\\.in)?$")
        message(FATAL_ERROR "solid_translate_file: an XML template is named *.metainfo.xml[.in] "
            "(msgfmt finds its ITS rules by name), not ${_arg_TEMPLATE}")
    endif()

    find_program(SOLID_MSGFMT msgfmt)
    _solid_translation_languages(_languages _po_files)
    set(_po_dir "${PROJECT_SOURCE_DIR}/translations")
    set(_msgfmt "")
    set(_depends "${_arg_TEMPLATE}" "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/TranslateFile.cmake")
    if(_languages AND SOLID_MSGFMT)
        set(_msgfmt "${SOLID_MSGFMT}")
        list(APPEND _depends "${_po_dir}/LINGUAS" ${_po_files})
    elseif(_languages)
        get_property(_said GLOBAL PROPERTY SOLID_TRANSLATE_FILE_SAID)
        if(NOT _said)
            message(STATUS "msgfmt not found: the desktop entry and the metainfo are not translated")
            set_property(GLOBAL PROPERTY SOLID_TRANSLATE_FILE_SAID TRUE)
        endif()
    endif()
    get_filename_component(_name "${_arg_OUTPUT}" NAME)
    add_custom_command(
        OUTPUT "${_arg_OUTPUT}"
        COMMAND ${CMAKE_COMMAND} "-DMSGFMT=${_msgfmt}" "-DTYPE=${_arg_TYPE}"
            "-DTEMPLATE=${_arg_TEMPLATE}" "-DPO_DIR=${_po_dir}" "-DOUTPUT=${_arg_OUTPUT}"
            -P "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/TranslateFile.cmake"
        DEPENDS ${_depends}
        COMMENT "Translating ${_name}"
        VERBATIM)
endfunction()

# solid_add_translations(<out-var>)
#   Registers the .mo rules and the solid-pot target (once). <out-var> receives the list of .mo
#   files to depend on.
function(solid_add_translations out_mo_files)
    find_program(SOLID_MSGFMT msgfmt)
    find_program(SOLID_XGETTEXT xgettext)
    find_program(SOLID_MSGMERGE msgmerge)
    set(_po_dir "${PROJECT_SOURCE_DIR}/translations")
    _solid_translation_languages(_linguas _po_files)
    set(_mo_files "")
    if(SOLID_MSGFMT)
        foreach(_lang IN LISTS _linguas)
            set(_mo "${SOLID_LOCALE_DIR}/${_lang}/LC_MESSAGES/solid.mo")
            add_custom_command(
                OUTPUT "${_mo}"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${SOLID_LOCALE_DIR}/${_lang}/LC_MESSAGES"
                COMMAND "${SOLID_MSGFMT}" --check -o "${_mo}" "${_po_dir}/${_lang}.po"
                DEPENDS "${_po_dir}/${_lang}.po"
                COMMENT "Compiling the ${_lang} translation"
                VERBATIM)
            list(APPEND _mo_files "${_mo}")
        endforeach()
    endif()
    # translations/STATUS.md follows the template and the .po files: solid-translation-status
    # updates it alone, and solid-pot updates it after the template (the completion changes
    # whenever a message is added).
    # Each target has a directory of its own for the temporary files: they can be built together.
    set(_status_command "")
    set(_pot_comment "Updating translations/solid.pot")
    if(SOLID_MSGFMT AND SOLID_MSGMERGE AND EXISTS "${_po_dir}/solid.pot")
        set(_status_args "-DROOT=${PROJECT_SOURCE_DIR}"
            "-DMSGMERGE=${SOLID_MSGMERGE}" "-DMSGFMT=${SOLID_MSGFMT}")
        set(_status_script "${PROJECT_SOURCE_DIR}/cmake/TranslationStatus.cmake")
        set(_status_command
            COMMAND ${CMAKE_COMMAND} ${_status_args}
                "-DWORK=${CMAKE_BINARY_DIR}/translation-status/pot" -P "${_status_script}")
        set(_pot_comment "Updating translations/solid.pot and translations/STATUS.md")
        if(NOT TARGET solid-translation-status)
            add_custom_target(solid-translation-status
                COMMAND ${CMAKE_COMMAND} ${_status_args}
                    "-DWORK=${CMAKE_BINARY_DIR}/translation-status/status" -P "${_status_script}"
                WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
                COMMENT "Updating translations/STATUS.md"
                VERBATIM)
        endif()
    endif()
    if(SOLID_XGETTEXT AND EXISTS "${_po_dir}/POTFILES.in" AND NOT TARGET solid-pot)
        add_custom_target(solid-pot
            COMMAND ${CMAKE_COMMAND} "-DXGETTEXT=${SOLID_XGETTEXT}"
                "-DROOT=${PROJECT_SOURCE_DIR}" "-DVERSION=${PROJECT_VERSION}"
                -P "${PROJECT_SOURCE_DIR}/cmake/UpdatePot.cmake"
            ${_status_command}
            WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
            COMMENT "${_pot_comment}"
            VERBATIM)
    endif()
    set(${out_mo_files} "${_mo_files}" PARENT_SCOPE)
endfunction()

# solid_install_translations(<component> [<solid.mo>...])
#   Installs the catalogs that solid_add_translations() compiled (or a subset) to
#   <datarootdir>/locale/<lang>/LC_MESSAGES/solid.mo, each language directory with mode 755. The
#   directories and rules are the ones of the install scope (SolidInstallScope.cmake), so the
#   caller must have called solid_install_scope() before. Without a catalog, nothing is installed.
#   The wheel installs none.
function(solid_install_translations component)
    if(SKBUILD)
        return()
    endif()
    foreach(_mo IN LISTS ARGN)
        # <locale dir>/<lang>/LC_MESSAGES/solid.mo
        cmake_path(GET _mo PARENT_PATH _messages)
        cmake_path(GET _messages PARENT_PATH _language_dir)
        cmake_path(GET _language_dir FILENAME _language)
        set(_destination "${CMAKE_INSTALL_DATAROOTDIR}/locale/${_language}/LC_MESSAGES")
        solid_install_directories(${component} "${_destination}")
        install(FILES "${_mo}" DESTINATION "${_destination}" COMPONENT ${component})
    endforeach()
endfunction()
