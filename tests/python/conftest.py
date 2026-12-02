"""Shared fixtures. The environment (GLIBC_TUNABLES, XDG_CACHE_HOME, PYTHONPATH) is set by ctest."""

from __future__ import annotations

import os
from collections.abc import Iterator
from pathlib import Path

import pytest

import libsolid

DATA_DIR = Path(__file__).resolve().parents[1] / "data"


def data_file(name: str) -> Path:
    """Return the path of a model of tests/data."""
    return DATA_DIR / name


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
