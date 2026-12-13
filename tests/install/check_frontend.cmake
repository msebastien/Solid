# Checks of the frontend that an installed tree holds, by reading its files: no program runs.
# Included after install_common.cmake. The run-time checks are in test_frontend.cmake.

# Fails unless <file> holds the line <line> exactly once.
function(solid_check_line file line)
    # The text is searched whole, never split into a CMake list: a translated line may hold a
    # "[" or a ";" (the desktop entry has both), which would merge or cut list elements.
    file(READ "${file}" _text)
    set(_rest "\n${_text}\n")
    set(_needle "\n${line}\n")
    string(LENGTH "${_needle}" _length)
    set(_count 0)
    while(TRUE)
        string(FIND "${_rest}" "${_needle}" _found)
        if(_found EQUAL -1)
            break()
        endif()
        math(EXPR _count "${_count} + 1")
        # Keep the newline that ends the match: it also starts the next line.
        math(EXPR _from "${_found} + ${_length} - 1")
        string(SUBSTRING "${_rest}" ${_from} -1 _rest)
    endwhile()
    if(NOT _count EQUAL 1)
        message(FATAL_ERROR "${file} must hold the line '${line}' once, but holds it ${_count} times")
    endif()
endfunction()

# Fails if one of the files below <root> that is not an ELF file holds <needle>, binary files
# included (searched as hexadecimal).
function(solid_check_no_text root needle)
    string(HEX "${needle}" _hex)
    file(GLOB_RECURSE _files LIST_DIRECTORIES false "${root}/*")
    foreach(_file IN LISTS _files)
        if(IS_SYMLINK "${_file}")
            continue()
        endif()
        file(READ "${_file}" _magic LIMIT 4 HEX)
        if(_magic STREQUAL "7f454c46")
            continue()
        endif()
        file(READ "${_file}" _content HEX)
        # Two hexadecimal digits make a byte: a match is only one at an even offset.
        set(_offset 0)
        string(FIND "${_content}" "${_hex}" _found)
        while(NOT _found EQUAL -1)
            math(EXPR _position "${_offset} + ${_found}")
            math(EXPR _odd "${_position} % 2")
            if(_odd EQUAL 0)
                message(FATAL_ERROR "${_file} holds '${needle}'")
            endif()
            math(EXPR _skip "${_found} + 1")
            math(EXPR _offset "${_offset} + ${_skip}")
            string(SUBSTRING "${_content}" ${_skip} -1 _content)
            string(FIND "${_content}" "${_hex}" _found)
        endwhile()
    endforeach()
endfunction()

# solid_installed_translation(<catalog> <msgid> <out-var>)
#   <out-var> receives the translation of <msgid> in an installed solid.mo, or an empty string
#   when the catalog has none: a .mo only holds the translations that msgfmt uses (no fuzzy or
#   empty one), so it says what the desktop entry and the metainfo must hold too.
function(solid_installed_translation catalog msgid out_text)
    set(${out_text} "" PARENT_SCOPE)
    if(NOT SOLID_MSGUNFMT)
        message(STATUS "msgunfmt not found: the translations of the installed files are not checked")
        return()
    endif()
    execute_process(COMMAND "${SOLID_MSGUNFMT}" "${catalog}"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _errors)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR "msgunfmt cannot read ${catalog}: ${_errors}")
    endif()
    # A one-line message with no escape: what the desktop entry and the metainfo need. A message
    # that msgunfmt wraps or escapes cannot be compared as it is: fail rather than skip it.
    string(REGEX REPLACE "([][+.*()^$?|\\])" "\\\\\\1" _pattern "${msgid}")
    if(_output MATCHES "\nmsgid \"${_pattern}\"\nmsgstr \"([^\"\\]+)\"\n")
        set(${out_text} "${CMAKE_MATCH_1}" PARENT_SCOPE)
    elseif(_output MATCHES "\nmsgid \"${_pattern}\"\nmsgstr \"\"\n\"" OR
            _output MATCHES "\nmsgid \"${_pattern}\"\nmsgstr \"[^\n]*\\\\")
        message(FATAL_ERROR "${catalog}: the translation of '${msgid}' is wrapped or escaped, "
            "which solid_installed_translation() cannot compare")
    endif()
endfunction()

