# The languages of translations/LINGUAS, as the GNU format has it: languages separated by
# whitespace, on one or several lines; empty lines and CRLF are fine. A comment is a line whose
# first character is "#". msgfmt reads this same file for the desktop entry and the metainfo
# (msgfmt --desktop, --xml) and fails on any other "#" (after a language, or indented), so it is
# refused here too: the .mo files and the translated files then always get the same languages.
#
# solid_read_linguas(<out-var> <LINGUAS file>)
#   <out-var> receives the list of the languages (empty without a file).
function(solid_read_linguas out_languages linguas_file)
    set(_languages "")
    if(EXISTS "${linguas_file}")
        file(STRINGS "${linguas_file}" _lines)
        foreach(_line IN LISTS _lines)
            string(REGEX REPLACE "\r$" "" _line "${_line}")
            if(_line MATCHES "^#")
                continue()
            endif()
            if(_line MATCHES "#")
                message(FATAL_ERROR "${linguas_file}: \"${_line}\": msgfmt only reads a comment "
                    "on a line of its own, whose first character is #")
            endif()
            string(REGEX REPLACE "[ \t]+" ";" _line "${_line}")
            foreach(_language IN LISTS _line)
                if(NOT _language STREQUAL "")
                    list(APPEND _languages "${_language}")
                endif()
            endforeach()
        endforeach()
    endif()
    set(${out_languages} "${_languages}" PARENT_SCOPE)
endfunction()
