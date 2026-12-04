// Test runner of the Qt plugin: a QGuiApplication on the offscreen platform (no display, and
// no OpenGL: nothing here renders), then GoogleTest.
#include "solid/runtime.hpp"

#include <gtest/gtest.h>

#include <QtCore/QByteArray>
#include <QtGui/QGuiApplication>
#include <vector>

int main(int argc, char** argv) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic): argv is a C array
    std::vector<char*> arguments(argv, argv + argc);
    int count = argc;
    const QGuiApplication application(count, arguments.data());
    ::testing::InitGoogleTest(&argc, argv);
    const int result = RUN_ALL_TESTS();
    // The render threads end before the application object goes.
    solid::Runtime::joinRenderThreads();
    return result;
}
