# solid_common: the toolkit-free Python code shared by the GTK and Qt frontends.
#
# Staged next to the libsolid package so that tests and launchers import it from the build tree.
# Needs the Python binding (it imports libsolid).

# The source-tree _config.py holds defaults only: the staged one is generated.
file(GLOB _common_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/solid_common/*.py")
list(FILTER _common_sources EXCLUDE REGEX "/_config\\.py$")
# What a frontend installs besides the staged _config.py (src/common installs nothing itself: only
# a frontend makes an application).
set(SOLID_COMMON_SOURCES "${_common_sources}" CACHE INTERNAL "Python sources of solid_common")

set(SOLID_COMMON_STAGING "${CMAKE_BINARY_DIR}/common-python"
    CACHE INTERNAL "Importable solid_common package")
configure_file(solid_common/_config.py.in "${SOLID_COMMON_STAGING}/solid_common/_config.py" @ONLY)
add_custom_target(solid_common_package ALL
    COMMAND ${CMAKE_COMMAND} -E make_directory "${SOLID_COMMON_STAGING}/solid_common"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_common_sources}
        "${SOLID_COMMON_STAGING}/solid_common"
    DEPENDS ${_common_sources}
    COMMENT "Staging solid_common in ${SOLID_COMMON_STAGING}"
    VERBATIM)
