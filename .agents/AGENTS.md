# AGENTS.md: Project Context, Standards & Multi-Agent Rules

## 1. Project Overview & Architecture

- **Project Name:** `Solid`
- **Purpose:** `An open source, native, 3D model viewer powered by libf3d, a C++17 library to open and render 3D meshes. This application is used to load and render 3D models in real time, allowing a user to view them from any angle. It is designed to integrate seamlessly and transparently into the GNOME and KDE desktop environments.`
- **Repository Layout:**
  - `libsolid/` — Core engine library C/C++ implementation and public headers
  - `src/` — GUIs (Qt6, GTK4) written using Python 3.12+
  - `tests/` — Unit, integration, and benchmark suites
  - `docs/` — Doxygen, Read the Docs (Sphinx/MkDocs), or Docusaurus sources
  - `.agents/` — Custom subagents, skills (/dev-workflow), and rolling state

### Overview of some features (not exhaustive)

- Switch between the 3D models located in the same directory using arrow buttons, like in a standard image viewer, if the format is supported.
- Apply HDRI backgrounds.
- Adjust scene lighting.
- Rotate around the 3D model with mouse and touch.
- PBR rendering.

### Architecture

The application consists of three components:

- The **Solid 3D visualization engine** core library (libsolid), written in C++, using libf3d 4.0 for loading and rendering 3D models (meshes, materials, textures). Source code path: `libsolid/`.
- The **"GTK4 + libadwaita" graphical user interface**, written in Python, is designed for the GNOME desktop environment. It leverages the features exposed by the C++ core engine. Source code path: `src/gtk/`.
- The **"Qt6 + Kirigami" graphical user interface**, written in Python, is designed for the KDE desktop environment. It leverages the features exposed by the C++ core engine. Source code path: `src/qt/`.

The graphical interface/frontend is selected at build time. This makes it possible to isolate dependencies, ensuring that the GTK4 graphical interface does not depend on Qt6 or Kirigami.

---

## 2. Build, Test & Quality Commands

### C / C++ (`CMake` / `Make`)

- **Configure & Build:** `cmake -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo && cmake --build build -j`
- **Sanitizer Build (ASan + UBSan):** `cmake -B build-san -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer" && cmake --build build-san -j`
- **Test Suite:** `ctest --test-dir build --output-on-failure`
- **Format & Static Analysis:** `clang-format --dry-run --Werror src/* include/*` and `clang-tidy -p build src/*.cpp`

### Python (`uv` / `pytest`)

- **Sync Environment:** `uv sync`
- **Test & Coverage:** `uv run pytest --cov --cov-report=term-missing`
- **Type Check:** `uv run mypy --strict .` _(or `uv run pyright`)_
- **Format & Lint:** `uv run ruff format --check . && uv run ruff check .` _(or `uv run black --check . && uv run flake8`)_

### Documentation

- **Doxygen:** `doxygen Doxyfile`
- **Read the Docs (Sphinx / MkDocs):** `sphinx-build -b html docs docs/_build/html` _(or `mkdocs build --strict`)_
- **Docusaurus:** `npm run build` _(inside `docs/`)_

---

## 3. Engineering & Style Guardrails

### C++

- Use `C++23`.
- Use `clang`.
- Use `gdb` for debugging.
- Use `std::print` and `std::println` for logging and printing text in the console.
- Use smart pointers like `unique_ptr` and `shared_ptr` to avoid memory leaks.
- Do not use C++ modules. Use standard header files.
- Use C++ modern features introduced in `C++17` as much as possible, when it makes sense.
- `constexpr` where possible.
- Strict RAII.
- `const` correctness.
- `std::span`/`std::string_view` over unnecessary copies.
- Zero UB.
- Use `clang-tidy` as a linter.
- Use `clang-format` for formatting code.

### Python

