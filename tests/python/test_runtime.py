"""Runtime: formats and library information."""

from __future__ import annotations

from pathlib import Path

import libsolid


def test_supported_formats_describe_obj() -> None:
    formats = libsolid.Runtime.supported_formats()
    assert formats
    extensions = {extension for info in formats for extension in info.extensions}
    assert {"obj", "ply", "glb"} <= extensions
    assert all(isinstance(info, libsolid.FormatInfo) and info.name for info in formats)
    assert any(info.mime_types for info in formats)


def test_file_name_matching_is_case_insensitive_suffix_based() -> None:
    assert libsolid.Runtime.is_supported_file_name("Model.OBJ")
    assert libsolid.Runtime.is_supported_file_name("scene.gltf")
    assert not libsolid.Runtime.is_supported_file_name("notes.txt")
    assert not libsolid.Runtime.is_supported_file_name("obj")
    assert libsolid.Runtime.is_navigable_file_name("a.glb")


def test_library_info() -> None:
    info = libsolid.Runtime.library_info()
    assert info.solid_version == libsolid.__version__
    assert info.f3d_version.startswith("4.")
    assert info.vtk_version
    assert all(isinstance(name, str) for name in info.plugins)


def test_initialize_is_idempotent(tmp_path: Path) -> None:
    libsolid.Runtime.initialize()
    assert libsolid.Runtime.is_initialized()
    config = libsolid.RuntimeConfig(
        plugin_directories=[tmp_path / "missing"], log_level=libsolid.LogLevel.QUIET
    )
    assert config.log_level == libsolid.LogLevel.QUIET
    assert config.plugin_directories == [tmp_path / "missing"]
    libsolid.Runtime.initialize(config)  # only the first call has an effect, and none fails
    assert isinstance(libsolid.Runtime.failed_plugins(), list)


def test_runtime_cannot_be_instantiated() -> None:
    try:
        libsolid.Runtime()
    except TypeError:
        return
    raise AssertionError("Runtime must not be constructible")
