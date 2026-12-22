# ROADMAP.md: Feature development path

1. **libsolid core** (C++23, powered by libf3d 4.0): engine, camera controller, render settings, model navigator, thread-safe viewer facade.
2. **Python binding** (nanobind) and Pydantic v2 `ViewerSettings`.
3. **GTK4 + libadwaita frontend** (`src/gtk/`): done. Open, browse, camera, preferences, info, translations infrastructure.
4. **Qt6 + Kirigami frontend** (`src/qt/`), at feature parity with GTK: done. Open, browse, camera, preferences, shortcuts, About, single instance, shared translations.
5. **Asynchronous model loading**: done. A render thread per view, a spinner in both frontends.
6. **Animations and thumbnailer.**
7. **Packages**, in this order: AUR `-git` packages (`packaging/arch/`, built nightly) → AUR release packages once `v0.1.0` is tagged → Flatpak (both frontends, from the project's own signed repository on GitHub Pages and as bundles on each release: Flathub refuses one application built with two toolkits; `packaging/flatpak/`) → `.deb` (when Debian or Ubuntu ship f3d 4 and nanobind 3.1) → `.rpm` (Fedora). The frontends go through the XDG desktop portals (the Qt frontend's file dialogs already do), so that they behave the same in and out of the sandbox.
