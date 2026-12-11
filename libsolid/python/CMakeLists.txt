# Python binding of libsolid: the extension libsolid._core and the pure Python package around it.
#
# Build tree layout (what the tests import): ${CMAKE_BINARY_DIR}/python/libsolid/
# The build interpreter is SOLID_INSTALL_PYTHON, the system one (cmake/SolidInstallPython.cmake),
# unless Python_EXECUTABLE is given: for development, -DPython_EXECUTABLE=<.venv/bin/python>.

find_package(Python 3.12 REQUIRED COMPONENTS Interpreter Development.Module Development.SABIModule)

# nanobind: the one of the build interpreter, else the system package. The wheel only has the
# former, installed in its isolated build environment.
if(SKBUILD)
    if(NOT DEFINED nanobind_ROOT AND NOT nanobind_DIR)
        execute_process(
            COMMAND "${Python_EXECUTABLE}" -m nanobind --cmake_dir
            OUTPUT_VARIABLE _solid_nanobind_dir
            OUTPUT_STRIP_TRAILING_WHITESPACE
            RESULT_VARIABLE _solid_nanobind_result)
        if(NOT _solid_nanobind_result EQUAL 0)
            message(FATAL_ERROR "nanobind is not installed for ${Python_EXECUTABLE}")
        endif()
        set(nanobind_ROOT "${_solid_nanobind_dir}")
    endif()
    find_package(nanobind 3.1 CONFIG REQUIRED)
else()
    # A nanobind found for another interpreter is looked up again: the cached directory would
    # keep pointing into its environment. One given by the user is kept.
    if(DEFINED CACHE{SOLID_NANOBIND_PYTHON}
            AND NOT "$CACHE{SOLID_NANOBIND_PYTHON}" STREQUAL "${Python_EXECUTABLE}"
            AND "$CACHE{nanobind_DIR}" STREQUAL "$CACHE{SOLID_NANOBIND_FOUND_DIR}")
        unset(nanobind_DIR CACHE)
    endif()
    set(_solid_nanobind_searched FALSE)
    if(NOT nanobind_DIR)
        set(_solid_nanobind_searched TRUE)
        if(NOT DEFINED nanobind_ROOT)
            execute_process(
                COMMAND "${Python_EXECUTABLE}" -I -B -m nanobind --cmake_dir
                OUTPUT_VARIABLE _solid_nanobind_dir
                OUTPUT_STRIP_TRAILING_WHITESPACE
                RESULT_VARIABLE _solid_nanobind_result
                ERROR_QUIET)
            if(_solid_nanobind_result EQUAL 0)
                set(nanobind_ROOT "${_solid_nanobind_dir}")
            endif()
        endif()
    endif()
    # Not through PATH, which an activated virtual environment changes, nor the package registries.
    find_package(nanobind 3.1 CONFIG QUIET
        NO_SYSTEM_ENVIRONMENT_PATH
        NO_CMAKE_PACKAGE_REGISTRY
        NO_CMAKE_SYSTEM_PACKAGE_REGISTRY)
    if(NOT nanobind_FOUND)
        message(FATAL_ERROR
            "nanobind 3.1 or later was found neither for ${Python_EXECUTABLE} nor in the system "
            "prefixes (versions seen: '${nanobind_CONSIDERED_VERSIONS}'). Install your "
            "distribution's nanobind package (for example `nanobind` on Arch Linux). For development, "
            "run `uv sync --no-install-project` and configure with "
            "-DPython_EXECUTABLE=${PROJECT_SOURCE_DIR}/.venv/bin/python")
    endif()
    set(SOLID_NANOBIND_PYTHON "${Python_EXECUTABLE}"
        CACHE INTERNAL "Interpreter that nanobind was looked up for")
    if(_solid_nanobind_searched)
        set(SOLID_NANOBIND_FOUND_DIR "${nanobind_DIR}"
            CACHE INTERNAL "nanobind_DIR found by the lookup")
    endif()
endif()

set(SOLID_PYTHON_STAGING "${CMAKE_BINARY_DIR}/python" CACHE INTERNAL "Importable build tree package")
set(_package_dir "${SOLID_PYTHON_STAGING}/libsolid")
set(_source_package_dir "${CMAKE_CURRENT_SOURCE_DIR}/libsolid")

nanobind_add_module(solid_core STABLE_ABI NB_STATIC bindings.cpp)
set_target_properties(solid_core PROPERTIES
    OUTPUT_NAME _core
    LIBRARY_OUTPUT_DIRECTORY "${_package_dir}"
    # No config subdirectory with multi-config generators.
    LIBRARY_OUTPUT_DIRECTORY_DEBUG "${_package_dir}"
    LIBRARY_OUTPUT_DIRECTORY_RELEASE "${_package_dir}"
    LIBRARY_OUTPUT_DIRECTORY_RELWITHDEBINFO "${_package_dir}")
