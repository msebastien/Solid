# TODO.md: Features to implement

- Animation playback (play, pause, speed, time slider).
- Scene hierarchy panel with per-node visibility.
- Desktop thumbnailer built on `Engine::createOffscreen`.
- Per-light editor (add, edit and remove libsolid lights) in both frontends.
- `cmake --install` rules: the application, libsolid and its Python module, the desktop file, the metainfo, the icons.
- Ship a first translation, and translate the desktop file and the metainfo (`msgfmt --desktop` / `--xml`).
- Verify the touch gestures (pinch, twist direction) on real touch hardware, and fractional scaling.
- Fix: on NVIDIA through PRIME offload, the GTK frontend's desktop OpenGL area (`allowed-apis=gl` in `window.ui`) gets no context. Reproduced with a bare `Gtk.GLArea` on Wayland and X11 (GTK 4.24, driver 620.70.06); `GDK_DISABLE=gles-api` avoids it, but GTK documents that variable as a debugging aid.
- Upstream VTK: upload large buffers in pieces (or through a persistent mapping), so a new model does not stall the other GL threads on NVIDIA.
- Upstream f3d: make `ui.loader_progress` gate the progress bar, and create the Dear ImGui context outside `Renderer::Initialize`.
- Offscreen rendering with readback on a second GPU (AMD display, NVIDIA rendering) showed no stall on a hybrid laptop; it crashed on Qt X11/GLX with NVIDIA.
- Fix: on NVIDIA Wayland the Qt frontend gets an OpenGL ES context and shows the graphics error page: `src/qt/plugin/solid_graphics.cpp` sets no renderable type. `format.setRenderableType(QSurfaceFormat::OpenGL)` before `setVersion(3, 2)` fixed it in a scratch copy.
- Fix: ThreadSanitizer race on Mesa when offscreen engines are created concurrently: `offscreenEglAvailable()` (`Engine::createOffscreen`) probes EGL without the f3d lock while VTK reads the display's extension string. Likely fix, untried: take the lock before the probe.
