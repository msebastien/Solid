"""Shared fixtures. The environment (GLIBC_TUNABLES, XDG_CACHE_HOME, PYTHONPATH) is set by ctest."""

from __future__ import annotations

import os
from collections.abc import Iterator
from pathlib import Path

import pytest

import libsolid

DATA_DIR = Path(__file__).resolve().parents[1] / "data"

SHIPPED_DEFAULTS = Path(__file__).resolve().parents[1] / "window" / "default-settings.json"
"""A stand-in for the ``default-settings.json`` of the application data. It differs from
``ViewerSettings()`` in a few fields, so that a test passes only if the file is really read (the
build's own file equals the defaults of the code). The window tests use it too."""

SETTLE_TIMEOUT_S = 60.0
"""Longest wait for the render thread: generous, a slow machine must not fail the tests."""


def data_file(name: str) -> Path:
    """Return the path of a model of tests/data."""
    return DATA_DIR / name


@pytest.fixture
def shipped_defaults() -> libsolid.ViewerSettings:
    """The settings of ``SHIPPED_DEFAULTS``, checked to differ from the defaults of the code."""
    settings = libsolid.ViewerSettings.model_validate_json(
        SHIPPED_DEFAULTS.read_text(encoding="utf-8")
    )
    assert settings != libsolid.ViewerSettings(), "the fixture must differ from the code defaults"
    return settings


@pytest.fixture
def headless() -> Iterator[libsolid.Engine]:
    """An engine without window: options and metadata only."""
    with libsolid.Engine.create_headless() as engine:
        yield engine


def make_offscreen(width: int = 160, height: int = 160) -> libsolid.Engine:
    """Create an offscreen engine, skipping the test (with the reason) if EGL is unavailable."""
    try:
        return libsolid.Engine.create_offscreen(width, height)
    except libsolid.ContextError as error:
        pytest.skip(f"offscreen EGL rendering is unavailable: {error}")


def settle(viewer: libsolid.Viewer, timeout_s: float = SETTLE_TIMEOUT_S) -> None:
    """Wait until the requests are applied and their events published, or a release is done."""
    assert viewer.wait_until_idle(
        timeout_s
    ), f"the viewer did not settle (graphics_error={viewer.graphics_error!r})"


def attach_offscreen(viewer: libsolid.Viewer, width: int = 32, height: int = 32) -> None:
    """Attach an offscreen engine and wait for it.

    The engine is made on the render thread, so its failure arrives as ``GraphicsFailed``: the
    test is then skipped, with the reason (EGL is unavailable).
    """
    viewer.attach_offscreen(width, height)
    if not viewer.wait_until_idle(SETTLE_TIMEOUT_S):
        if viewer.graphics_error is not None:
            pytest.skip(f"offscreen EGL rendering is unavailable: {viewer.graphics_error}")
        raise AssertionError("the offscreen viewer did not settle")


def write_large_model(path: Path, repeats: int = 20) -> Path:
    """Write an OBJ file that takes seconds to load, and return its path.

    A wavy grid of vertices whose faces are listed ``repeats`` times: about 80,000 triangles and
    0.1 s of loading per repeat, for a file that is quick to write.
    """
    side = 200
    vertices = "".join(
        f"v {x / side - 0.5:.4f} {y / side - 0.5:.4f} {((x * x + y * y) % 37) / 400:.4f}\n"
        for y in range(side)
        for x in range(side)
    )
    faces = []
    for y in range(side - 1):
        for x in range(side - 1):
            a = y * side + x + 1
            faces.append(f"f {a} {a + 1} {a + side + 1}\nf {a} {a + side + 1} {a + side}\n")
    block = "".join(faces)
    with path.open("w", encoding="ascii") as stream:
        stream.write(vertices)
        for _ in range(repeats):
            stream.write(block)
    return path


@pytest.fixture
def offscreen() -> Iterator[libsolid.Engine]:
    """An offscreen rendering engine (skips the test when EGL is unavailable)."""
    engine = make_offscreen()
    try:
        yield engine
    finally:
        engine.close()


def plain_rendering(engine: libsolid.Engine) -> None:
    """Black background and no post-processing, so that pixel checks are exact."""
    engine.settings.background_color = [0.0, 0.0, 0.0]
    engine.settings.tone_mapping = False
    engine.settings.antialiasing = libsolid.Antialiasing.NONE


def pytest_configure(config: pytest.Config) -> None:
    """Fail loudly if the tests would exercise another build than the one ctest staged.

    ctest sets SOLID_PYTHON_STAGING to <build>/python. An installed (for instance editable)
    libsolid in the virtual environment must not shadow it.
    """
    staging = os.environ.get("SOLID_PYTHON_STAGING")
    if staging and Path(libsolid.__file__).resolve().parent.parent != Path(staging).resolve():
        raise pytest.UsageError(
            f"libsolid was imported from {libsolid.__file__}, not from the staged build {staging}; "
            "uninstall the installed libsolid from the environment"
        )
