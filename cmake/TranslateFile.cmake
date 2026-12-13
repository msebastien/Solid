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
# translated line, and no validator notices, so such a result is refused here. For an XML file,
# a bare "&" is refused as well: msgfmt --xml escapes < and > in a translation, not &.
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
    execute_process(
        COMMAND "${MSGFMT}" "--${TYPE}" "--template=${TEMPLATE}" -d "${PO_DIR}" -o "${_tmp}"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _messages ERROR_VARIABLE _messages)
    if(NOT _result EQUAL 0)
        file(REMOVE "${_tmp}")
        message(FATAL_ERROR "msgfmt --${TYPE} failed on ${TEMPLATE}:\n${_messages}")
    endif()
    file(READ "${_tmp}" _translated)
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
                "does not escape it, so ${OUTPUT} would not be XML. Leave it out of the message, "
                "which the desktop entry shares with the metainfo")
        endif()
    endif()
endif()
file(RENAME "${_tmp}" "${OUTPUT}")
