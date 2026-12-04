#include "solid_graphics.hpp"

#include <QtGui/QGuiApplication>
#include <QtGui/QSurfaceFormat>
#include <QtQuick/QQuickWindow>
#include <QtQuick/QSGRendererInterface>

namespace solid::qt {

SolidGraphics::SolidGraphics(QObject* parent) : QObject(parent) {}

bool SolidGraphics::configureGraphics() {
    if (QGuiApplication::instance() == nullptr || !QGuiApplication::allWindows().isEmpty()) {
        return false;
    }
    QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);
    QSurfaceFormat format;
    // Left unset, Qt may pick OpenGL ES (it does on NVIDIA Wayland), which libsolid refuses.
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setVersion(3, 2);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    QSurfaceFormat::setDefaultFormat(format);
    return true;
}

bool SolidGraphics::configure() const {
    return configureGraphics();
}

} // namespace solid::qt
