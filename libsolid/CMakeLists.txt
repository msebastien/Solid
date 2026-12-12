include(GenerateExportHeader)

find_package(Threads REQUIRED)

# The private OpenGL code (src/internal/) includes the EGL, GLX and Xlib headers to name types
# and constants. The libraries themselves are resolved at run time (dlopen): only the
# development headers are needed, and libsolid links none of them.
find_package(OpenGL QUIET COMPONENTS EGL GLX)
if(NOT TARGET OpenGL::EGL)
    message(FATAL_ERROR
        "The EGL development headers (EGL/egl.h, EGL/eglext.h) are required to build libsolid "
        "but were not found. Install your distribution's EGL development package (for example "
        "libegl-dev or libglvnd-dev on Debian/Ubuntu, libglvnd-devel on Fedora, libglvnd on "
        "Arch Linux), then configure again.")
endif()
find_package(X11 QUIET)
find_path(SOLID_GLCOREARB_INCLUDE_DIR GL/glcorearb.h)
if(NOT TARGET OpenGL::GLX OR NOT TARGET X11::X11 OR NOT SOLID_GLCOREARB_INCLUDE_DIR)
    message(FATAL_ERROR
        "The OpenGL, GLX and Xlib development headers (GL/glcorearb.h, GL/glx.h, X11/Xlib.h, "
        "X11/Xlibint.h) are required to build libsolid but were not found. Install your "
        "distribution's packages (for example libgl-dev, libglx-dev and libx11-dev on "
        "Debian/Ubuntu, libglvnd-devel and libX11-devel on Fedora, libglvnd and libx11 on "
        "Arch Linux), then configure again.")
endif()

# Default directory for optional dynamic f3d plugins, derived from the f3d CMake package.
cmake_path(SET _solid_f3d_prefix NORMALIZE "${f3d_DIR}/../../..")
if(IS_ABSOLUTE "${f3d_PLUGINS_INSTALL_DIR}")
    set(_solid_f3d_plugin_dir "${f3d_PLUGINS_INSTALL_DIR}")
elseif(f3d_PLUGINS_INSTALL_DIR)
    cmake_path(APPEND _solid_f3d_prefix "${f3d_PLUGINS_INSTALL_DIR}"
        OUTPUT_VARIABLE _solid_f3d_plugin_dir)
else()
    set(_solid_f3d_plugin_dir "")
endif()
set(SOLID_F3D_PLUGIN_DIR "${_solid_f3d_plugin_dir}" CACHE PATH
    "Directory searched for dynamic f3d plugins")

# SHARED: the Python module and the Qt plugin of one process must share a single copy of the
# libsolid state (Runtime initialization, plugins). Only the API marked SOLID_EXPORT is visible.
add_library(solid SHARED
    src/camera_controller.cpp
    src/engine.cpp
    src/internal/f3d_lock.cpp
    src/internal/render_thread.cpp
    src/model_navigator.cpp
    src/render_settings.cpp
    src/runtime.cpp
    src/viewer.cpp)
add_library(Solid::solid ALIAS solid)

# Run path: next to the consumers (the Python extension, the Qt plugin, a prefix lib dir), plus
# the directory of libf3d when it is not in a system directory (a prefix such as /opt/f3d):
# without it, libsolid could not be loaded from the build tree nor from an install, short of
# setting LD_LIBRARY_PATH. A wheel must not embed the build machine's path.
set(_solid_f3d_runpath "")
get_target_property(_solid_f3d_library f3d::libf3d LOCATION)
if(_solid_f3d_library AND NOT SKBUILD)
    cmake_path(GET _solid_f3d_library PARENT_PATH _solid_f3d_libdir)
    if(NOT _solid_f3d_libdir IN_LIST CMAKE_CXX_IMPLICIT_LINK_DIRECTORIES)
        set(_solid_f3d_runpath "${_solid_f3d_libdir}")
    endif()
endif()
set(SOLID_F3D_RUNPATH_DIR "${_solid_f3d_runpath}"
    CACHE INTERNAL "Run path entry of libf3d, empty when it is in a system directory")
