# The languages of translations/LINGUAS, as the GNU format has it: languages separated by
# whitespace, on one or several lines; "#" starts a comment; empty lines and CRLF are fine.
#
# solid_read_linguas(<out-var> <LINGUAS file>)
#   <out-var> receives the list of the languages (empty without a file).
function(solid_read_linguas out_languages linguas_file)
    set(_languages "")
    if(EXISTS "${linguas_file}")
        file(STRINGS "${linguas_file}" _lines)
        foreach(_line IN LISTS _lines)
            string(REGEX REPLACE "#.*$" "" _line "${_line}")
            string(REGEX REPLACE "[ \t\r]+" ";" _line "${_line}")
            foreach(_language IN LISTS _line)
                if(NOT _language STREQUAL "")
                    list(APPEND _languages "${_language}")
                endif()
            endforeach()
        endforeach()
    endif()
    set(${out_languages} "${_languages}" PARENT_SCOPE)
endfunction()
