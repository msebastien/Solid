# Solid

Solid is a native 3D model viewer powered by libf3d 4.0. It loads and renders
meshes in real time, and lets you orbit around a model with the mouse or touch. It is designed for
GNOME (GTK4 and libadwaita) and KDE (Qt6 and Kirigami).

Status: the `libsolid` core engine and its Python binding are implemented. The GTK and Qt
application frontends are not implemented yet (the Qt 3D view plugin is).

## Repository layout

| Path | Contents |
| --- | --- |
| `libsolid/` | Core engine (C++23, on libf3d) and its Python binding. See [libsolid/README.md](libsolid/README.md). |
| `src/gtk/` | GTK4 and libadwaita frontend (Python). See [src/gtk/README.md](src/gtk/README.md). |
| `src/qt/` | Qt6 and Kirigami frontend (Python and QML), with the C++ QML plugin `src/qt/plugin/`. See [src/qt/README.md](src/qt/README.md). |
| `tests/` | C++, Python and window test suites (`cpp/`, `qt/`, `python/`, `window/`) and test models (`data/`). |
| `cmake/` | CMake helper modules and sanitizer suppressions. |

## Build

You need CMake 3.28 or later, clang++, and the libf3d 4.0 development package. Install your
distribution's `f3d` package first: it provides the headers and the CMake config.

```sh
cmake --preset debug
cmake --build build -j
ctest --test-dir build --output-on-failure
```

The presets are `debug`, `release`, `asan-ubsan` and `tsan`. The Python binding, the test
suites and the frontend options are described in [libsolid/README.md](libsolid/README.md#building).

## Python and GLIBC_TUNABLES

`import libsolid` needs this environment variable, set **before the Python interpreter starts**:

```sh
GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096 python3 -c "import libsolid"
```

libf3d loads OpenUSD, which needs jemalloc. Without this tunable, the import fails with
`cannot allocate memory in static TLS block`. Setting it from Python is too late. Do not use
`LD_PRELOAD` for this: it would replace the allocator of the whole process. The details are in
[libsolid/README.md](libsolid/README.md#python-import-and-glibc_tunables).

## License

See [LICENSE](LICENSE).
