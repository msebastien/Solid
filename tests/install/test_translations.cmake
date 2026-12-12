# The rule that installs the translations (solid_install_translations(), cmake/SolidTranslations.
# cmake), with a catalog of a made-up language that tests/install/translations compiles, so the test
# does not depend on the languages that are shipped. A project of its own is configured, built and installed into DESTDIR under
# umask 077.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")

solid_test_setup(translations)
set(_build "${SOLID_SCRATCH}/build")
set(_destdir "${SOLID_SCRATCH}/destdir")

foreach(_step IN ITEMS configure build)
    if(_step STREQUAL "configure")
        set(_command ${CMAKE_COMMAND} -S "${CMAKE_CURRENT_LIST_DIR}/translations" -B "${_build}"
            "-DSOLID_REPOSITORY=${SOLID_SOURCE_DIR}")
    else()
        set(_command ${CMAKE_COMMAND} --build "${_build}")
    endif()
    execute_process(COMMAND ${_command}
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _output)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR "${_step} of the translations project failed:\n${_output}")
    endif()
endforeach()

set(ENV{DESTDIR} "${_destdir}")
solid_install("${_build}" --prefix /usr/local)
solid_check_files("${_destdir}" "usr/local/share/locale/xx/LC_MESSAGES/solid.mo")
solid_check_modes("${_destdir}/usr/local" "${_destdir}/usr/local")
solid_check_manifest(install_manifest_destdir /usr/local "share/locale/xx/LC_MESSAGES/solid.mo")

# The catalog is the one that was compiled from the .po.
if(SOLID_MSGUNFMT)
    execute_process(
        COMMAND "${SOLID_MSGUNFMT}" "${_destdir}/usr/local/share/locale/xx/LC_MESSAGES/solid.mo"
        RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _errors)
    if(NOT _result EQUAL 0 OR NOT _output MATCHES "msgstr \"Ouvrir xx\"")
        message(FATAL_ERROR "the installed catalog is not the translation: ${_output}${_errors}")
    endif()
    message(STATUS "the installed solid.mo holds the translation")
endif()
