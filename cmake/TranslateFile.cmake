# Writes a desktop entry or a metainfo file with the translations of every language of
# translations/LINGUAS merged into a template (msgfmt --desktop / --xml). Run at build time by the
# rule that solid_translate_file() adds (cmake -P).
#
# msgfmt reads translations/LINGUAS and translations/<lang>.po itself. It is not idempotent (a
# file that it wrote gets every key twice), so the template is always the untranslated one.
#
# Required: TYPE (desktop or xml), TEMPLATE, PO_DIR (the translations directory), OUTPUT.
# MSGFMT is the msgfmt program, or empty: OUTPUT is then a copy of TEMPLATE.
#
# The output keeps the @NAME@ placeholders of the template, each as many times as the template
# has it (msgfmt copies the lines that it does not translate as they are). A translation that
# holds one more would be emptied by configure_file, or filled in by the build in the middle of a
# translated line, and no validator notices, so such a result is refused here.
#
# For an XML file, a "&" in the translation of a text of the template is refused as well, before
# msgfmt runs, in the languages of LINGUAS and in the entries that msgfmt merges (not a fuzzy one): it deletes a bare "&" without a word ("R&D" gives "RD", "A & B" gives "A  B"), and
# writes it unescaped when something follows that it cannot parse, which is not XML. An entity
# written by hand does not help: the message is shared with the desktop entry, which has no
# entities, and shows "&amp;" as it is. So no form of "&" is right in these messages.
include("${CMAKE_CURRENT_LIST_DIR}/Linguas.cmake")
unset(ENV{LINGUAS}) # it would replace the file for msgfmt, and give no translation, without a word
cmake_path(GET OUTPUT PARENT_PATH _directory)
file(MAKE_DIRECTORY "${_directory}")
set(_tmp "${OUTPUT}.tmp")
file(REMOVE "${_tmp}")

file(READ "${TEMPLATE}" _template)
if(MSGFMT STREQUAL "")
    # Not file(COPY): it keeps the timestamp of the source, and the rule would run at every build.
    file(WRITE "${_tmp}" "${_template}")
