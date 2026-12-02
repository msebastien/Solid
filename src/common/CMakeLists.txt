# solid_common: the toolkit-free Python code shared by the GTK and Qt frontends.
#
# Staged next to the libsolid package so that tests and launchers import it from the build tree.
# Needs the Python binding (it imports libsolid).
file(GLOB _common_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/solid_common/*.py")

set(SOLID_COMMON_STAGING "${CMAKE_BINARY_DIR}/common-python"
    CACHE INTERNAL "Importable solid_common package")
add_custom_target(solid_common_package ALL
    COMMAND ${CMAKE_COMMAND} -E make_directory "${SOLID_COMMON_STAGING}/solid_common"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_common_sources}
        "${SOLID_COMMON_STAGING}/solid_common"
    DEPENDS ${_common_sources}
    COMMENT "Staging solid_common in ${SOLID_COMMON_STAGING}"
    VERBATIM)
