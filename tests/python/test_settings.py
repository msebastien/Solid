"""RenderSettings and the OptionValue conversion (bool before int, float, str, lists)."""

from __future__ import annotations

import pytest

import libsolid
from libsolid import OptionValue


def test_presets_are_not_overrides(headless: libsolid.Engine) -> None:
    settings = headless.settings
    assert settings.tone_mapping is True
    assert settings.antialiasing == libsolid.Antialiasing.FXAA
    assert settings.grid is False
    assert headless.scene_model().options == {}


def test_typed_values_round_trip(headless: libsolid.Engine) -> None:
    settings = headless.settings
    settings.hdri_file = "/somewhere/sky.hdr"
    assert str(settings.hdri_file) == "/somewhere/sky.hdr"
    settings.hdri_file = None
    assert settings.hdri_file is None
    for mode in (libsolid.Skybox.ENABLED, libsolid.Skybox.BLURRED, libsolid.Skybox.DISABLED):
        settings.skybox = mode
        assert settings.skybox == mode
    settings.background_color = (0.25, 0.5, 0.75)
    assert settings.background_color == [0.25, 0.5, 0.75]
    settings.light_intensity = 2.5
    assert settings.light_intensity == 2.5
    settings.antialiasing = libsolid.Antialiasing.TAA
    assert settings.antialiasing == libsolid.Antialiasing.TAA
    settings.hdri_ambient = True
    settings.ambient_occlusion = True
    settings.grid = True
    assert (settings.hdri_ambient, settings.ambient_occlusion, settings.grid) == (True,) * 3
    settings.up_direction = [0.0, 0.0, 1.0]
    assert settings.up_direction == [0.0, 0.0, 1.0]


def test_unset_optional_is_none_not_an_exception(headless: libsolid.Engine) -> None:
    settings = headless.settings
    assert settings.edges is None
    assert settings.get("render.hdri.file") is None
    assert settings.get_string("render.hdri.file") is None
    settings.edges = True
    assert settings.edges is True
    assert settings.get("render.show_edges") is True
    settings.edges = None
    assert settings.edges is None

    settings.set("render.hdri.file", "/a.hdr")
    assert settings.get("render.hdri.file") == "/a.hdr"
    assert "render.hdri.file" in headless.scene_model().options
    settings.set("render.hdri.file", None)
    assert settings.get("render.hdri.file") is None
    assert "render.hdri.file" not in headless.scene_model().options


def _options_of_type(settings: libsolid.RenderSettings, kind: libsolid.OptionType) -> list[str]:
    found: list[str] = []
    for name in libsolid.RenderSettings.names():
        description = settings.describe(name)
        if description.type == kind and settings.get(name) is not None:
            found.append(name)
    return found


def test_bool_int_float_map_to_the_matching_alternative(headless: libsolid.Engine) -> None:
    settings = headless.settings

    flag = _options_of_type(settings, libsolid.OptionType.BOOL)[0]
    settings.set(flag, True)
    value = settings.get(flag)
    assert value is True and type(value) is bool
    settings.set(flag, False)
    assert settings.get(flag) is False

    integers = _options_of_type(settings, libsolid.OptionType.INT)
    assert integers, "f3d declares integer options"
    settings.set(integers[0], 1)  # 1 is an int, never the bool True
    value = settings.get(integers[0])
    assert value == 1 and type(value) is int

    settings.set("render.light.intensity", 1.5)
    assert settings.get("render.light.intensity") == 1.5
    settings.set("render.light.intensity", 3)  # an int is accepted for a float option
    value = settings.get("render.light.intensity")
    assert value == 3.0 and type(value) is float

    settings.set("render.effect.antialiasing.mode", "ssaa")
    assert settings.get("render.effect.antialiasing.mode") == "ssaa"
    assert settings.antialiasing == libsolid.Antialiasing.SSAA


def test_vectors_map_to_lists(headless: libsolid.Engine) -> None:
    settings = headless.settings
    settings.set("render.background.color", [1, 0, 0])  # list[int] for a float vector
    assert settings.background_color == [1.0, 0.0, 0.0]
    settings.set("render.background.color", [0.5, 0.25, 0.125])
    value = settings.get("render.background.color")
    assert value == [0.5, 0.25, 0.125]
    assert isinstance(value, list) and all(type(item) is float for item in value)
    settings.set_string("render.background.color", "#00ff00")
    assert settings.get_string("render.background.color") == "#00ff00"
    settings.set_string("scene.up_direction", "+Z")
    assert settings.get_string("scene.up_direction") == "+Z"


def test_an_empty_list_can_be_set_on_an_integer_list_option(headless: libsolid.Engine) -> None:
    settings = headless.settings
    settings.set("scene.animation.indices", [0, 1])
    assert settings.get("scene.animation.indices") == [0, 1]
    settings.set("scene.animation.indices", [])  # used to raise OptionError
    assert settings.get("scene.animation.indices") == []
    with pytest.raises(libsolid.OptionError):
        settings.set("scene.animation.indices", [1.5])


