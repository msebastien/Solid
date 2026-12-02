"""Tests of the Qt frontend's toolkit-free modules that need no Qt: the options sent to the view,
the file dialog filters, the message of a second launch, the About texts and the table of
shortcuts as the QML files use it."""

from __future__ import annotations

import json
import re
from collections.abc import Iterator
from dataclasses import dataclass
from pathlib import Path

import pytest

from libsolid import Antialiasing, Skybox, ViewerSettings
from solid_qt import about, files, instance_message, options, preferences, shortcuts

ROOT = Path(__file__).resolve().parents[2]
QML_DIR = ROOT / "src" / "qt" / "qml"


# -- options ------------------------------------------------------------------------------


def test_options_are_plain_values() -> None:
    settings = ViewerSettings(hdri_file=Path("/a/b.hdr"), edges=True, up_direction=(0.0, 0.0, 1.0))
    sent = dict(options.options_to_send(settings))
    assert sent["render.hdri.file"] == "/a/b.hdr"  # Path -> str
    assert type(sent["render.hdri.file"]) is str
    assert sent["render.background.color"] == [0.2, 0.2, 0.2]  # tuple -> list of floats
    assert type(sent["render.background.color"]) is list
    assert sent["scene.up_direction"] == [0.0, 0.0, 1.0]
    assert sent["render.show_edges"] is True
    assert sent["render.light.intensity"] == 1.0 and type(sent["render.light.intensity"]) is float


def test_unset_options_are_sent_as_none() -> None:
    sent = dict(options.options_to_send(ViewerSettings()))
    assert sent["render.hdri.file"] is None
    assert sent["render.show_edges"] is None  # the model decides
    assert sent["render.grid.enable"] is False  # an explicit False is not None


def test_every_option_round_trips() -> None:
    settings = ViewerSettings(
        hdri_file=Path("/x/y z.exr"),
        hdri_ambient=True,
        skybox=Skybox.BLURRED,
        background_color=(0.1, 0.5, 1.0),
        light_intensity=2.5,
        tone_mapping=False,
        antialiasing=Antialiasing.TAA,
        ambient_occlusion=True,
        grid=True,
        edges=False,
        up_direction=(1.0, 0.0, 0.0),
    )
    sent = options.options_to_send(settings)
    assert len(sent) == 11
    assert [name for name, _ in sent] == list(settings.to_options())
    assert dict(sent) == settings.to_options()


def test_only_the_changed_options_are_sent() -> None:
    old = ViewerSettings()
    new = ViewerSettings(grid=True, light_intensity=3.0)
    changed = {"render.grid.enable", "render.light.intensity"}
    assert {name for name, _ in options.options_to_send(new, changed)} == changed
    assert options.options_to_send(old, set()) == []


# -- file filters -------------------------------------------------------------------------


@pytest.mark.parametrize(
    "extension, expected",
    [
        ("glb", "*.[gG][lL][bB]"),
        ("3ds", "*.3[dD][sS]"),  # digits have no case
        ("x3d", "*.[xX]3[dD]"),
        ("", "*."),
    ],
)
def test_case_insensitive_glob(extension: str, expected: str) -> None:
    assert files.case_insensitive_glob(extension) == expected


def test_name_filters_offer_the_models_then_every_file() -> None:
    result = files.name_filters(["obj", "glb"], lambda text: text.upper())
    assert result == ["3D MODELS (*.[oO][bB][jJ] *.[gG][lL][bB])", "ALL FILES (*)"]


def test_name_filters_without_a_format_accept_everything() -> None:
    assert files.name_filters([])[0] == "3D Models (*)"


def test_hdri_filter_lists_the_image_suffixes() -> None:
    (only,) = files.hdri_name_filters(preferences.HDRI_SUFFIXES)
    assert only.startswith("HDRI Images (")
    for suffix in preferences.HDRI_SUFFIXES:
        assert files.case_insensitive_glob(suffix) in only


# -- second launch ------------------------------------------------------------------------


