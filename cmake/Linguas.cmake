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
        # Read as one text, never as a list of lines: a comment with a "[" or a ";" would merge or
        # cut the elements of such a list, and swallow the language on the next line.
        file(READ "${linguas_file}" _text)
        string(REPLACE "\r" "" _text "${_text}")
        string(REGEX REPLACE "(^|\n)#[^\n]*" "\n" _text "${_text}")
        if(_text MATCHES "([^\n]*#[^\n]*)")
            message(FATAL_ERROR "${linguas_file}: \"${CMAKE_MATCH_1}\": msgfmt only reads a comment "
                "on a line of its own, whose first character is #")
        endif()
        string(REGEX MATCHALL "[^ \t\n]+" _languages "${_text}")
    endif()
    set(${out_languages} "${_languages}" PARENT_SCOPE)
endfunction()