set(_solid_rpath "$ORIGIN" ${SOLID_F3D_RUNPATH_DIR})
# libf3d outside of the system directories, in the directory of a user (~/.local): the installed
# libraries load it from there, so the tree can only be installed without root (the install of a
# system-wide Solid refuses it, see cmake/ApplyInstallScope.cmake).
if(NOT SKBUILD)
    foreach(_solid_f3d_dir IN ITEMS "${SOLID_F3D_RUNPATH_DIR}" "${SOLID_F3D_PLUGIN_DIR}")
        if(_solid_f3d_dir STREQUAL "")
            continue()
        endif()
        execute_process(COMMAND stat -L -c %u "${_solid_f3d_dir}"
            OUTPUT_VARIABLE _solid_f3d_owner OUTPUT_STRIP_TRAILING_WHITESPACE
            RESULT_VARIABLE _solid_f3d_stat ERROR_QUIET)
        if(_solid_f3d_stat EQUAL 0 AND _solid_f3d_owner MATCHES "^[0-9]+$"
                AND NOT _solid_f3d_owner EQUAL 0)
            message(WARNING
                "libf3d (or its plugins) is in ${_solid_f3d_dir}, which belongs to the user with "
                "id ${_solid_f3d_owner}. An install without sudo works, but the install as root "
                "(system-wide) refuses it: install libf3d in a directory of root, such as "
                "/usr/local, to install Solid system-wide.")
        endif()
    endforeach()
endif()

set_target_properties(solid PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
    # The file name holds the SOVERSION (libsolid.so.0.0.1.0), so that two SONAMEs of one release
    # never write the same file.
    VERSION ${SOLID_SOVERSION}.${PROJECT_VERSION}
    SOVERSION ${SOLID_SOVERSION}
    INSTALL_RPATH "${_solid_rpath}"
    # CMake otherwise writes a run path made of empty entries (meaning the current directory)
    # derived from the f3d package: the run path above is used for the build tree too.
    BUILD_WITH_INSTALL_RPATH ON)
if(SKBUILD)
    # A wheel cannot hold symbolic links: ship a single file, libsolid.so.<SOLID_SOVERSION>.
    set_target_properties(solid PROPERTIES VERSION ${SOLID_SOVERSION})
endif()
generate_export_header(solid
    BASE_NAME SOLID
    EXPORT_FILE_NAME "${CMAKE_CURRENT_BINARY_DIR}/include/solid/export.hpp")
