"""The checked-in type stub must match the compiled module."""

from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

import libsolid

PACKAGE_SOURCE = Path(__file__).resolve().parents[2] / "libsolid" / "python"


def test_stub_is_current(tmp_path: Path) -> None:
    pytest.importorskip("nanobind.stubgen")
    checked_in = PACKAGE_SOURCE / "libsolid" / "_core.pyi"
    patterns = PACKAGE_SOURCE / "stubgen_patterns.txt"
    if not checked_in.exists() or not patterns.exists():
        pytest.skip("not running from a source tree")

    generated = tmp_path / "_core.pyi"
    package_root = Path(libsolid.__file__).resolve().parent.parent
    result = subprocess.run(
        [
            sys.executable,
            "-m",
            "nanobind.stubgen",
            "-q",
            "-i",
            str(package_root),
            "-m",
            "libsolid._core",
            "-p",
            str(patterns),
            "-o",
            str(generated),
        ],
        capture_output=True,
        text=True,
        timeout=300,
        check=False,
    )
    assert result.returncode == 0, result.stderr
    assert (
        generated.read_text() == checked_in.read_text()
    ), "libsolid/_core.pyi is out of date: run `cmake --build <build> --target solid_python_stubs`"


def test_marker_file_is_shipped() -> None:
    assert (Path(libsolid.__file__).parent / "py.typed").exists()
