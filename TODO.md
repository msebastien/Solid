# TODO.md: Features to implement

- Animation playback (play, pause, speed, time slider).
- Scene hierarchy panel with per-node visibility.
- Desktop thumbnailer built on `Engine::createOffscreen`.
- Per-light editor (add, edit and remove libsolid lights) in both frontends.
- Ship a first translation, and translate the desktop file and the metainfo (`msgfmt --desktop` / `--xml`).
- Verify the touch gestures (pinch, twist direction) on real touch hardware, and fractional scaling.
- Offscreen rendering with readback on a second GPU (AMD display, NVIDIA rendering) showed no stall on a hybrid laptop; it crashed on Qt X11/GLX with NVIDIA.
- Fix: ThreadSanitizer race on Mesa when offscreen engines are created concurrently: `offscreenEglAvailable()` (`Engine::createOffscreen`) probes EGL without the f3d lock while VTK reads the display's extension string. Likely fix, untried: take the lock before the probe.
- Release AUR packages (`solid-viewer-*`, from a tagged tarball) once `v0.1.0` is tagged, and publish the `-git` ones.
- Try LTO with clang (lld) in the PKGBUILDs of `packaging/arch/` (`options=(!lto)` today).
- Let the frontends build against an installed libsolid (`find_package(Solid)`) instead of rebuilding it, and bump the SONAME when the ABI changes: today a frontend package rebuilds libsolid only to throw it away, and the Arch packages pin the pair by `pkgver` instead (`packaging/arch/README.md`).