target_compile_features(solid PUBLIC cxx_std_23)
# include/ holds the public headers only. src/ (private headers in src/internal/, included as
# "internal/<name>.hpp") is private to the library and is never installed.
target_include_directories(solid
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_compile_definitions(solid PRIVATE
    SOLID_VERSION="${PROJECT_VERSION}"
    SOLID_APP_ID="${SOLID_APP_ID}"
    SOLID_F3D_PLUGIN_DIR="${SOLID_F3D_PLUGIN_DIR}")
# libf3d stays a shared system dependency; no f3d type appears in the public headers.
target_link_libraries(solid
    PRIVATE solid_internal f3d::libf3d $<COMPILE_ONLY:OpenGL::EGL>
    PUBLIC Threads::Threads)
solid_set_warnings(solid)

# The private OpenGL code, as objects: part of libsolid, and also linked by the internal tests,
# which cannot reach the symbols that libsolid hides. Never installed.
add_library(solid_internal OBJECT
    src/internal/frame_ring.cpp
    src/internal/gl_api.cpp
    src/internal/gl_context.cpp
    src/internal/shared_egl_context.cpp
    src/internal/shared_gl_context.cpp
    src/internal/shared_glx_context.cpp
    src/internal/x_error_trap.cpp)
set_target_properties(solid_internal PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON)
target_compile_features(solid_internal PUBLIC cxx_std_23)
# The binary include/ holds export.hpp, generated above for the solid target.
target_include_directories(solid_internal
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${CMAKE_CURRENT_BINARY_DIR}/include"
        "${SOLID_GLCOREARB_INCLUDE_DIR}")
target_link_libraries(solid_internal
    PUBLIC ${CMAKE_DL_LIBS} Threads::Threads
    PRIVATE
        $<COMPILE_ONLY:OpenGL::EGL>
        $<COMPILE_ONLY:OpenGL::GLX>
        $<COMPILE_ONLY:X11::X11>)
solid_set_warnings(solid_internal)

# Installation. In a wheel (scikit-build-core) the library goes next to the extension module.
# Elsewhere: the library (component Runtime), and what building against it needs (component
# Development): headers, CMake package and pkg-config file. Development is for a program that
# embeds libsolid: Solid's frontends link the in-tree target, and the Arch packages do not ship it.
# Every destination is relative to the prefix, which is only known at install time (see
# cmake/SolidInstallScope.cmake).
if(SKBUILD)
    install(TARGETS solid LIBRARY DESTINATION libsolid NAMELINK_SKIP)
else()
    include(CMakePackageConfigHelpers)
    solid_install_scope()  # Must stay the first install rule of this directory.
    solid_install_directories(Runtime "${CMAKE_INSTALL_LIBDIR}")
    solid_install_directories(Development
        "${CMAKE_INSTALL_LIBDIR}"
        "${CMAKE_INSTALL_INCLUDEDIR}/solid"
        "${SOLID_INSTALL_CMAKEDIR}"
        "${SOLID_INSTALL_PKGCONFIGDIR}")

    install(TARGETS solid EXPORT SolidTargets
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
            COMPONENT Runtime
            NAMELINK_COMPONENT Development)
    # Only include/ is installed: the private headers (src/internal/) expose f3d types.
    install(DIRECTORY include/solid DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
        COMPONENT Development
        FILES_MATCHING PATTERN "*.hpp")
    install(FILES "${CMAKE_CURRENT_BINARY_DIR}/include/solid/export.hpp"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/solid"
        COMPONENT Development)

    # CMake package: find_package(Solid), target Solid::solid.
    install(EXPORT SolidTargets NAMESPACE Solid::
        DESTINATION "${SOLID_INSTALL_CMAKEDIR}"
        COMPONENT Development)
    configure_package_config_file("${PROJECT_SOURCE_DIR}/cmake/SolidConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/package/SolidConfig.cmake"
        INSTALL_DESTINATION "${SOLID_INSTALL_CMAKEDIR}")
    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/package/SolidConfigVersion.cmake"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMinorVersion)
    install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/package/SolidConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/package/SolidConfigVersion.cmake"
        DESTINATION "${SOLID_INSTALL_CMAKEDIR}"
        COMPONENT Development)

    # pkg-config: the prefix is found from the location of solid.pc itself, so that it is right
    # for any prefix chosen at install time. An absolute CMAKE_INSTALL_LIBDIR gives no such
    # relation: the configured prefix is then written.
    if(IS_ABSOLUTE "${SOLID_INSTALL_PKGCONFIGDIR}")
        set(SOLID_PC_PREFIX "${CMAKE_INSTALL_PREFIX}")
    else()
        file(RELATIVE_PATH _solid_pc_up "/prefix/${SOLID_INSTALL_PKGCONFIGDIR}" "/prefix")
        string(REGEX REPLACE "/$" "" _solid_pc_up "${_solid_pc_up}")
        set(SOLID_PC_PREFIX "\${pcfiledir}/${_solid_pc_up}")
    endif()
    foreach(_dir IN ITEMS LIBDIR INCLUDEDIR)
        if(IS_ABSOLUTE "${CMAKE_INSTALL_${_dir}}")
            set(SOLID_PC_${_dir} "${CMAKE_INSTALL_${_dir}}")
        else()
            set(SOLID_PC_${_dir} "\${prefix}/${CMAKE_INSTALL_${_dir}}")
        endif()
    endforeach()
    configure_file(solid.pc.in "${CMAKE_CURRENT_BINARY_DIR}/package/solid.pc" @ONLY)
    install(FILES "${CMAKE_CURRENT_BINARY_DIR}/package/solid.pc"
        DESTINATION "${SOLID_INSTALL_PKGCONFIGDIR}"
        COMPONENT Development)
endif()