target_link_libraries(solid_core PRIVATE Solid::solid)
target_compile_definitions(solid_core PRIVATE SOLID_PYTHON_VERSION="${PROJECT_VERSION}")
# nanobind and Python headers are not ours: keep them out of the warning flags.
target_include_directories(solid_core SYSTEM PRIVATE
    "${NB_DIR}/include" "${NB_DIR}/ext/robin_map/include" ${Python_INCLUDE_DIRS})
solid_set_warnings(solid_core)

# Pure Python files, copied next to the extension so that the build tree is importable.
file(GLOB _python_sources CONFIGURE_DEPENDS
    "${_source_package_dir}/*.py" "${_source_package_dir}/*.pyi" "${_source_package_dir}/py.typed")
add_custom_target(solid_python_package ALL
    COMMAND ${CMAKE_COMMAND} -E make_directory "${_package_dir}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_python_sources} "${_package_dir}"
    DEPENDS ${_python_sources}
    COMMENT "Staging the libsolid Python package in ${_package_dir}"
    VERBATIM)
add_dependencies(solid_python_package solid_core)

# Environment of every process importing the extension: libf3d pulls jemalloc through OpenUSD,
# which needs more static TLS than glibc reserves by default. Must be set before Python starts.
set(SOLID_PYTHON_ENVIRONMENT
    "GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096"
    "PYTHONPATH=${SOLID_PYTHON_STAGING}"
    "PYTHONDONTWRITEBYTECODE=1"
    CACHE INTERNAL "Environment for Python processes importing libsolid")

# Regenerates the checked-in stub (libsolid/python/libsolid/_core.pyi). Not part of ALL: the
# stub is committed and python.stubs_current fails when it is out of date.
set(_stub_cache "${CMAKE_BINARY_DIR}/test-cache")
set(_stub_command
    ${CMAKE_COMMAND} -E env ${SOLID_PYTHON_ENVIRONMENT} "XDG_CACHE_HOME=${_stub_cache}"
    "${Python_EXECUTABLE}" -m nanobind.stubgen -q -i "${SOLID_PYTHON_STAGING}"
    -m libsolid._core -p "${CMAKE_CURRENT_SOURCE_DIR}/stubgen_patterns.txt")
add_custom_target(solid_python_stubs
    COMMAND ${_stub_command} -o "${_source_package_dir}/_core.pyi"
    DEPENDS solid_python_package
    COMMENT "Generating libsolid/_core.pyi"
    VERBATIM)
set(SOLID_PYTHON_STUB_COMMAND "${_stub_command}" CACHE INTERNAL "stubgen command line")

# Installation. In a wheel (scikit-build-core) the pure Python files come from wheel.packages.
if(SKBUILD)
    # libsolid.so.<SOLID_SOVERSION> is installed in the same directory (see libsolid/CMakeLists.txt).
    set_target_properties(solid_core PROPERTIES INSTALL_RPATH "$ORIGIN")
    install(TARGETS solid_core LIBRARY DESTINATION libsolid)
else()
    # The package (component Python) goes to the private directory of the application, or with
    # SOLID_FRONTEND=none to the platlib: see solid_configure_install_python().
    set(_solid_install_package "${SOLID_INSTALL_LIBSOLID_PYTHONDIR}/libsolid")
    solid_install_scope()  # Must stay the first install rule of this directory.
    solid_install_directories(Python "${_solid_install_package}")
    solid_install_rpath(solid_core "${_solid_install_package}")
    install(TARGETS solid_core
        LIBRARY DESTINATION "${_solid_install_package}"
            COMPONENT Python)
    install(FILES ${_python_sources}
        DESTINATION "${_solid_install_package}"
        COMPONENT Python)
    # Without a frontend, the user imports the package: say where it is.
    if(SOLID_FRONTEND STREQUAL "none")
        install(CODE "
set(_solid_pythondir [==[${SOLID_INSTALL_LIBSOLID_PYTHONDIR}]==])
set(_solid_python [==[${SOLID_INSTALL_PYTHON}]==])" COMPONENT Python)
        install(CODE [[
cmake_path(ABSOLUTE_PATH _solid_pythondir BASE_DIRECTORY "${CMAKE_INSTALL_PREFIX}/" NORMALIZE)
message(STATUS "Solid: the libsolid Python package is in ${_solid_pythondir}: add it to "
    "PYTHONPATH if ${_solid_python} does not search it")]] COMPONENT Python)
    endif()
endif()
