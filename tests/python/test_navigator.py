"""ModelNavigator: natural ordering, wrap-around and vanished files."""

from __future__ import annotations

from pathlib import Path

import pytest

import libsolid


@pytest.fixture
def directory(tmp_path: Path) -> Path:
    for name in ("m10.obj", "m2.obj", "M1.obj", "notes.txt", ".hidden.obj", "z.ply"):
        (tmp_path / name).write_text("x")
    return tmp_path


def test_empty_navigator() -> None:
    navigator = libsolid.ModelNavigator()
    assert navigator.current is None
    assert (navigator.index, navigator.count) == (0, 0)
    assert navigator.next() is None
    assert navigator.previous() is None


def test_natural_order_and_wrap_around(directory: Path) -> None:
    navigator = libsolid.ModelNavigator()
    navigator.set_current(str(directory / "m2.obj"))  # str and PathLike are accepted
    assert navigator.current == directory / "m2.obj"
    assert navigator.count == 4  # M1, m2, m10, z.ply: no notes.txt, no hidden file
    assert navigator.index == 1

    assert navigator.next() == directory / "m10.obj"
    assert navigator.next() == directory / "z.ply"
    assert navigator.next() == directory / "M1.obj"  # wrapped
    assert navigator.index == 0
    assert navigator.previous() == directory / "z.ply"
    assert navigator.index == 3


def test_deleted_current_file_moves_to_its_neighbor(directory: Path) -> None:
    navigator = libsolid.ModelNavigator()
    navigator.set_current(directory / "m2.obj")
    (directory / "m2.obj").unlink()
    navigator.refresh()
    assert navigator.current in {directory / "M1.obj", directory / "m10.obj"}
    assert navigator.count == 3
    navigator.clear()
    assert navigator.current is None
