# AGENTS.md: Project Context, Standards & Multi-Agent Rules

## 1. Project Overview & Architecture

- **Project Name:** `Solid`
- **Purpose:** `An open source, native, 3D model viewer powered by libf3d, a C++17 library to open and render 3D meshes. This application is used to load and render 3D models in real time, allowing a user to view them from any angle. It is designed to integrate seamlessly and transparently into the GNOME and KDE desktop environments.`
- **Repository Layout:**
  - `libsolid/` — Core engine library C/C++ implementation and public headers
  - `src/` — GUIs (Qt6, GTK4) written using Python 3.12+
  - `tests/` — Unit, integration, and benchmark suites
  - `packaging/` — Distribution packages (Arch Linux PKGBUILDs for the AUR, Flatpak manifests)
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

- The **Solid 3D visualization engine** core library (libsolid), written in C++, using libf3d 4.0 for loading and rendering 3D models (meshes, materials, textures). Its purpose is to integrate libf3d with Solid's own frontends: no other program is meant to link against it, so its API and ABI carry no stability promise yet. Source code path: `libsolid/`.
- The **"GTK4 + libadwaita" graphical user interface**, written in Python, is designed for the GNOME desktop environment. It leverages the features exposed by the C++ core engine. Source code path: `src/gtk/`.
- The **"Qt6 + Kirigami" graphical user interface**, written in Python, is designed for the KDE desktop environment. It leverages the features exposed by the C++ core engine. Source code path: `src/qt/`.

The graphical interface/frontend is selected at build time. This makes it possible to isolate dependencies, ensuring that the GTK4 graphical interface does not depend on Qt6 or Kirigami.

---

## 2. Build, Test & Quality Commands

### C / C++ (`CMake` / `Make`)

- **Configure & Build:** `cmake -B build -DCMAKE_BUILD_TYPE=Debug -DSOLID_BUILD_TESTS=ON && cmake --build build -j`
- **Sanitizer Build (ASan + UBSan):** `cmake --preset asan-ubsan && cmake --build build-san -j` (a ThreadSanitizer build is `cmake --preset tsan` in `build-tsan/`, tested with `ctest --test-dir build-tsan -R viewer --no-tests=error`)
- **Test Suite:** `ctest --test-dir build --no-tests=error --output-on-failure`
- **Format & Static Analysis:** `clang-format --dry-run --Werror libsolid/include/solid/*.hpp libsolid/src/internal/*.hpp libsolid/src/*.cpp libsolid/src/internal/*.cpp libsolid/python/*.cpp src/qt/plugin/*.cpp src/qt/plugin/*.hpp tests/cpp/*.cpp tests/cpp/*.hpp tests/qt/*.cpp tests/install/consumer/main.cpp` and `clang-tidy -p build libsolid/src/*.cpp libsolid/src/internal/*.cpp` (the Qt plugin sources need `--header-filter='.*/src/qt/.*'` and a build configured with `-DSOLID_FRONTEND=qt`)

### Python (`uv` / `pytest`)

- **Sync Environment:** `uv sync`
- **Test & Coverage:** `GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096 uv run pytest --cov --cov-report=term-missing`
- **Runtime note:** `import f3d` (and therefore libsolid) fails with `libjemalloc.so.2: cannot allocate memory in static TLS block`, because OpenUSD pulls in jemalloc. Every Python run (tests, launcher, `.desktop` file) must start with `GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096` set in the environment _before_ the interpreter starts. Never work around it with `LD_PRELOAD`.
- **Type Check:** `uv run mypy` (strict mode and the file list come from `pyproject.toml`; passing `.` would also scan the build directories)
- **Format & Lint:** `uv run black --check . && uv run flake8`

### Continuous Integration (GitHub Actions)

- `ci.yml` runs on pull requests and on `main`: lint and, in parallel, build and test of the GTK and Qt frontends. `nightly.yml` runs ASan + UBSan, an install built with the system Python, the Arch packages, Doxygen, and the Flatpaks (built on the runner, not in that image). `release.yml` (a `v*` tag) also builds and signs the Flatpaks, and `flatpak-publish.yml` puts them on GitHub Pages when the draft release is published.
- Jobs run in the Arch Linux image of `.github/ci/Dockerfile`, pinned to a dated package snapshot (`ARCH_SNAPSHOT`). Its `clang-format` and package versions are the reference.
- A skipped test fails the build unless `.github/ci/test-policy.toml` allows it with a reason. A new test that must always be registered goes in that file too.
- CI does **not** run the `window` tests (real GTK and Qt windows): run them in a graphical session before merging a change to rendering or to a frontend.

### Documentation

- **Doxygen:** `doxygen Doxyfile`
- **Read the Docs (Sphinx / MkDocs):** `sphinx-build -b html docs docs/_build/html` _(or `mkdocs build --strict`)_
- **Docusaurus:** `npm run build` _(inside `docs/`)_

---

## 3. Workflow: Development

