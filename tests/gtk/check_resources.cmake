# Fails unless the compiled bundle holds every .ui file of src/gtk/data/ui and the app icon.
execute_process(
    COMMAND "${GRESOURCE_TOOL}" list "${RESOURCE_FILE}"
    OUTPUT_VARIABLE _listing RESULT_VARIABLE _result)
if(NOT _result EQUAL 0)
    message(FATAL_ERROR "gresource cannot read ${RESOURCE_FILE}")
endif()
foreach(_file IN LISTS UI_FILES)
    get_filename_component(_name "${_file}" NAME)
    string(FIND "${_listing}" "${PREFIX}/ui/${_name}" _position)
    if(_position EQUAL -1)
        message(FATAL_ERROR "${_name} is missing from the resource bundle (data/solid.gresource.xml.in)")
    endif()
endforeach()
string(FIND "${_listing}" "${PREFIX}/icons/hicolor/scalable/apps/" _position)
if(_position EQUAL -1)
    message(FATAL_ERROR "the application icon is missing from the resource bundle")
endif()
