# Run by `cmake --install`: writes one file of the application from a template (see
# solid_install_generated() in SolidInstallApp.cmake, which writes the scripts that call it).
#
# The values that depend on the prefix, which is only known now, are the reason for this: an
# installed launcher or _config.py names absolute paths of the prefix it was installed to. Nothing
# is written but the destination: the template is expanded in memory (a first `sudo` install must
# not leave root-owned files in the build tree).
include_guard(GLOBAL)
cmake_policy(VERSION 3.28)

# Reports the line that cannot be embedded safely, naming the file and the variable.
function(_solid_generate_reject_control name value)
    string(FIND "${value}" "\n" _newline)
    string(FIND "${value}" "\r" _return)
    if(NOT _newline EQUAL -1 OR NOT _return EQUAL -1)
        message(FATAL_ERROR
            "Solid: ${name} holds a line break, which no generated file can embed safely")
    endif()
endfunction()

# Escapes <value> to sit inside a double-quoted string of the target language: <escape> is
# python (a string literal), shell (sh, inside "...") or desktop (the Exec= key of a desktop
# entry, where the quoting follows the Desktop Entry specification: an argument holding a
# reserved character is double-quoted, `%` is written `%%`, and the backslashes are doubled once
# more for the escaping of the value itself).
function(_solid_generate_escape escape value out)
    if(escape STREQUAL "none")
        set(_result "${value}")
    elseif(escape STREQUAL "python" OR escape STREQUAL "shell")
        string(REPLACE "\\" "\\\\" _result "${value}")
        string(REPLACE "\"" "\\\"" _result "${_result}")
        if(escape STREQUAL "shell")
            string(REPLACE "$" "\\$" _result "${_result}")
            string(REPLACE "`" "\\`" _result "${_result}")
        endif()
    elseif(escape STREQUAL "desktop")
        set(_result "${value}")
        string(REPLACE "%" "%%" _result "${_result}")
        set(_reserved FALSE)
        # The reserved characters of the specification, plus the space and the tab.
        foreach(_character IN ITEMS " " "\t" "\"" "'" "\\" ">" "<" "~" "|" "&" ";" "$" "*" "?"
                "#" "(" ")" "`")
            string(FIND "${_result}" "${_character}" _position)
            if(NOT _position EQUAL -1)
                set(_reserved TRUE)
            endif()
        endforeach()
        if(_reserved)
            # Inside the quotes: \ " ` $ are escaped by a backslash...
            string(REPLACE "\\" "\\\\" _result "${_result}")
            string(REPLACE "\"" "\\\"" _result "${_result}")
            string(REPLACE "`" "\\`" _result "${_result}")
            string(REPLACE "$" "\\$" _result "${_result}")
            # ... and every backslash of the result is doubled for the value of the key.
            string(REPLACE "\\" "\\\\" _result "${_result}")
            set(_result "\"${_result}\"")
        endif()
    else()
        message(FATAL_ERROR "Solid: unknown escaping '${escape}'")
    endif()
    set(${out} "${_result}" PARENT_SCOPE)
endfunction()

