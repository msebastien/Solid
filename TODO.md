# TODO.md: Features to implement

- Asynchronous model loading, so large files do not block a frame on the GL thread.
- Animation playback (play, pause, speed, time slider).
- Scene hierarchy panel with per-node visibility.
- Desktop thumbnailer built on `Engine::createOffscreen`.
- Per-light editor (add, edit and remove libsolid lights) in both frontends.
- `cmake --install` rules: the application, libsolid and its Python module, the desktop file, the metainfo, the icons.
- Ship a first translation, and translate the desktop file and the metainfo (`msgfmt --desktop` / `--xml`).
- Verify the touch gestures (pinch, twist direction) on real touch hardware, and fractional scaling.
- Show a spinner while a model loads (needs asynchronous loading).
