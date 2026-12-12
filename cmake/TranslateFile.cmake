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
# The output keeps the @NAME@ placeholders of the template. A translation that holds one would
# be emptied by configure_file or would make the install fail, and no validator notices, so such
# a result is refused here.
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
    list(REMOVE_DUPLICATES _found)
    foreach(_name IN LISTS _found)
        if(NOT _name IN_LIST _wanted)
            file(REMOVE "${_tmp}")
            message(FATAL_ERROR "a translation holds ${_name}, which ${TEMPLATE} does not: "
                "placeholders are filled in by the build, never by a translation")
        endif()
    endforeach()
endif()
file(RENAME "${_tmp}" "${OUTPUT}")