# solid_generate_install_file(TEMPLATE <file> DESTINATION <dir> NAME <name> [PROGRAM]
#     [ESCAPE <none|python|shell|desktop>] [PATH_LISTS <variable>...] VARIABLES <NAME=value>...)
#
# Writes $ENV{DESTDIR}<dir>/<name> from the template, with the usual rules of the install rules:
# - <dir> (prefix-relative or absolute) and its missing parents are created with mode 755;
# - a value may hold @PREFIX@, replaced by the prefix of this install (without DESTDIR). A
#   PATH_LISTS variable is a list of paths joined with ":" (PYTHONPATH): ":" cannot be escaped
#   there, so a prefix that holds one is refused;
# - the values are escaped for the language of the file (ESCAPE) and expanded in memory with
#   string(CONFIGURE @ONLY). A @NAME@ of the template that is not in VARIABLES is an error: it
#   would silently become empty;
# - an existing symlink at the destination is removed first (file(WRITE) would follow it);
# - the file is 644, or 755 with PROGRAM, whether it was written or already identical;
# - it is added to CMAKE_INSTALL_MANIFEST_FILES without DESTDIR.
function(solid_generate_install_file)
    cmake_parse_arguments(PARSE_ARGV 0 _arg "PROGRAM" "TEMPLATE;DESTINATION;NAME;ESCAPE"
        "PATH_LISTS;VARIABLES")
    if(NOT COMMAND solid_make_install_directory)
        message(FATAL_ERROR "Solid: the install scope was not decided before ${_arg_NAME}")
    endif()
    if(NOT _arg_ESCAPE)
        set(_arg_ESCAPE none)
    endif()

    # The prefix without DESTDIR and without a trailing slash: CMake passes "/" as an empty prefix,
    # and so is it here.
    string(REGEX REPLACE "/+$" "" _prefix "${CMAKE_INSTALL_PREFIX}")
    cmake_path(ABSOLUTE_PATH _arg_DESTINATION BASE_DIRECTORY "${_prefix}/"
        OUTPUT_VARIABLE _directory)
    set(_path "${_directory}/${_arg_NAME}")

    # Variables: NAME=value.
    set(_names "")
    foreach(_assignment IN LISTS _arg_VARIABLES)
        if(NOT _assignment MATCHES "^([A-Za-z_][A-Za-z0-9_]*)=(.*)$")
            message(FATAL_ERROR "Solid: '${_assignment}' is not NAME=value (${_arg_NAME})")
        endif()
        set(_name "${CMAKE_MATCH_1}")
        set(_value "${CMAKE_MATCH_2}")
        if(_name IN_LIST _arg_PATH_LISTS)
            string(FIND "${_prefix}" ":" _colon)
            string(FIND "${_value}" "@PREFIX@" _uses_prefix)
            if(NOT _colon EQUAL -1 AND NOT _uses_prefix EQUAL -1)
                message(FATAL_ERROR
                    "Solid: the prefix '${_prefix}' holds a ':', which ${_name} (a path list of "
                    "${_arg_NAME}) cannot hold: choose another prefix")
            endif()
        endif()
        string(REPLACE "@PREFIX@" "${_prefix}" _value "${_value}")
        _solid_generate_reject_control("${_name}" "${_value}")
        _solid_generate_escape("${_arg_ESCAPE}" "${_value}" _escaped)
        list(APPEND _names "${_name}")
        set(_value_${_name} "${_escaped}")
    endforeach()

    file(READ "${_arg_TEMPLATE}" _template)
    string(REGEX MATCHALL "@[A-Za-z_][A-Za-z0-9_]*@" _placeholders "${_template}")
    set(_unknown "")
    foreach(_placeholder IN LISTS _placeholders)
        string(REGEX REPLACE "^@(.*)@$" "\\1" _name "${_placeholder}")
        if(NOT _name IN_LIST _names)
            list(APPEND _unknown "${_placeholder}")
        endif()
    endforeach()
    if(_unknown)
        list(REMOVE_DUPLICATES _unknown)
        message(FATAL_ERROR
            "Solid: ${_arg_TEMPLATE} has placeholders that nothing gives a value to: ${_unknown}")
    endif()
    foreach(_name IN LISTS _names)
        set(${_name} "${_value_${_name}}")
    endforeach()
    string(CONFIGURE "${_template}" _content @ONLY)

    solid_make_install_directory("${_directory}")
    set(_target "$ENV{DESTDIR}${_path}")
    set(_write TRUE)
    if(IS_SYMLINK "${_target}")
        file(REMOVE "${_target}")
    elseif(EXISTS "${_target}" AND NOT IS_DIRECTORY "${_target}")
        file(READ "${_target}" _existing)
        if(_existing STREQUAL _content)
            set(_write FALSE)
        endif()
    endif()
    if(_write)
        message(STATUS "Installing: ${_target}")
        file(WRITE "${_target}" "${_content}")
    else()
        message(STATUS "Up-to-date: ${_target}")
    endif()
    set(_permissions OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ)
    if(_arg_PROGRAM)
        list(APPEND _permissions OWNER_EXECUTE GROUP_EXECUTE WORLD_EXECUTE)
    endif()
    file(CHMOD "${_target}" PERMISSIONS ${_permissions})

    list(APPEND CMAKE_INSTALL_MANIFEST_FILES "${_path}")
    set(CMAKE_INSTALL_MANIFEST_FILES "${CMAKE_INSTALL_MANIFEST_FILES}" PARENT_SCOPE)
endfunction()
