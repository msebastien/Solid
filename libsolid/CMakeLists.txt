include(GenerateExportHeader)
include(GNUInstallDirs)

find_package(Threads REQUIRED)

# gl_context.cpp includes <EGL/egl.h> and <EGL/eglext.h> to tell which context is current. The
# library itself is found at run time (dlopen): only the development headers are needed.
find_package(OpenGL QUIET COMPONENTS EGL)
if(NOT TARGET OpenGL::EGL)
    message(FATAL_ERROR
        "The EGL development headers (EGL/egl.h, EGL/eglext.h) are required to build libsolid "
        "but were not found. Install your distribution's EGL development package (for example "
        "libegl-dev or libglvnd-dev on Debian/Ubuntu, libglvnd-devel on Fedora, libglvnd on "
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
    solid/camera_controller.cpp
    solid/engine.cpp
    solid/gl_context.cpp
    solid/model_navigator.cpp
    solid/render_settings.cpp
    solid/runtime.cpp
    solid/viewer.cpp)
add_library(Solid::solid ALIAS solid)

# Run path: next to the consumers (the Python extension, the Qt plugin, a prefix lib dir), plus
# the directory of libf3d when it is not in a system directory (a prefix such as /opt/f3d):
# without it, libsolid could not be loaded from the build tree nor from an install, short of
# setting LD_LIBRARY_PATH. A wheel must not embed the build machine's path.
set(_solid_rpath "$ORIGIN")
get_target_property(_solid_f3d_library f3d::libf3d LOCATION)
if(_solid_f3d_library AND NOT SKBUILD)
    cmake_path(GET _solid_f3d_library PARENT_PATH _solid_f3d_libdir)
    if(NOT _solid_f3d_libdir IN_LIST CMAKE_CXX_IMPLICIT_LINK_DIRECTORIES)
        list(APPEND _solid_rpath "${_solid_f3d_libdir}")
    endif()
endif()

set_target_properties(solid PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
    VERSION ${PROJECT_VERSION}
    SOVERSION 0
    INSTALL_RPATH "${_solid_rpath}"
    # CMake otherwise writes a run path made of empty entries (meaning the current directory)
    # derived from the f3d package: the run path above is used for the build tree too.
    BUILD_WITH_INSTALL_RPATH ON)
if(SKBUILD)
    # A wheel cannot hold symbolic links: ship a single file, libsolid.so.0.
    set_target_properties(solid PROPERTIES VERSION 0)
endif()
generate_export_header(solid
    BASE_NAME SOLID
    EXPORT_FILE_NAME "${CMAKE_CURRENT_BINARY_DIR}/include/solid/export.hpp")
target_compile_features(solid PUBLIC cxx_std_23)
target_include_directories(solid
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
target_compile_definitions(solid PRIVATE
    SOLID_VERSION="${PROJECT_VERSION}"
    SOLID_F3D_PLUGIN_DIR="${SOLID_F3D_PLUGIN_DIR}")
# libf3d stays a shared system dependency; no f3d type appears in the public headers.
target_link_libraries(solid
    PRIVATE f3d::libf3d ${CMAKE_DL_LIBS} $<COMPILE_ONLY:OpenGL::EGL>
    PUBLIC Threads::Threads)
solid_set_warnings(solid)

# Installation. In a wheel (scikit-build-core) the library goes next to the extension module.
if(SKBUILD)
    install(TARGETS solid LIBRARY DESTINATION libsolid NAMELINK_SKIP)
else()
    install(TARGETS solid LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}")
    # Headers and sources share one directory, so the public headers are listed explicitly: the
    # others (engine_core, f3d_boundary, gl_context, c_numeric_locale) expose f3d types.
    install(FILES
            solid/camera_controller.hpp
            solid/camera_math.hpp
            solid/engine.hpp
            solid/errors.hpp
            solid/model_navigator.hpp
            solid/render_settings.hpp
            solid/runtime.hpp
            solid/scene_model.hpp
            solid/types.hpp
            solid/viewer.hpp
            "${CMAKE_CURRENT_BINARY_DIR}/include/solid/export.hpp"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/solid")
endif()