else()
    if(TYPE STREQUAL "xml")
        # The text of the template, as one line with no space around a tag: a message of the
        # template is then found as ">msgid<", whatever the layout of its paragraph. A message
        # that has inline markup (<em>) around its text is not found: the metainfo has none.
        string(REGEX REPLACE "[ \t\r\n]+" " " _flat "${_template}")
        string(REPLACE "> " ">" _flat "${_flat}")
        string(REPLACE " <" "<" _flat "${_flat}")
        # A message holds the text that the entities stand for (xgettext reads the XML).
        string(REPLACE "&lt;" "<" _flat "${_flat}")
        string(REPLACE "&gt;" ">" _flat "${_flat}")
        string(REPLACE "&quot;" "\"" _flat "${_flat}")
        string(REPLACE "&apos;" "'" _flat "${_flat}")
        string(REPLACE "&amp;" "&" _flat "${_flat}")
        solid_read_linguas(_languages "${PO_DIR}/LINGUAS")
        foreach(_language IN LISTS _languages)
            set(_po "${PO_DIR}/${_language}.po")
            file(READ "${_po}" _catalog)
            string(REPLACE "\r" "" _catalog "${_catalog}")
            string(APPEND _catalog "\n")
            # The entries one after the other: msgid and msgstr, each of one or several lines.
            while(_catalog MATCHES "msgid ((\"[^\n]*\"\n)+)msgstr ((\"[^\n]*\"\n)+)")
                set(_msgid "${CMAKE_MATCH_1}")
                set(_msgstr "${CMAKE_MATCH_3}")
                string(FIND "${_catalog}" "${CMAKE_MATCH_0}" _at)
                string(LENGTH "${CMAKE_MATCH_0}" _length)
                math(EXPR _after "${_at} + ${_length}")
                string(SUBSTRING "${_catalog}" 0 ${_at} _before)
                string(SUBSTRING "${_catalog}" ${_after} -1 _catalog)
                if(NOT _msgstr MATCHES "&")
                    continue()
                endif()
                # The comments of the entry are the last paragraph before it: msgfmt does not
                # merge a fuzzy one, so a "&" in it does no harm.
                string(REGEX REPLACE "^.*\n\n" "" _comments "${_before}")
                if(_comments MATCHES "(^|\n)#,[^\n]*fuzzy")
                    continue()
                endif()
                string(REGEX REPLACE "\"\n\"" "" _msgid "${_msgid}")
                string(REGEX REPLACE "^\"|\"\n$" "" _msgid "${_msgid}")
                # The escapes of the .po format: a line break or a tab is a space in the text
                # of the template, which is flattened above.
                string(REPLACE "\\n" " " _msgid "${_msgid}")
                string(REPLACE "\\t" " " _msgid "${_msgid}")
                string(REPLACE "\\\"" "\"" _msgid "${_msgid}")
                string(REPLACE "\\\\" "\\" _msgid "${_msgid}")
                string(REGEX REPLACE "[ \t]+" " " _msgid "${_msgid}")
                string(STRIP "${_msgid}" _msgid)
                if(NOT _msgid STREQUAL "")
                    string(FIND "${_flat}" ">${_msgid}<" _used)
                    if(NOT _used EQUAL -1)
                        file(RELATIVE_PATH _shown "${PO_DIR}/.." "${_po}")
                        message(FATAL_ERROR "${_shown}: the translation of \"${_msgid}\" holds a "
                            "\"&\", which msgfmt --xml drops or leaves unescaped in the metainfo, "
                            "and which the desktop entry shows as it is. Write it without one")
                    endif()
                endif()
            endwhile()
        endforeach()
    endif()
    execute_process(
        COMMAND "${MSGFMT}" "--${TYPE}" "--template=${TEMPLATE}" -d "${PO_DIR}" -o "${_tmp}"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _messages ERROR_VARIABLE _messages)
    if(NOT _result EQUAL 0)
        file(REMOVE "${_tmp}")
        message(FATAL_ERROR "msgfmt --${TYPE} failed on ${TEMPLATE}:\n${_messages}")
    endif()
    file(READ "${_tmp}" _translated)
    # configure_file replaces any @name@, so that is what counts: a text like "a@b@c" is refused too
    # (a false positive that a translator fixes in a minute) rather than a placeholder let through.
    set(_placeholder "@[A-Za-z_][A-Za-z0-9_]*@")
    string(REGEX MATCHALL "${_placeholder}" _wanted "${_template}")
    string(REGEX MATCHALL "${_placeholder}" _found "${_translated}")
    set(_names ${_wanted} ${_found})
    list(REMOVE_DUPLICATES _names)
    foreach(_name IN LISTS _names)
        set(_in_template ${_wanted})
        list(FILTER _in_template INCLUDE REGEX "^${_name}$")
        set(_in_output ${_found})
        list(FILTER _in_output INCLUDE REGEX "^${_name}$")
        list(LENGTH _in_template _wanted_count)
        list(LENGTH _in_output _found_count)
        if(NOT _found_count EQUAL _wanted_count)
            file(REMOVE "${_tmp}")
            message(FATAL_ERROR "a translation holds ${_name}: ${TEMPLATE} has it ${_wanted_count} "
                "times and the translated file ${_found_count}. Placeholders are filled in by the "
                "build, never by a translation")
        endif()
    endforeach()
    if(TYPE STREQUAL "xml")
        string(REGEX REPLACE "&(amp|lt|gt|quot|apos|#[0-9]+|#x[0-9a-fA-F]+);" "" _bare "${_translated}")
        if(_bare MATCHES "&")
            file(REMOVE "${_tmp}")
            message(FATAL_ERROR "a translation holds a \"&\" that is not an XML entity: msgfmt "
                "does not escape it, so ${OUTPUT} would not be XML")
        endif()
    endif()
endif()
file(RENAME "${_tmp}" "${OUTPUT}")