1. Plan the implementation of the feature or change.
2. Review the plan before proceeding, by calling the @critic agent.
3. Validate the plan.
4. Create a new branch dedicated to the new feature or change.
5. Implement the new feature or change by calling the @cpp-pro agent for C++ or the @python-pro for Python.
6. Debug by calling the @debugger agent.
7. Implement the necessary fixes by calling the @cpp-pro agent for C++ or the @python-pro for Python.
8. Validate the fixes.
9. Format the code with `clang-format` for C++ or `black` for Python.
10. Perform static analysis and linting of the code with `clang-tidy` for C++ or `flake8` for Python.
11. Perform type checking with `mypy` for Python.
12. Check issues with the current implementation, by calling the @critic agent.
13. Push the branch and open a PR.
14. Review the code before merging, by calling the @code-reviewer agent.
15. Ask the user to judge the overall final implementation, then to merge the PR.

---

## 4. Engineering & Style Guardrails

### C++

- Use `C++23`.
- Use `clang`.
- Use `gdb` for debugging.
- Use `std::print` and `std::println` for logging and printing text in the console.
- Use smart pointers like `std::unique_ptr` and `std::shared_ptr` to avoid memory leaks.
- Do not use C++ modules. Use standard header files.
- Use C++ modern features introduced in `C++17` as much as possible, when it makes sense.
- `constexpr` where possible.
- Strict RAII.
- `const` correctness.
- `std::span`/`std::string_view` over unnecessary copies.
- Zero UB.
- Use `clang-tidy` as a linter.
- Use `clang-format` for formatting code.
- **Documentation Comments:** Comments explain intent, contracts (threading, ownership, units, failure behavior) and non-obvious facts, not what the code does. Public and private headers use Doxygen-style `///` comments with relevant tags: `@brief`, `@param[in|out]`, `@tparam`, `@return`, `@throws`, `@note`, `@warning`, `@see`. Wrap internal blocks in `/// @cond INTERNAL` and `/// @endcond` (or tag classes with `@internal`) so Doxygen hides them unless `INTERNAL_DOCS = YES` is explicitly enabled for developer builds. Private headers should be commented with a focus on internal architecture, invariants, and maintenance rather than user-facing API tutorials.
- **Libraries:** Private headers must not be exported.
- **SONAME:** `SOLID_SOVERSION` (top-level `CMakeLists.txt`) is the version of `libsolid.so.<N>`. Bump it by one in the same change as any incompatible change of the public interface (a removed or changed exported function, a changed layout of a public type or of a class with virtual functions), and in nothing else: an addition needs no bump. Inline and template code defined in the public headers is compiled into the consumers: a change that exported symbols do not show can still break them, so judge its compatibility by hand.
- **libsolid code organization:**
  - All `libsolid` code (core and Python binding) lives directly in the namespace `solid`. Nothing is declared in the global namespace, except what a library forces (the `NB_MODULE` entry point, nanobind `type_caster` specializations).
  - Do not use unnamed namespaces.
  - Use `static` for file-local functions and constants, and give file-local types names that are unique across the whole process.
  - **Public headers** are located in `libsolid/include/`. Public headers must not expose f3d types; the private headers (`engine_core.hpp`, `f3d_boundary.hpp`, `gl_context.hpp`, `c_numeric_locale.hpp`) are not installed.
  - **Private headers** should be located in the `libsolid/src/internal` directory.
  - For each nested namespace, a dedicated subdirectory is created in `libsolid/include/` (public headers) and `libsolid/src/` (source files).
  - The `solid::qt` namespace is dedicated to the C++ QML Plugin for the Qt6 + Kirigami frontend.
  - The `solid::internal` namespace is dedicated to private headers (not exported).
  - The `solid::utils` namespace is dedicated to public utility classes, structs and functions (header + source files). They should be located in the `libsolid/src/utils/` and `libsolid/include/utils/` directories.

### Python