def test_a_request_round_trips(tmp_path: Path) -> None:
    line = instance_message.encode([tmp_path / "a b.obj", tmp_path / "ü.glb"], "tok-123")
    assert line.endswith(b"\n") and line.count(b"\n") == 1
    request = instance_message.decode(line)
    assert request == instance_message.Request(
        (tmp_path / "a b.obj", tmp_path / "ü.glb"), "tok-123"
    )


def test_a_request_without_files_only_raises_the_window() -> None:
    request = instance_message.decode(instance_message.encode([]))
    assert request == instance_message.Request((), "")


def test_relative_paths_are_made_absolute_before_sending() -> None:
    request = instance_message.decode(instance_message.encode([Path("cube.obj")]))
    assert request is not None and request.files[0].is_absolute()
    assert request.files[0].name == "cube.obj"


def test_an_odd_token_is_not_sent() -> None:
    request = instance_message.decode(instance_message.encode([], "bad\ntoken"))
    assert request == instance_message.Request((), "")


def test_a_huge_list_is_cut_to_fit() -> None:
    paths = [Path(f"/{'d' * 3000}/{i}.obj") for i in range(100)]
    line = instance_message.encode(paths)
    assert len(line) <= instance_message.MAX_MESSAGE_BYTES
    request = instance_message.decode(line)
    assert request is not None and request.files[0] == paths[0]
    assert 1 <= len(request.files) <= instance_message.MAX_FILES


def _line(**fields: object) -> bytes:
    return json.dumps({"version": 1, **fields}).encode()


@pytest.mark.parametrize(
    "data",
    [
        b"",
        b"\n",
        b"garbage",
        b"\xff\xfe\x00",  # not UTF-8
        b"[]",
        b"null",
        b'"files"',
        b"{",
        b"[" * 100000,  # too deep, and too long
        _line(version=2, files=[]),
        b'{"files": ["/a"]}',  # no version
        _line(files="/a"),
        _line(files=["relative/path.obj"]),
        _line(files=[""]),
        _line(files=["/a\x00b"]),
        _line(files=[1]),
        _line(files=[None]),
        _line(files=["/" + "a" * 5000]),
        _line(files=["/a"] * (instance_message.MAX_FILES + 1)),
        _line(files=[], activation_token=5),
        _line(files=[], activation_token="a" * (instance_message.MAX_TOKEN_LENGTH + 1)),
        _line(files=[], activation_token="é"),
        _line(files=[], activation_token="with\x07control"),
        b" " * (instance_message.MAX_MESSAGE_BYTES + 1),
    ],
)
def test_a_bad_message_is_rejected_without_raising(data: bytes) -> None:
    assert instance_message.decode(data) is None


def test_unknown_fields_are_ignored() -> None:
    request = instance_message.decode(_line(files=["/a.obj"], future={"x": 1}))
    assert request == instance_message.Request((Path("/a.obj"),), "")


