#pragma once

/// @file solid_graphics.hpp
/// @brief SolidGraphics, the helper that selects the OpenGL rendering path of Qt Quick.

#include <QtCore/QObject>
#include <QtQml/qqmlregistration.h>

namespace solid::qt {

/// @brief QML singleton (`SolidGraphics`, import `Solid.Viewer`) and C++ helper.
///
/// libsolid draws with desktop OpenGL into a framebuffer object of Qt Quick. Qt Quick
/// otherwise chooses its graphics API (RHI backend) by itself, and could pick Vulkan or
/// OpenGL ES. The application must therefore select desktop OpenGL (a 3.2 core profile with
/// depth and stencil buffers) BEFORE any QQuickWindow exists.
///
/// The window of an application is usually created by the QML file that is loaded, so calling
/// configure() from inside that file is too late. Call it between the creation of the QML
/// engine and the loading of the file of the window, for example:
/// @code
/// engine.addImportPath(importPath);
/// engine.singletonInstance("Solid.Viewer", "SolidGraphics").configure();
/// engine.load(windowFile);
/// @endcode
/// A C++ application may call SolidGraphics::configureGraphics() directly instead, before
/// creating its first QQuickWindow.
class SolidGraphics : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    /// @brief Creates the singleton.
    /// @param[in] parent Owner, normally the QML engine.
    explicit SolidGraphics(QObject* parent = nullptr);

    /// @brief Selects desktop OpenGL (3.2 core, 24 bit depth, 8 bit stencil) for every
    ///        QQuickWindow created from now on.
    ///
    /// Idempotent. GUI thread only.
    /// @return true if the selection is in place. false, with nothing changed, if a window
    ///         already exists (too late) or if there is no QGuiApplication.
    Q_INVOKABLE [[nodiscard]] static bool configureGraphics();

    /// @brief Same as configureGraphics(), callable on the singleton instance.
    Q_INVOKABLE [[nodiscard]] bool configure() const;
};

} // namespace solid::qt
