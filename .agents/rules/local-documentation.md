# Local Documentation

### Local Documentation: libf3d C++ API Reference

A complete set of API markdown files (generated via Doxygen) is stored in `.agents/docs/api-libf3d/`.
Do NOT eager-load or read these files at session startup.

**Naming Convention:** Files name starts with `structf3d_1_1`, `classf3d_1_1` for classes and structs (e.g., `.agents/docs/api-libf3d/classf3d_1_1camera.md`). Files name ends with `_8h.md` for headers.

- API Index
  libf3d's C++ API index files are located in `.agents/docs/api-libf3d/` relative to the project's root.
  | File | Description |
  |------|-------------|
  | `index.md` | Root index: Lists other more specific indexes and content pages. This is the base index. |
  | `struct_index.md` | Index of all C++ structs |
  | `class_index.md` | Index of all C++ classes |
  | `file_index.md` | Index of all C++ header files listed alphabetically |
  | `global_index.md` | Global index: all C++ classes, structs, methods/functions, member variables, enumerators, header files listed alphabetically. **DO NOT READ IT EXCEPT IF SOMETHING CANNOT BE FOUND USING OTHER INDEXES AS THIS ONE IS REALLY BIG.** |

### Local Documentation: KDE Frameworks

KDE is a full-featured, highly customizable desktop environment for GNU/Linux systems. KDE and its own frameworks all rely on the Qt application framework. Kirigami, part of the KDE project, is a graphical framework built on top of QML and Qt Quick. Kirigami is designed specifically for convergent KDE applications that work seamlessly across desktop and mobile platforms.

KDE's main local documentation Markdown files exist in subdirectories located in `.agents/docs/kde/` relative to the project's root. Do NOT eager-load or read these files at session startup.

| Directory                      | Description                                                                                             |
| ------------------------------ | ------------------------------------------------------------------------------------------------------- |
| `building/`                    | How to build/compile KDE software using Qt in multiple ways.                                            |
| `kirigami/`                    | How to create Qt applications using Kirigami for KDE.                                                   |
| `python/`                      | How to create KDE applications written in the Python language using KDE’s Kirigami graphical framework. |
| `common-programming-mistakes/` | Common programming mistakes to avoid when developing KDE C++ applications.                              |
| `api/kirigami/`                | Kirigami API Reference                                                                                  |

### Local Documentation: GTK, libadwaita

The documentation files are in Markdown (`.md`) format. Do NOT eager-load or read these files at session startup.

- **GTK** is a toolkit for creating GUIs used by the GNOME desktop environment for GNU/Linux systems.
  Location: `.agents/docs/gtk/`.
- **GDK** is a library integrated into the GTK graphical toolkit that handles the rendering of graphical primitives and input events (keyboard, mouse).
  Location: `.agents/docs/gdk/`.
- **Libadwaita** is a library built on GTK 4 that provides the visual components and interface patterns needed to design applications tailored for the GNOME environment.
  Location: `.agents/docs/libadwaita/`.