def test_server_name_is_in_the_runtime_directory(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    monkeypatch.setattr(instance_message, "MAX_SOCKET_PATH", 4096)  # pytest dirs are deep
    uid = tmp_path.stat().st_uid
    name = instance_message.server_name("org.example.App", uid, str(tmp_path))
    assert name == str(tmp_path / "org.example.App.sock")


def test_server_name_falls_back_to_a_name_with_the_user_id(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    uid = tmp_path.stat().st_uid
    plain = f"org.example.App-{uid}"
    assert instance_message.server_name("org.example.App", uid, None) == plain
    assert instance_message.server_name("org.example.App", uid, "") == plain
    assert instance_message.server_name("org.example.App", uid, str(tmp_path / "gone")) == plain
    # A directory that belongs to somebody else is not trusted.
    assert instance_message.server_name("org.example.App", uid + 1, str(tmp_path)) == (
        f"org.example.App-{uid + 1}"
    )
    # A path too long for a socket address.
    long_dir = tmp_path / ("d" * 120)
    long_dir.mkdir()
    assert instance_message.server_name("org.example.App", uid, str(long_dir)) == plain
    monkeypatch.setattr(instance_message, "MAX_SOCKET_PATH", 4096)
    assert instance_message.server_name("org.example.App", uid, str(long_dir)).endswith(".sock")


# -- About --------------------------------------------------------------------------------


@dataclass
class _Info:
    solid_version: str = "1.2.3"
    f3d_version: str = "4.0.1"
    vtk_version: str = "9.7"
    plugins: tuple[str, ...] = ("native", "assimp")


def test_debug_info_lists_versions_and_plugins() -> None:
    assert about.debug_info(_Info(), ["occt"]) == (
        "libsolid 1.2.3\nf3d 4.0.1\nVTK 9.7\nPlugins: native, assimp\nFailed plugins: occt"
    )


def test_debug_info_says_none_when_there_is_nothing_to_list() -> None:
    text = about.debug_info(_Info(plugins=()), [])
    assert text.endswith("Plugins: none\nFailed plugins: none")


def test_the_license_text_is_the_one_of_the_repository() -> None:
    text = (ROOT / "LICENSE").read_text(encoding="utf-8")
    assert about.LICENSE_TEXT.strip() == text.strip()


# -- shortcuts page and QML files ----------------------------------------------------------


def test_the_page_follows_the_table() -> None:
    groups = shortcuts.grouped(lambda text: f"<{text}>", lambda sequence: sequence.lower())
    assert [group.title for group in groups] == [
        "<General>",
        "<Browsing>",
        "<View>",
        "<Mouse and Touch>",
    ]
    merged = sum(1 for entry in shortcuts.ENTRIES if entry.page_title) - len(
        {entry.page_title for entry in shortcuts.ENTRIES if entry.page_title}
    )
    assert sum(len(group.rows) for group in groups) == len(shortcuts.ENTRIES) - merged
    first = groups[0].rows[0]
    assert first == shortcuts.Row("<Open a Model>", ("ctrl+o",), "")
    mouse = groups[-1].rows[0]
    assert mouse.keys == () and mouse.description.startswith("<Drag")


def test_every_group_is_contiguous_in_the_table() -> None:
    seen: list[str] = []
    for entry in shortcuts.ENTRIES:
        if not seen or seen[-1] != entry.group:
            assert entry.group not in seen, "a group must not be split"
            seen.append(entry.group)


def _qml_files() -> Iterator[Path]:
    return iter(sorted(QML_DIR.glob("*.qml")))


def _used_ids() -> set[str]:
    used: set[str] = set()
    pattern = re.compile(r'(?:sequences|primary|alternates)\(\s*"([^"]+)"|\bentry:\s*"([^"]+)"')
    for path in _qml_files():
        for first, second in pattern.findall(path.read_text(encoding="utf-8")):
            used.add(first or second)
    return used


def test_the_qml_files_use_only_entries_of_the_table() -> None:
    ids = {entry.id for entry in shortcuts.ENTRIES}
    assert _used_ids() <= ids


def test_every_key_of_the_table_is_wired_in_the_qml_files() -> None:
    wired = _used_ids()
    keys = {entry.id for entry in shortcuts.ENTRIES if entry.sequences}
    assert keys <= wired, f"shown on the shortcuts page but not bound: {sorted(keys - wired)}"


def test_the_qml_files_declare_no_key_sequence_of_their_own() -> None:
    for path in _qml_files():
        text = path.read_text(encoding="utf-8")
        for bad in re.findall(r'\b(?:shortcut|sequence|sequences)\s*:\s*(?:"|\[)', text):
            pytest.fail(f"{path.name}: a literal key sequence ({bad}): use Backend.sequences")


def test_the_view_keys_share_the_rows_of_the_gtk_page() -> None:
    groups = shortcuts.grouped(lambda text: text, lambda sequence: sequence)
    view = next(group for group in groups if group.title == "View")
    rows = {row.title: row.keys for row in view.rows}
    assert rows["Front / Back View"] == ("1", "Ctrl+1")
    assert rows["Right / Left View"] == ("3", "Ctrl+3")
    assert rows["Top / Bottom View"] == ("7", "Ctrl+7")
    assert "Front View" not in rows and rows["Isometric View"] == ("9",)
