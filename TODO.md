# TODO.md: Features to implement

- Animation playback (play, pause, speed, time slider).
- Scene hierarchy panel with per-node visibility.
- Desktop thumbnailer built on `Engine::createOffscreen`.
- Per-light editor (add, edit and remove libsolid lights) in both frontends.
- `cmake --install` rules: the application, libsolid and its Python module, the desktop file, the metainfo, the icons.
- Ship a first translation, and translate the desktop file and the metainfo (`msgfmt --desktop` / `--xml`).
- Verify the touch gestures (pinch, twist direction) on real touch hardware, and fractional scaling.
- Offscreen rendering with readback on a second GPU (AMD display, NVIDIA rendering) showed no stall on a hybrid laptop; it crashed on Qt X11/GLX with NVIDIA.
- Fix: ThreadSanitizer race on Mesa when offscreen engines are created concurrently: `offscreenEglAvailable()` (`Engine::createOffscreen`) probes EGL without the f3d lock while VTK reads the display's extension string. Likely fix, untried: take the lock before the probe.