- Use `Python 3.14`.
- Check at least one `pyproject.toml` file exists.
- Always create and activate a virtual environment. (`./venv/` relative to the project's root).
- Use `PySide` python bindings for Qt.
- Use `PyGObject` python bindings for GTK.
- Complete type annotations (`mypy --strict` / `pyright`)
- `async`/`await` for I/O-bound paths
- Pydantic v2 validation
- Google-style docstrings.
- Use `flake8` as a linter.
- Use `black` for formatting code.

### Graphical User Interfaces

Never hardcode user interface definitions and layouts directly into the python source code.

- For `GTK4` with `libadwaita`, always define the graphical interface using `.ui` declarative files (a format that can be opened and edited with Glade).
- For `Qt6` with `Kirigami`, always define the interface using the QML language within `.qml` declarative files, as is standard for all Qt Quick applications.

**The GTK4 and Qt graphical interfaces must offer the same functionality. Any new feature must be added to both graphical interfaces, while taking into account the implementation requirements specific to each technology.**

### Build

- Use `CMake` to compile the core 3D engine native library and link it to Python.
- Before building, make sure the build directory located at `./build` exists or create it.
- When building the core engine library, link dependencies like libf3d as shared libraries. Warn that the `f3d` package must be installed on a Linux distribution to provide the necessary headers to build successfully.

### Git & Security Hygiene

- Follow Conventional Commits (`<type>(<scope>): <description>`). Never commit secrets, `.env` files, or private keys, and never force-push to `main`/`master`.
- Write commit messages commit messages, PR descriptions, or issues on behalf of the user.
- Ask user to review before submitting PRs, push commits, or request any API calls on behalf of the user.

---

## 4. Workflow: Feature Development

1. Plan the implementation of the feature.
2. Review the plan before proceeding, by calling the @critic agent.
3. Validate the plan.
4. Implement the new feature by calling the @cpp-pro agent for C++ or the @python-pro for Python.
5. Debug by calling the @debugger agent.
6. Implement the necessary fixes by calling the @cpp-pro agent for C++ or the @python-pro for Python.
7. Validate the fixes.
8. Format the code with `clang-tidy` for C++ or `black` for Python using the `Bash` tool.
9. Review the final implementation.

---

## 5. Session Memory & Subagent Delegation

- **Active Project State:** Check `.agents/context/STATE.md` (if present) at the start of multi-session work for current architectural decisions, active work streams, and open blockers.
- **Multi-Step Workflow (`/dev-workflow`):** For non-trivial features, refactors, or pre-release audits, follow `.agents/skills/dev-workflow/SKILL.md` and delegate via `invoke_subagent`:
  - **Discovery & State (`flash`):** `scout` (parallel `file:line` searches), `context-manager` (rolling state & `<500`-token briefings).
  - **Planning & Implementation (`pro`):** `plan` (`implementation_plan` artifacts), `c-pro`, `cpp-pro`, `python-pro`, `refactor-assistant`.
  - **Testing & Docs (`flash`):** `test-writer` (AAA unit/boundary tests), `docs-writer` (Doxygen, Read the Docs, Docusaurus), `git-expert` (branches, commits, conflicts).
  - **Read-Only Quality Gates (`pro` — run in parallel):** `critic` (adversarial bug hunt), `code-reviewer` (PR review), `security-auditor` (OWASP & memory safety), `performance-optimizer` (bottlenecks & profiling).

---

## 6. Persistence

Only use this when needed.

- Update and Edit `MEMORY.md` to write a concise summary of all useful and critical information for AI agents about the application codebase to save context between sessions: architecture, design, implemented features, how it works (implementation), how to build it (build instructions), errors/failures to avoid that happened so as not to repeat them, and many other relevant things. Read `MEMORY.md` when starting a new clean session from scratch.
- Update `TODO.md` when planning to remember new promising features to implement later.
- Update `ROADMAP.md` to remember in which order new features should be implemented for the app.

---

## 7. Permission

**Do NOT read or write outside the current project directory!** Certain exceptions applicable to specific directories can be specified.
Whitelisted directories:

- Documentation: `/usr/share/doc/` (read-only).
- Library headers: `/usr/include/` (read-only).

Documentation directories are **read-only**. **For purposes other than documentation, read and write access to system directories** _(i.e., any location outside the current project directory)_ is **strictly prohibited**.

## 7. Developer Documentation

Adhere to the following strictly on-demand documentation retrieval workflow:

1. When available, always prefer to use the `find-docs` skill to use context7. Else, search in the local documentation located in `.claude/docs/` relative to the project's root. As a last resort, the documentation system directory `/usr/share/doc/` can be browsed and only read.
2. When reading local documentation, files matching the classes, structs, types can be found by reading the API documentation's index files. Also, their name cane be found in the markdown documentation file itself.
3. **On-Demand Search:** When processing a user query about a specific API type, function, or macro:
   - Check if the `find-docs` skill and the context7 CLI tool are available on the current local machine to retrieve documentation online.
   - Else, check if a specific matching file exists using filesystem tools in the local documentation directory.
   - If looking for a function or macro definition across the local documentation, run `grep_search` within `.claude/docs/` (or `/usr/share/doc/`) to find the exact file.
   - Use `view_file` to read the specific documentation file.
   - Do not ingest documentation that is irrelevant to the active task.
4. **Lazy Inspection:** Use the `view_file` tool _only_ on the specific file containing the relevant definition.
5. For local documentation, never read multiple documentation files simultaneously unless explicitly mapping a complex relationship or dependency.

**Do NOT eager-load or read the local documentation's Markdown files at session startup.**

### Local Documentation: libf3d C++ API Reference

A complete set of API markdown files (generated via Doxygen) is stored in `.claude/docs/api-libf3d/`.
Do NOT eager-load or read these files at session startup.

**Naming Convention:** Files name starts with `structf3d_1_1`, `classf3d_1_1` for classes and structs (e.g., `.claude/docs/api-libf3d/classf3d_1_1camera.md`). Files name ends with `_8h.md` for headers.

- API Index
  libf3d's C++ API index files are located in `.claude/docs/api-libf3d/` relative to the project's root.
  | File | Description |
  |------|-------------|
  | `index.md` | Root index: Lists other more specific indexes and content pages. This is the base index. |
  | `struct_index.md` | Index of all C++ structs |
  | `class_index.md` | Index of all C++ classes |
  | `file_index.md` | Index of all C++ header files listed alphabetically |
  | `global_index.md` | Global index: all C++ classes, structs, methods/functions, member variables, enumerators, header files listed alphabetically. **DO NOT READ IT EXCEPT IF SOMETHING CANNOT BE FOUND USING OTHER INDEXES AS THIS ONE IS REALLY BIG.** |

### Local Documentation: KDE Frameworks

KDE is a full-featured, highly customizable desktop environment for GNU/Linux systems. KDE and its own frameworks all rely on the Qt application framework. Kirigami, part of the KDE project, is a graphical framework built on top of QML and Qt Quick. Kirigami is designed specifically for convergent KDE applications that work seamlessly across desktop and mobile platforms.

KDE's main local documentation Markdown files exist in subdirectories located in `.claude/docs/kde/` relative to the project's root. Do NOT eager-load or read these files at session startup.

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
  Location: `.claude/docs/gtk/`.
- **GDK** is a library integrated into the GTK graphical toolkit that handles the rendering of graphical primitives and input events (keyboard, mouse).
  Location: `.claude/docs/gdk/`.
- **Libadwaita** is a library built on GTK 4 that provides the visual components and interface patterns needed to design applications tailored for the GNOME environment.
  Location: `.claude/docs/libadwaita/`.
