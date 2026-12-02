# Qt Quick plugin of the Qt frontend: the QML module Solid.Viewer (SolidView, SolidGraphics).
# Only configured when SOLID_FRONTEND=qt; nothing else in the project depends on Qt.
#
# Build tree layout (the QML import path, see SOLID_QML_IMPORT_PATH):
#   ${CMAKE_BINARY_DIR}/qml/Solid/Viewer/{qmldir, libsolid_qt_viewerplugin.so, ...}
# The plugin links to libsolid.so, the very file the Python module links to: one process,
# one copy of libsolid.

find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Qml Quick OpenGL)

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
        solid_graphics.cpp
        solid_graphics.hpp
        solid_view.cpp
        solid_view.hpp
        viewer_link.cpp
        viewer_link.hpp)

target_link_libraries(solid_qt_viewer
    PUBLIC Solid::solid Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::OpenGL)
# libsolid has a member called emit(): Qt keyword macros must stay off.
target_compile_definitions(solid_qt_viewer PUBLIC QT_NO_KEYWORDS)
target_include_directories(solid_qt_viewer PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
solid_set_warnings(solid_qt_viewer)
