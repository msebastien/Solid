# Solid app: Qt & Kirigami GUI/Frontend

The KDE frontend of Solid. Logic is written in Python (PySide6). The interface is written in QML.
The GTK frontend and the Qt frontend must offer the same features.

## Integration

The 3D view is the C++ item `SolidView` of the QML module `Solid.Viewer`, in `src/qt/plugin/`. It is
the only C++ GUI code of the project. Python does not subclass `QQuickFramebufferObject`: PySide6
cannot host it safely (framebuffer ownership and GIL deadlocks at render-thread teardown).

- The plugin is built only with `SOLID_FRONTEND=qt`, and it links the same `libsolid.so` as the
  Python module.
- Call `SolidGraphics.configure()` **before the first window is created**: it selects desktop
  OpenGL 3.2 core with depth and stencil buffers. Calling it from inside the QML file is too late.
- Add the build tree's QML import path (`<build>/qml`, the CMake cache variable
  `SOLID_QML_IMPORT_PATH`) before loading the QML file.
- Drive the view through its properties, signals and invokables. Read properties with
  `view.property(name)` from PySide6. Pass enumerations as `int`.
- The plugin has no install rules yet. Use the build tree.

The full recipe, with PySide6 and QML examples, the API tables and the design rationale, is in
[libsolid/README.md](../../libsolid/README.md#qt-recipe). The verified facts behind it are in
[Integration notes](../../libsolid/README.md#integration-notes).

Run the Qt window tests with `cmake --preset debug -DSOLID_FRONTEND=qt ...` and then
`ctest --test-dir build -L window`. Without the plugin, the `window.qt.*` cells skip with the reason
(a skip is not a pass). See [Running the tests](../../libsolid/README.md#running-the-tests).