- Use `Python 3.14`.
- Check at least one `pyproject.toml` file exists.
- Always create and activate a virtual environment. (`./.venv/` relative to the project's root).
- Use `PySide` python bindings for Qt.
- Use `PyGObject` python bindings for GTK.
- Complete type annotations (`mypy --strict` / `pyright`)
- `async`/`await` for I/O-bound paths.
- Pydantic v2 validation.
- **Documentation Comments:** Google-style docstrings.
- Use `flake8` as a linter.
- Use `black` for formatting code.

### Graphical User Interfaces

Never hardcode user interface definitions and layouts directly into the python source code.

- For `GTK4` with `libadwaita`, always define the graphical interface using `.ui` declarative files (a format that can be opened and edited with Glade).
- For `Qt6` with `Kirigami`, always define the interface using the QML language within `.qml` declarative files, as is standard for all Qt Quick applications.
- **Exception (Qt frontend only):** it may contain one C++ QML plugin, `src/qt/plugin/` (QML module `Solid.Viewer`), that hosts the OpenGL rendering item (`SolidView`) and the platform-integration helpers that Python cannot provide (`FileChooserPortal`: the client of the FileChooser desktop portal, which needs C++ QtDBus and KWindowSystem). It is the only C++ GUI code allowed; UI layouts remain in `.qml` files and application logic remains in Python.

**The GTK4 and Qt graphical interfaces must offer the same functionality. Any new feature must be added to both graphical interfaces, while taking into account the implementation requirements specific to each technology.**

### Build

- Use `CMake` to compile the core 3D engine native library and link it to Python.
- Before building, make sure the build directory located at `./build` exists or create it.
- When building the core engine library, link dependencies like libf3d as shared libraries. Warn that the `f3d` package must be installed on a Linux distribution to provide the necessary headers to build successfully.

### Git & Security Hygiene

- Follow Conventional Commits (`<type>(<scope>): <description>`). Never commit secrets, `.env` files, or private keys, and never force-push to `main`/`master`.
- Write commit messages commit messages, PR descriptions, or issues on behalf of the user.
- Ask user to review before submitting PRs, push commits, or request any API calls on behalf of the user.
- Create new branches for each new changes (feature, fix, refactor, ...)

---

## 5. Persistence

Only use this when planning.

- Update `TODO.md` when planning to remember new promising features to implement later.
- Update `ROADMAP.md` to remember in which order new features should be implemented for the app.

---

## 6. Permission (development)

- **Do NOT read or write outside the current project directory!**
- **NEVER try to access the user's home directory!**
- **DEVELOPMENT ONLY: ALWAYS use a fake XDG:** When running tests for example, every XDG directory should point at a per-run scratch directory in the project directory _(`XDG_CONFIG_HOME`, `XDG_STATE_HOME`, `XDG_CACHE_HOME`, `XDG_DATA_HOME` and `XDG_RUNTIME_DIR`)_
- Documentation directories are **read-only**.
- **For purposes other than documentation, read and write access to system directories** _(i.e., any location outside the current project directory)_ is **strictly prohibited**.
- Certain exceptions applicable to specific directories can be specified in the whitelist below.

### Whitelisted directories

- Documentation: `/usr/share/doc/` (read-only).
- Library headers: `/usr/include/` (read-only).
- Cache: `~/.cache/` (read-only).
- Local: `~/.local/` (read-write).

---

## 7. Installation (`cmake --install`)

The installation of the application follows linux conventions and the `XDG Base Directory` specification for the installation of software built manually. The applications and the library can be installed `system-wide` **or** in a `local` prefix (by default, `~/.local/`).

### Reserved exclusively for the Linux distribution's package manager

An application built manually should **NOT** use these directories. These are used exclusively by the package manager.

- **Executable/Launch script:** `/bin/` _(often a symlink to `/usr/bin/`)_ and `/usr/bin/`.
- **Shared Library:** `/lib/` _(often a symlink to `/usr/lib/`)_ and `/usr/lib/`.
- **Application data:** `/usr/share/`.
- **Configuration:** `/etc/`.
- **C/C++ Header files for development:** `/usr/include/`.

### System-wide (using `sudo`)

- **Executable/Launch script:** `/usr/local/bin/`.
- **Shared Library:** `/usr/local/lib/`.
- **Application data:** `/usr/local/share/`.
- **Configuration files:** `/usr/local/etc/`.
- **C/C++ Header files for development:** `/usr/local/include/`.

### Local

- **Executable/Launch script:** `~/.local/bin/`.
- **Library:** `~/.local/lib/`.
- **Application data:** `~/.local/share/`.
- **Application state:** `~/.local/state/`.
- **Configuration files:** `~/.config/`.
- **C/C++ Header files for development:** `~/.local/include/`.

---

## 8. Developer Documentation

Adhere to the following strictly on-demand documentation retrieval workflow:

1. When available, always prefer to use the `find-docs` skill to use context7. Else, search in the local documentation located in `.agents/docs/` relative to the project's root by using the dedicated rule at `.agents/rules/local-documentation.md`. As a last resort, the documentation system directory `/usr/share/doc/` can be browsed and only read.
2. When reading local documentation, files matching the classes, structs, types can be found by reading the API documentation's index files. Also, their name cane be found in the markdown documentation file itself.
3. **On-Demand Search:** When processing a user query about a specific API type, function, or macro:
   - Check if the `find-docs` skill and the context7 CLI tool are available on the current local machine to retrieve documentation online.
   - Else, check if a specific matching file exists using filesystem tools in the local documentation directory by using the dedicated rule at `.agents/rules/local-documentation.md`.
   - If looking for a function or macro definition across the local documentation, search (tool: `Grep` or `grep_search`) within `.agents/docs/` (or `/usr/share/doc/`) to find the exact file.
   - Read (tool: `Read` or `view_file`) the specific documentation file.
   - Do not ingest documentation that is irrelevant to the active task.
4. **Lazy Inspection:** Read (tool: `Read` or `view_file`) _only_ the specific file containing the relevant definition.
5. **Local Documentation:** It can be accessed, _only_ if it is really needed and the online documentation is unavailable, by checking the dedicated rule at `.agents/rules/local-documentation.md`. Never read multiple documentation files simultaneously unless explicitly mapping a complex relationship or dependency. **Do NOT eager-load or read the local documentation's Markdown files at session startup.**