def test_option_value_conversion_is_exact() -> None:
    model = libsolid.SceneModel(
        options={
            "flag": True,
            "int": 1,
            "big": 2**40,
            "float": 1.5,
            "whole_float": 2.0,
            "text": "text",
            "ints": [1, 2],
            "floats": [1.0, 2.5],
            "mixed": [1, 2.5],
            "empty": [],
            "tuple": (3, 4),  # type: ignore[dict-item]
        }
    )
    options = model.options
    expected: dict[str, OptionValue] = {
        "flag": True,
        "int": 1,
        "big": float(2**40),
        "float": 1.5,
        "whole_float": 2.0,
        "text": "text",
        "ints": [1, 2],
        "floats": [1.0, 2.5],
        "mixed": [1.0, 2.5],
        "empty": [],
        "tuple": [3, 4],
    }
    assert options == expected
    assert type(options["flag"]) is bool
    assert type(options["int"]) is int
    assert type(options["big"]) is float
    assert type(options["whole_float"]) is float
    ints = options["ints"]
    assert isinstance(ints, list) and all(type(item) is int for item in ints)
    mixed = options["mixed"]
    assert isinstance(mixed, list) and all(type(item) is float for item in mixed)


@pytest.mark.parametrize(
    "bad", [None, {"a": 1}, b"bytes", [True, False], ["a"], [1, "a"], object()]
)
def test_option_value_rejects_other_types(bad: object) -> None:
    with pytest.raises(TypeError):
        libsolid.SceneModel(options={"x": bad})  # type: ignore[dict-item]


def test_invalid_values_raise_option_error_without_changing_state(
    headless: libsolid.Engine,
) -> None:
    settings = headless.settings
    with pytest.raises(libsolid.OptionError):
        settings.set("render.background.skybox", "nope")
    with pytest.raises(libsolid.OptionError):
        settings.light_intensity = -1.0
    with pytest.raises(libsolid.OptionError):
        settings.up_direction = [0.0, 0.0, 0.0]
    with pytest.raises(libsolid.OptionError):
        settings.set("render.light.intensity", None)
    assert settings.skybox == libsolid.Skybox.DISABLED
    assert settings.light_intensity == 1.0
    assert headless.scene_model().options == {}


def test_unknown_option_names_suggest_the_closest(headless: libsolid.Engine) -> None:
    with pytest.raises(libsolid.OptionError, match=r"render\.grid\.enable"):
        headless.settings.get("render.grid.enabel")
    for call in (
        lambda: headless.settings.set("no.such.option", True),
        lambda: headless.settings.set_string("no.such.option", "1"),
        lambda: headless.settings.describe("no.such.option"),
    ):
        with pytest.raises(libsolid.OptionError) as excinfo:
            call()
        assert type(excinfo.value) is libsolid.OptionError


def test_describe_domains(headless: libsolid.Engine) -> None:
    settings = headless.settings
    intensity = settings.describe("render.light.intensity")
    assert intensity.type == libsolid.OptionType.DOUBLE
    assert not intensity.optional
    assert intensity.range is not None and intensity.range.maximum == 5.0
    assert intensity.enumeration is None

    skybox = settings.describe("render.background.skybox")
    assert skybox.enumeration is not None and len(skybox.enumeration) == 3

    assert settings.describe("scene.camera.index").index is not None
    hdri = settings.describe("render.hdri.file")
    assert hdri.optional and hdri.type == libsolid.OptionType.PATH
    assert hdri.range is None and hdri.enumeration is None and hdri.index is None
    assert len(libsolid.RenderSettings.names()) > 50


def test_every_option_survives_a_generic_round_trip(headless: libsolid.Engine) -> None:
    settings = headless.settings
    for name in libsolid.RenderSettings.names():
        value = settings.get(name)
        if value is not None:
            settings.set(name, value)
            assert settings.get(name) == value, name


def test_lights_have_stable_identifiers(headless: libsolid.Engine) -> None:
    settings = headless.settings
    first = settings.add_light(libsolid.LightState(intensity=0.5, positional=True))
    second = settings.add_light(libsolid.LightState(color=(1, 0, 0)))
    assert first != second and first != 0
    assert settings.light_count == 2
    assert [light.id for light in settings.lights] == [first, second]
    assert settings.lights[0].state.intensity == 0.5
    assert settings.lights[1].state.color == [1.0, 0.0, 0.0]

    updated = libsolid.LightState(intensity=2.0, type=libsolid.LightType.HEADLIGHT)
    settings.update_light(first, updated)
    assert settings.lights[0].state == updated
    settings.remove_light(first)
    assert [light.id for light in settings.lights] == [second]
    with pytest.raises(libsolid.Error):
        settings.remove_light(first)
    settings.remove_all_lights()
    assert settings.light_count == 0
    assert headless.scene_model().lights == []