# solid_check_frontend(<root> <prefix>)
#
# Checks the application installed below <root>, where <prefix> is the prefix that the installed
# files name: <root> itself for a local install, <DESTDIR><prefix> for a packaging one. The files
# that name paths must name the prefix of the install and exist there, never the source or the
# build tree, and must be complete (no placeholder left).
function(solid_check_frontend root prefix)
    if(NOT SOLID_FRONTEND MATCHES "^(gtk|qt)$" OR NOT SOLID_BUILD_PYTHON)
        return()
    endif()
    set(_pkgdata "${SOLID_PKGDATADIR}")
    set(_python "${root}/${_pkgdata}/python")
    set(_package "solid_${SOLID_FRONTEND}")

    # _config.py: the files that the frontend reads, at their installed place. A path of the
    # tree to check is a path of the prefix with <root> in its place.
    set(_config "${_python}/${_package}/_config.py")
    set(_expected_LOCALE_DIR "${prefix}/${SOLID_DATAROOTDIR}/locale")
    set(_expected_DEFAULT_SETTINGS_FILE "${prefix}/${_pkgdata}/default-settings.json")
    if(SOLID_FRONTEND STREQUAL "gtk")
        set(_expected_RESOURCE_FILE "${prefix}/${_pkgdata}/solid.gresource")
        set(_names RESOURCE_FILE LOCALE_DIR DEFAULT_SETTINGS_FILE)
    else()
        set(_expected_QML_DIR "${prefix}/${_pkgdata}/qml")
        set(_expected_ICON_FILE
            "${prefix}/${SOLID_DATAROOTDIR}/icons/hicolor/scalable/apps/${SOLID_APP_ID}.svg")
        set(_names QML_DIR LOCALE_DIR ICON_FILE DEFAULT_SETTINGS_FILE)
    endif()
    foreach(_name IN LISTS _names)
        file(STRINGS "${_config}" _lines REGEX "^${_name}: str \\| None = \"")
        list(LENGTH _lines _count)
        if(NOT _count EQUAL 1)
            message(FATAL_ERROR "${_config} must assign ${_name} once: ${_lines}")
        endif()
        string(REGEX REPLACE "^[^\"]*\"(.*)\"$" "\\1" _value "${_lines}")
        if(NOT _value STREQUAL _expected_${_name})
            message(FATAL_ERROR
                "${_config}: ${_name} is '${_value}', expected '${_expected_${_name}}'")
        endif()
        # Where the file really is: the root of the tree instead of the prefix.
        string(REPLACE "${prefix}" "${root}" _on_disk "${_value}")
        if(NOT EXISTS "${_on_disk}")
            message(FATAL_ERROR "${_config}: ${_name} names ${_value}, which does not exist")
        endif()
    endforeach()
    if(SOLID_FRONTEND STREQUAL "qt")
        # The QML import path: the directory that holds the module Solid.Viewer (the plugin) and
        # the one of the application's QML files, joined with ":" in a literal of the file.
        set(_plugin_root "${prefix}/${SOLID_PKGLIBDIR}/qml")
        set(_qml_dir "${prefix}/${_pkgdata}/qml")
        solid_check_line("${_config}"
            "QML_IMPORT_PATHS: tuple[str, ...] = tuple(\"${_plugin_root}:${_qml_dir}\".split(\":\"))")
        foreach(_entry IN ITEMS "${_plugin_root}/Solid/Viewer/qmldir"
                "${_plugin_root}/Solid/Viewer/${SOLID_QT_PLUGIN_LIBRARY}"
                "${_qml_dir}/Main.qml" "${_qml_dir}/qmldir")
            string(REPLACE "${prefix}" "${root}" _on_disk "${_entry}")
            if(NOT EXISTS "${_on_disk}")
                message(FATAL_ERROR "${_config}: the QML import path leads to no ${_entry}")
            endif()
        endforeach()
        # The plugin is where the module of the import path names it.
        if(NOT "${SOLID_QT_PLUGIN_DIR}" STREQUAL "${SOLID_PKGLIBDIR}/qml/Solid/Viewer")
            message(FATAL_ERROR "the plugin is installed in ${SOLID_QT_PLUGIN_DIR}")
        endif()
    endif()
    message(STATUS "${_config} names files of the install")

    # The launcher names the system interpreter and both Python directories of the install.
    set(_launcher "${root}/${SOLID_BINDIR}/solid")
    solid_check_line("${_launcher}" "exec \"${SOLID_INSTALL_PYTHON}\" -P -m ${_package} \"$@\"")
    set(_path "${prefix}/${SOLID_PYTHONDIR}:${prefix}/${_pkgdata}/python")
    solid_check_line("${_launcher}"
        "PYTHONPATH=\"${_path}\${PYTHONPATH:+:$PYTHONPATH}\"")
    if(SOLID_FRONTEND STREQUAL "qt")
        # The data directory that the launcher puts in XDG_DATA_DIRS (decided when it runs) is
        # the one of the install, which holds the catalogs and the icon.
        solid_check_line("${_launcher}" "solid_datadir=\"${prefix}/${SOLID_DATAROOTDIR}\"")
        if(NOT IS_DIRECTORY "${root}/${SOLID_DATAROOTDIR}/locale")
            message(FATAL_ERROR "the launcher's data directory holds no locale directory")
        endif()
    endif()
    file(READ "${_launcher}" _text)
    if(NOT _text MATCHES "^#!/bin/sh\n")
        message(FATAL_ERROR "${_launcher} does not start with #!/bin/sh")
    endif()

    # The desktop file starts that launcher by its absolute path.
    set(_desktop "${root}/${SOLID_DATAROOTDIR}/applications/${SOLID_APP_ID}.desktop")
    solid_check_line("${_desktop}" "Exec=${prefix}/${SOLID_BINDIR}/solid %F")
    solid_check_line("${_desktop}" "Icon=${SOLID_APP_ID}")
    if(NOT EXISTS "${root}/${SOLID_BINDIR}/solid")
        message(FATAL_ERROR "the Exec= of ${_desktop} does not exist")
    endif()

    # Nothing generated keeps a placeholder (the shell's "$@" is not one).
    foreach(_file IN ITEMS "${_config}" "${_launcher}" "${_desktop}"
            "${root}/${_pkgdata}/python/solid_common/_config.py"
            "${root}/${SOLID_DATAROOTDIR}/metainfo/${SOLID_APP_ID}.metainfo.xml")
        file(READ "${_file}" _text)
        if(_text MATCHES "@[A-Za-z_][A-Za-z0-9_]*@")
            message(FATAL_ERROR "${_file} keeps a placeholder: ${CMAKE_MATCH_0}")
        endif()
    endforeach()

    # No file refers to a virtual environment.
    solid_check_no_text("${root}" ".venv")

    if(SOLID_DESKTOP_FILE_VALIDATE)
        execute_process(COMMAND "${SOLID_DESKTOP_FILE_VALIDATE}" "${_desktop}"
            RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
        if(NOT _result EQUAL 0)
            message(FATAL_ERROR "desktop-file-validate rejects ${_desktop}:\n${_output}")
        endif()
        message(STATUS "desktop-file-validate accepts the installed desktop file")
    else()
        message(STATUS "desktop-file-validate not found: the desktop file is not validated")
    endif()
    if(SOLID_APPSTREAMCLI)
        execute_process(COMMAND "${SOLID_APPSTREAMCLI}" validate-tree --no-net "${root}"
            RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
        if(NOT _result EQUAL 0)
            message(FATAL_ERROR "appstreamcli rejects the tree ${root}:\n${_output}")
        endif()
        message(STATUS "appstreamcli validate-tree accepts the installed tree")
    else()
        message(STATUS "appstreamcli not found: the metainfo is not validated")
    endif()

    # The metainfo and the desktop entry carry the translation of every installed language that
    # translates the summary.
    set(_metainfo "${root}/${SOLID_DATAROOTDIR}/metainfo/${SOLID_APP_ID}.metainfo.xml")
    file(READ "${_metainfo}" _metainfo_text)
    # The message is the (untranslated) summary of the metainfo, which is also the Comment of the
    # desktop entry: reworded, the check follows it.
    if(NOT _metainfo_text MATCHES "<summary>([^<]+)</summary>")
        message(FATAL_ERROR "${_metainfo} has no <summary>")
    endif()
    set(_summary_msgid "${CMAKE_MATCH_1}")
    set(_checked 0)
    file(GLOB _catalogs "${root}/${SOLID_DATAROOTDIR}/locale/*/LC_MESSAGES/solid.mo")
    foreach(_catalog IN LISTS _catalogs)
        cmake_path(GET _catalog PARENT_PATH _messages)
        cmake_path(GET _messages PARENT_PATH _language_directory)
        cmake_path(GET _language_directory FILENAME _language)
        solid_installed_translation("${_catalog}" "${_summary_msgid}" _summary)
        if(_summary STREQUAL "")
            continue()
        endif()
        math(EXPR _checked "${_checked} + 1")
        # msgfmt --xml writes the summary as XML text.
        string(REPLACE "<" "&lt;" _xml_summary "${_summary}")
        string(REPLACE ">" "&gt;" _xml_summary "${_xml_summary}")
        string(FIND "${_metainfo_text}"
            "<summary xml:lang=\"${_language}\">${_xml_summary}</summary>" _found)
        if(_found EQUAL -1)
            message(FATAL_ERROR "${_metainfo} lacks the ${_language} summary '${_summary}'")
        endif()
        message(STATUS "the installed metainfo holds the ${_language} translation")
        # The Comment of the desktop entry is that same message.
        solid_check_line("${_desktop}" "Comment[${_language}]=${_summary}")
        message(STATUS "the installed desktop entry holds the ${_language} translation")
    endforeach()
    # The installed catalogs are those of translations/LINGUAS, and the summary is translated in
    # them: a check that looked at nothing would pass for the wrong reason.
    if(SOLID_MSGUNFMT AND _catalogs AND _checked EQUAL 0)
        message(FATAL_ERROR "no installed catalog translates '${_summary_msgid}': the translations "
            "of the desktop entry and of the metainfo were not checked")
    endif()
endfunction()
