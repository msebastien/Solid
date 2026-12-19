# Qt Quick plugin of the Qt frontend: the QML module Solid.Viewer (SolidView, SolidGraphics,
# FileChooserPortal).
# Only configured when SOLID_FRONTEND=qt; nothing else in the project depends on Qt.
#
# Build tree layout (the QML import path, see SOLID_QML_IMPORT_PATH):
#   ${CMAKE_BINARY_DIR}/qml/Solid/Viewer/{qmldir, libsolid_qt_viewerplugin.so, ...}
# The plugin links to libsolid.so, the very file the Python module links to: one process,
# one copy of libsolid.

find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Qml Quick OpenGL DBus)
# FileChooserPortal gives the portal the window to attach its dialog to: KWaylandExtras::exportToplevel
# (xdg-foreign) needs KWindowSystem 6.28.
find_package(KF6WindowSystem 6.28 REQUIRED)

set(CMAKE_AUTOMOC ON)
qt_policy(SET QTP0001 NEW) # resources of the module under :/qt/qml/
set(SOLID_QML_IMPORT_PATH "${CMAKE_BINARY_DIR}/qml" CACHE INTERNAL
    "Directory to add to the QML import path to import Solid.Viewer from the build tree")
set(QT_QML_OUTPUT_DIRECTORY "${SOLID_QML_IMPORT_PATH}")

# One shared library is both the backing library of the module and its QML plugin, so that the
# tests can also link it and call the C++ types directly.
qt_add_library(solid_qt_viewer SHARED)
qt_add_qml_module(solid_qt_viewer
    URI Solid.Viewer
    VERSION 1.0
    PLUGIN_TARGET solid_qt_viewer
    DEPENDENCIES QtQuick
    SOURCES
        conversions.cpp
        conversions.hpp
        file_chooser_portal.cpp
        file_chooser_portal.hpp
        portal_wire.cpp
        portal_wire.hpp
        solid_graphics.cpp
        solid_graphics.hpp
        solid_view.cpp
        solid_view.hpp
        viewer_link.cpp
        viewer_link.hpp)

target_link_libraries(solid_qt_viewer
    PUBLIC Solid::solid Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::OpenGL Qt6::DBus
            KF6::WindowSystem)
# libsolid has a member called emit(): Qt keyword macros must stay off.
target_compile_definitions(solid_qt_viewer PUBLIC QT_NO_KEYWORDS)
target_include_directories(solid_qt_viewer PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
solid_set_warnings(solid_qt_viewer)

# -- Installation (component Application) --------------------------------------------------
# The module goes to <prefix>/lib/<app ID>/qml/Solid/Viewer, a QML import path of the installed
# application (_config.py names it). It is installed whenever the plugin is built, with or
# without the Python application: the plugin alone is usable by any Qt program. A run path
# relative to the plugin finds libsolid.so (and libf3d) for any prefix. What the module is made
# of comes from the module itself (qt_query_qml_module), not from a list that could drift: the
# library (which is also the plugin), the qmldir and the type information. The `*_dir_map.qrc`
# of the build tree is not part of it.
if(NOT SKBUILD)
    qt_query_qml_module(solid_qt_viewer
        TARGET_PATH _module_path QMLDIR _qmldir TYPEINFO _typeinfo)
    set(_module_dir "${SOLID_INSTALL_PKGLIBDIR}/qml/${_module_path}")
    cmake_path(GET _typeinfo FILENAME _typeinfo_name)
    set(SOLID_QT_PLUGIN_INSTALL_DIR "${_module_dir}" CACHE INTERNAL
        "Prefix-relative directory of the installed Solid.Viewer module")
    set(SOLID_QT_PLUGIN_TYPEINFO "${_typeinfo_name}" CACHE INTERNAL
        "File name of the type information of the installed Solid.Viewer module")

    solid_install_scope()  # Must stay the first install rule of this directory.
    solid_install_directories(Application "${_module_dir}")
    solid_install_rpath(solid_qt_viewer "${_module_dir}")
    install(TARGETS solid_qt_viewer
        LIBRARY DESTINATION "${_module_dir}"
            COMPONENT Application)
    # The type information is a byproduct of the library's build (CMake 4.5 asks to say so, for
    # the install preparation targets; older versions do not know the option).
    set(_build_depends "")
    if(CMAKE_VERSION VERSION_GREATER_EQUAL 4.5)
        set(_build_depends BUILD_DEPENDS solid_qt_viewer)
    endif()
    install(FILES "${_qmldir}" "${_typeinfo}"
        DESTINATION "${_module_dir}"
        COMPONENT Application
        ${_build_depends})
endif()
