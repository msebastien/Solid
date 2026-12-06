# TODO.md: Features to implement

- Animation playback (play, pause, speed, time slider).
- Scene hierarchy panel with per-node visibility.
- Desktop thumbnailer built on `Engine::createOffscreen`.
- Uninstall support, to look at more deeply (today: remove by hand with the install manifests, see the README). Idea: a generated script, `cmake -P <build>/uninstall.cmake` (with `sudo` for a system-wide install), rather than an `uninstall` build target, because `sudo cmake --build` can reconfigure the tree and leave root-owned files in it. It would pick the `local` or `system` manifest from who runs it (never `destdir`), delete only paths inside the installed prefix, remove `lib/<app ID>`, `share/<app ID>` and the directories left empty, keep the user's settings, state and cache, and remind to refresh the desktop and icon caches. Open points: it needs the build directory (installing the script and the file list into the prefix would lift that), and a reinstall overwrites the manifest, so files that a newer version no longer ships are forgotten (carry the old entries over).
- Per-light editor (add, edit and remove libsolid lights) in both frontends.
- Ship a first translation, and translate the desktop file and the metainfo (`msgfmt --desktop` / `--xml`).
- Verify the touch gestures (pinch, twist direction) on real touch hardware, and fractional scaling.
- Offscreen rendering with readback on a second GPU (AMD display, NVIDIA rendering) showed no stall on a hybrid laptop; it crashed on Qt X11/GLX with NVIDIA.
- Fix: ThreadSanitizer race on Mesa when offscreen engines are created concurrently: `offscreenEglAvailable()` (`Engine::createOffscreen`) probes EGL without the f3d lock while VTK reads the display's extension string. Likely fix, untried: take the lock before the probe.
