# A project that only knows an installed libsolid (see ../test_consumer.cmake).
cmake_minimum_required(VERSION 3.28)

project(SolidConsumer LANGUAGES CXX)

# No CMAKE_CXX_STANDARD: Solid::solid must ask for C++23 itself.
set(CMAKE_CXX_EXTENSIONS OFF)

# The package is compatible within one minor version only.
string(REGEX MATCH "^([0-9]+)\\.([0-9]+)" _version "${SOLID_VERSION}")
math(EXPR _next_minor "${CMAKE_MATCH_2} + 1")
find_package(Solid "${CMAKE_MATCH_1}.${_next_minor}" CONFIG QUIET)
if(Solid_FOUND)
    message(FATAL_ERROR "Solid ${Solid_VERSION} accepted a request for the next minor version")
endif()
find_package(Solid "${_version}" CONFIG REQUIRED)

# A libsolid installed elsewhere on the system must not stand in for the tested one.
cmake_path(IS_PREFIX SOLID_PREFIX "${Solid_DIR}" NORMALIZE _inside)
if(NOT _inside)
    message(FATAL_ERROR "found Solid in ${Solid_DIR}, not below ${SOLID_PREFIX}")
endif()

# What the package says about the library: the SONAME version.
if(NOT Solid_SOVERSION STREQUAL SOLID_SOVERSION)
    message(FATAL_ERROR "Solid_SOVERSION is '${Solid_SOVERSION}', not '${SOLID_SOVERSION}'")
endif()
get_target_property(_configs Solid::solid IMPORTED_CONFIGURATIONS)
list(GET _configs 0 _config)
get_target_property(_soname Solid::solid "IMPORTED_SONAME_${_config}")
if(NOT _soname STREQUAL "libsolid.so.${SOLID_SOVERSION}")
    message(FATAL_ERROR "Solid::solid has the SONAME '${_soname}', not libsolid.so.${SOLID_SOVERSION}")
endif()

# Every installed header compiles, with the installed include directory only.
set(_include_dir "${SOLID_PREFIX}/${SOLID_INCLUDEDIR}")
file(GLOB_RECURSE _headers RELATIVE "${_include_dir}" "${_include_dir}/solid/*.hpp")
list(TRANSFORM _headers PREPEND "#include \"")
list(TRANSFORM _headers APPEND "\"")
list(JOIN _headers "\n" _includes)
file(CONFIGURE OUTPUT all_headers.cpp CONTENT "${_includes}\n" @ONLY)

add_executable(solid_consumer main.cpp "${CMAKE_CURRENT_BINARY_DIR}/all_headers.cpp")
target_link_libraries(solid_consumer PRIVATE Solid::solid)
# As for libsolid itself (cmake/SolidWarnings.cmake).
target_compile_options(solid_consumer PRIVATE
    -Wall -Wextra -Wpedantic -Wshadow -Wconversion
    $<$<BOOL:${SOLID_WARNINGS_AS_ERRORS}>:-Werror>)
