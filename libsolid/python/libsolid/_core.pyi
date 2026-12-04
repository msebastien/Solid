"""Native core of libsolid. Import libsolid instead."""

from collections.abc import Callable, Mapping, Sequence
import enum
import os
import pathlib
from typing import Annotated

import numpy
from numpy.typing import NDArray

import libsolid._errors


class GlBackend(enum.Enum):
    """OpenGL context flavor of an externally owned context."""

    AUTO = 0

    EGL = 1

    GLX = 2

class LogLevel(enum.Enum):
    """Verbosity of the underlying f3d log."""

    DEBUG = 0

    INFO = 1

    WARNING = 2

    ERROR = 3

    QUIET = 4

class Skybox(enum.Enum):
    """How the HDRI environment is drawn behind the model."""

    DISABLED = 0

    ENABLED = 1

    BLURRED = 2

class Antialiasing(enum.Enum):
    """Anti-aliasing technique."""

    NONE = 0

    FXAA = 1

    SSAA = 2

    TAA = 3

class OptionType(enum.Enum):
    """Declared type of a generic engine option."""

    BOOL = 0

    INT = 1

    DOUBLE = 2

    RATIO = 3

    STRING = 4

    PATH = 5

    COLOR = 6

    DIRECTION = 7

    COLORMAP = 8

    TRANSFORM_2D = 9

    DOUBLE_VECTOR = 10

    INT_VECTOR = 11

class LightType(enum.Enum):
    """Kind of a light."""

    HEADLIGHT = 0

    CAMERA_LIGHT = 1

    SCENE_LIGHT = 2

class LoadErrorKind(enum.Enum):
    """Reason why a model could not be loaded."""

    NOT_FOUND = 0

    UNSUPPORTED_FORMAT = 1

    UNSUPPORTED_CONTENT = 2

    READER_FAILED = 3

    MODEL_CLEARED = 4

class GestureKind(enum.Enum):
    """Pointer drag behavior."""

    ORBIT = 0

    PAN = 1

    DOLLY = 2

class StandardView(enum.Enum):
    """Predefined viewing directions."""

    FRONT = 0

    BACK = 1

    LEFT = 2

    RIGHT = 3

    TOP = 4

    BOTTOM = 5

    ISOMETRIC = 6

class ModelInfo:
    """Information about the loaded model."""

    @property
    def path(self) -> pathlib.Path:
        """Absolute path of the model file."""

    @property
    def number_of_files(self) -> int: ...

    @property
    def number_of_actors(self) -> int: ...

    @property
    def number_of_points(self) -> int: ...

    @property
    def number_of_cells(self) -> int: ...

    def __eq__(self, other: object) -> bool: ...

    def __repr__(self) -> str: ...

class FormatInfo:
    """One file format that can be loaded."""

    @property
    def name(self) -> str: ...

    @property
    def description(self) -> str: ...

    @property
    def extensions(self) -> list[str]:
        """Extensions without the leading dot."""

    @property
    def mime_types(self) -> list[str]: ...

class LibraryInfo:
    """Versions and plugins of the running libraries."""

    @property
    def solid_version(self) -> str: ...

    @property
    def f3d_version(self) -> str: ...

    @property
    def vtk_version(self) -> str: ...

    @property
    def plugins(self) -> list[str]: ...

class RangeDomain:
    """Suggested numeric range of an option (a UI hint, not enforced)."""

    @property
    def minimum(self) -> bool | int | float | str | list[float] | list[int]: ...

    @property
    def maximum(self) -> bool | int | float | str | list[float] | list[int]: ...

    @property
    def increment(self) -> bool | int | float | str | list[float] | list[int]: ...

class IndexDomain:
    """Domain of an option holding an index."""

    @property
    def maximum(self) -> int | None:
        """Largest valid index, if known."""

class OptionDescription:
    """Metadata of a generic option. At most one domain is set."""

    @property
    def name(self) -> str: ...

    @property
    def type(self) -> OptionType: ...

    @property
    def optional(self) -> bool:
        """Whether it may be unset."""

    @property
    def range(self) -> RangeDomain | None: ...

    @property
    def enumeration(self) -> list[bool | int | float | str | list[float] | list[int]] | None:
        """Allowed values (enforced)."""

    @property
    def index(self) -> IndexDomain | None: ...

class LightState:
    """Parameters of a light added on top of the model lighting."""

    def __init__(self, type: LightType = LightType.SCENE_LIGHT, position: Sequence[float] = [0.0, 0.0, 0.0], color: Sequence[float] = [1.0, 1.0, 1.0], direction: Sequence[float] = [1.0, 0.0, 0.0], positional: bool = False, intensity: float = 1.0, enabled: bool = True) -> None: ...

    @property
    def type(self) -> LightType: ...

    @type.setter
    def type(self, arg: LightType, /) -> None: ...

    @property
    def position(self) -> list[float]: ...

    @position.setter
    def position(self, arg: Sequence[float], /) -> None: ...

    @property
    def color(self) -> list[float]: ...

    @color.setter
    def color(self, arg: Sequence[float], /) -> None: ...

    @property
    def direction(self) -> list[float]: ...

    @direction.setter
    def direction(self, arg: Sequence[float], /) -> None: ...

    @property
    def positional(self) -> bool: ...

    @positional.setter
    def positional(self, arg: bool, /) -> None: ...

    @property
    def intensity(self) -> float: ...

    @intensity.setter
    def intensity(self, arg: float, /) -> None: ...

    @property
    def enabled(self) -> bool: ...

    @enabled.setter
    def enabled(self, arg: bool, /) -> None: ...

    def __eq__(self, other: object) -> bool: ...

class Light:
    """A light together with its stable identifier."""

    def __init__(self, id: int, state: LightState) -> None: ...

    @property
    def id(self) -> int: ...

    @id.setter
    def id(self, arg: int, /) -> None: ...

    @property
    def state(self) -> LightState: ...

    @state.setter
    def state(self, arg: LightState, /) -> None: ...

    def __eq__(self, other: object) -> bool: ...

class CameraPose:
    """Turntable camera pose around the world up direction."""

    def __init__(self, focal_point: Sequence[float] = [0.0, 0.0, 0.0], distance: float = 1.0, azimuth_deg: float = 0.0, elevation_deg: float = 0.0, view_angle_deg: float = 30.0, orthographic_half_height: float | None = None) -> None: ...

    @property
    def focal_point(self) -> list[float]: ...

    @focal_point.setter
    def focal_point(self, arg: Sequence[float], /) -> None: ...

    @property
    def distance(self) -> float: ...

    @distance.setter
    def distance(self, arg: float, /) -> None: ...

    @property
    def azimuth_deg(self) -> float: ...

    @azimuth_deg.setter
    def azimuth_deg(self, arg: float, /) -> None: ...

    @property
    def elevation_deg(self) -> float: ...

    @elevation_deg.setter
    def elevation_deg(self, arg: float, /) -> None: ...

    @property
    def view_angle_deg(self) -> float: ...

    @view_angle_deg.setter
    def view_angle_deg(self, arg: float, /) -> None: ...

    @property
    def orthographic_half_height(self) -> float | None: ...

    @orthographic_half_height.setter
    def orthographic_half_height(self, arg: float | None, /) -> None: ...

    def __eq__(self, other: object) -> bool: ...

class SceneModel:
    """
    Everything needed to rebuild an engine: model, options, camera, lights.
    """

    def __init__(self, model_path: str | os.PathLike | None = None, options: Mapping[str, bool | int | float | str | list[float] | list[int]] = {}, camera: CameraPose | None = None, lights: Sequence[Light] = []) -> None: ...

    @property
    def model_path(self) -> pathlib.Path | None: ...

    @model_path.setter
    def model_path(self, arg: str | os.PathLike | None, /) -> None: ...

    @property
    def options(self) -> dict[str, bool | int | float | str | list[float] | list[int]]: ...

    @options.setter
    def options(self, arg: Mapping[str, bool | int | float | str | list[float] | list[int]], /) -> None: ...

    @property
    def camera(self) -> CameraPose | None: ...

    @camera.setter
    def camera(self, arg: CameraPose | None, /) -> None: ...

    @property
    def lights(self) -> list[Light]: ...

    @lights.setter
    def lights(self, arg: Sequence[Light], /) -> None: ...

    def __eq__(self, other: object) -> bool: ...

class RuntimeConfig:
    """Options of Runtime.initialize."""

    def __init__(self, plugin_directories: Sequence[str | os.PathLike] = [], log_level: LogLevel | None = None) -> None: ...

    @property
    def plugin_directories(self) -> list[pathlib.Path]: ...

    @plugin_directories.setter
    def plugin_directories(self, arg: Sequence[str | os.PathLike], /) -> None: ...

    @property
    def log_level(self) -> LogLevel | None: ...

    @log_level.setter
    def log_level(self, arg: LogLevel | None, /) -> None: ...

class NavigatorState:
    """Position inside the current directory."""

    @property
    def current(self) -> pathlib.Path | None: ...

    @property
    def index(self) -> int:
        """Zero based position."""

    @property
    def count(self) -> int:
        """Number of files."""

    def __eq__(self, other: object) -> bool: ...

    def __repr__(self) -> str: ...

class LoadStarted:
    """
    A model is about to be loaded: published, and the notifier called, before the load starts.
    """

    @property
    def path(self) -> pathlib.Path:
        """The file being loaded."""

    def __repr__(self) -> str: ...

    __match_args__ = ("path",)

class ModelLoaded:
    """A model was loaded (or reloaded after a graphics re-attach)."""

    @property
    def info(self) -> ModelInfo: ...

    def __repr__(self) -> str: ...

    __match_args__ = ("info",)

class LoadFailed:
    """A model could not be loaded."""

    @property
    def path(self) -> pathlib.Path:
        """The requested file."""

    @property
    def error(self) -> libsolid._errors.LoadError:
        """Why it failed, as an (unraised) libsolid.LoadError."""

    def __repr__(self) -> str: ...

    __match_args__ = ("path", "error")

class NavigatorChanged:
    """The navigator moved or listed its directory again."""

    @property
    def state(self) -> NavigatorState: ...

    def __repr__(self) -> str: ...

    __match_args__ = ("state",)

class OperationFailed:
    """A queued operation, or a frame, failed."""

    @property
    def message(self) -> str: ...

    def __repr__(self) -> str: ...

    __match_args__ = ("message",)

class GraphicsFailed:
    """
    The engine could not be created; the viewer accepts no other graphics. Same text as Viewer.graphics_error.
    """

    @property
    def message(self) -> str: ...

    def __repr__(self) -> str: ...

    __match_args__ = ("message",)

class Runtime:
    """Process-wide initialization: plugins, logging, formats."""

    @staticmethod
    def initialize(config: RuntimeConfig | None = None) -> None:
        """
        Loads the plugins and sets the log level. Only the first call has an effect.
        """

    @staticmethod
    def is_initialized() -> bool: ...

    @staticmethod
    def join_render_threads() -> None:
        """
        Stops and joins the render thread of every Viewer, and refuses new ones. Blocks until the loads in progress end. Call it before the toolkit application or its display is destroyed; atexit calls it too. Idempotent. From a notifier running on a render thread it only requests the stop.
        """

    @staticmethod
    def supported_formats() -> list[FormatInfo]:
        """All formats that can be loaded."""

    @staticmethod
    def is_supported_file_name(file_name: str) -> bool:
        """Case-insensitive suffix match against every supported extension."""

    @staticmethod
    def is_navigable_file_name(file_name: str) -> bool:
        """Like is_supported_file_name, excluding raster image formats."""

    @staticmethod
    def library_info() -> LibraryInfo: ...

    @staticmethod
    def failed_plugins() -> list[str]: ...

class ModelNavigator:
    """Walks through the models of the directory of the current file."""

    def __init__(self) -> None: ...

    def set_current(self, file: str | os.PathLike) -> None: ...

    def refresh(self) -> None: ...

    def clear(self) -> None: ...

    @property
    def current(self) -> pathlib.Path | None: ...

    def next(self) -> pathlib.Path | None:
        """Moves to the following file, wrapping around."""

    def previous(self) -> pathlib.Path | None:
        """Moves to the preceding file, wrapping around."""

    @property
    def index(self) -> int: ...

    @property
    def count(self) -> int: ...

class CameraController:
    """
    Turntable camera of an Engine (obtained through Engine.camera). Raises libsolid.Error once the engine is closed.
    """

    def begin_gesture(self, kind: GestureKind, x: float, y: float) -> None: ...

    def update_gesture(self, x: float, y: float) -> None: ...

    def end_gesture(self) -> None: ...

    def scroll(self, steps: float) -> None: ...

    def pinch(self, scale_factor: float, center_x: float, center_y: float) -> None: ...

    def rotate(self, degrees: float) -> None: ...

    def reset_view(self) -> None: ...

    def set_standard_view(self, view: StandardView) -> None: ...

    @property
    def orthographic(self) -> bool: ...

    @orthographic.setter
    def orthographic(self, arg: bool, /) -> None: ...

    @property
    def pose(self) -> CameraPose: ...

    @pose.setter
    def pose(self, arg: CameraPose, /) -> None: ...

class RenderSettings:
    """
    Rendering options and lights of an Engine (obtained through Engine.settings). Raises libsolid.Error once the engine is closed.
    """

    @property
    def hdri_file(self) -> pathlib.Path | None: ...

    @hdri_file.setter
    def hdri_file(self, arg: str | os.PathLike | None, /) -> None: ...

    @property
    def hdri_ambient(self) -> bool: ...

    @hdri_ambient.setter
    def hdri_ambient(self, arg: bool, /) -> None: ...

    @property
    def skybox(self) -> Skybox: ...

    @skybox.setter
    def skybox(self, arg: Skybox, /) -> None: ...

    @property
    def background_color(self) -> list[float]: ...

    @background_color.setter
    def background_color(self, arg: Sequence[float], /) -> None: ...

    @property
    def light_intensity(self) -> float: ...

    @light_intensity.setter
    def light_intensity(self, arg: float, /) -> None: ...

    @property
    def tone_mapping(self) -> bool: ...

    @tone_mapping.setter
    def tone_mapping(self, arg: bool, /) -> None: ...

    @property
    def antialiasing(self) -> Antialiasing: ...

    @antialiasing.setter
    def antialiasing(self, arg: Antialiasing, /) -> None: ...

    @property
    def ambient_occlusion(self) -> bool: ...

    @ambient_occlusion.setter
    def ambient_occlusion(self, arg: bool, /) -> None: ...

    @property
    def grid(self) -> bool: ...

    @grid.setter
    def grid(self, arg: bool, /) -> None: ...

    @property
    def edges(self) -> bool | None:
        """Edge display; None lets the model decide."""

    @edges.setter
    def edges(self, arg: bool | None, /) -> None: ...

    @property
    def up_direction(self) -> list[float]: ...

    @up_direction.setter
    def up_direction(self, arg: Sequence[float], /) -> None: ...

    def get(self, name: str) -> bool | int | float | str | list[float] | list[int] | None:
        """Value of an option, or None if an optional option is unset."""

    def set(self, name: str, value: bool | int | float | str | list[float] | list[int] | None) -> None:
        """Sets an option, or unsets an optional option when value is None."""

    def get_string(self, name: str) -> str | None: ...

    def set_string(self, name: str, value: str) -> None: ...

    def describe(self, name: str) -> OptionDescription: ...

    @staticmethod
    def names() -> list[str]:
        """All option names."""

    def add_light(self, state: LightState, id: int | None = None) -> int: ...

    def update_light(self, id: int, state: LightState) -> None: ...

    def remove_light(self, id: int) -> None: ...

    def remove_all_lights(self) -> None: ...

    @property
    def light_count(self) -> int: ...

    @property
    def lights(self) -> list[Light]: ...

class Engine:
    """
    A scene with its settings and, unless headless, a camera and an offscreen rendering window.

    An engine is confined to the thread that created it (the owner of its OpenGL context): create it, use it and close it on that thread. Calls release the GIL and are serialized, which only protects against use after close(), not against use from another thread.

    Engines drawing into a toolkit context exist only inside a Viewer.
    """

    @staticmethod
    def create_offscreen(width: int, height: int) -> Engine:
        """
        Engine with its own offscreen EGL context. Raises ContextError if EGL is unavailable.
        """

    @staticmethod
    def create_headless() -> Engine:
        """Engine without window nor camera, for metadata and options."""

    @property
    def is_headless(self) -> bool: ...

    def open(self, path: str | os.PathLike) -> ModelInfo:
        """
        Loads a model. Raises LoadError (with .kind) on failure; the previous model is kept except for LoadErrorKind.MODEL_CLEARED.
        """

    @property
    def model_info(self) -> ModelInfo | None: ...

    def resize(self, width_px: int, height_px: int) -> None: ...

    def render(self) -> None: ...

    def snapshot(self, transparent_background: bool = False) -> Annotated[NDArray[numpy.uint8], dict(shape=(None, None, 4), order='C')]:
        """
        Renders an image as a numpy array of shape (height, width, 4), dtype uint8 (RGBA), whose first row is the top of the picture.
        """

    def save_snapshot(self, path: str | os.PathLike, transparent_background: bool = False) -> None: ...

    def scene_model(self) -> SceneModel: ...

    def restore(self, model: SceneModel) -> None:
        """
        Replaces the whole state. Raises LoadError if the model file cannot be loaded; options, lights and camera are restored anyway.
        """

    @property
    def camera(self) -> CameraController: ...

    @property
    def settings(self) -> RenderSettings: ...

    def close(self) -> None:
        """
        Destroys the engine. Idempotent; the camera and settings proxies then raise Error.
        """

    @property
    def closed(self) -> bool: ...

    def __enter__(self) -> Engine: ...

    def __exit__(self, exc_type: object | None, exc_value: object | None, traceback: object | None) -> None: ...

class Viewer:
    """
    Thread-safe facade over an Engine, used by the graphical frontends.

    The engine runs on a render thread owned by the viewer, so that loading a model blocks nobody. Requests, input, events and queries may be called from any thread. attach_graphics, present_frame and release_graphics belong to the GL thread of the toolkit, with its context current. Call release_graphics() (or close()) with that context current before dropping the viewer, else a few OpenGL objects are leaked, with a warning. Neither of them, nor dropping the viewer, waits for the render thread; Runtime.join_render_threads() does.
    """

    def __init__(self) -> None: ...

    def request_open(self, path: str | os.PathLike) -> None: ...

    def request_next(self) -> bool: ...

    def request_previous(self) -> bool: ...

    def request_resize(self, width_px: int, height_px: int) -> None: ...

    def begin_gesture(self, kind: GestureKind, x: float, y: float) -> None: ...

    def update_gesture(self, x: float, y: float) -> None: ...

    def end_gesture(self) -> None: ...

    def scroll(self, steps: float) -> None: ...

    def pinch(self, scale_factor: float, center_x: float, center_y: float) -> None: ...

    def rotate(self, degrees: float) -> None: ...

    def reset_view(self) -> None: ...

    def set_standard_view(self, view: StandardView) -> None: ...

    def set_orthographic(self, enabled: bool) -> None: ...

    def request_set_option(self, name: str, value: bool | int | float | str | list[float] | list[int] | None) -> None: ...

    def request_set_option_string(self, name: str, value: str) -> None: ...

    def request_add_light(self, state: LightState) -> int: ...

    def request_update_light(self, id: int, state: LightState) -> None: ...

    def request_remove_light(self, id: int) -> None: ...

    def request_remove_all_lights(self) -> None: ...

    def attach_graphics(self, backend: GlBackend = GlBackend.AUTO) -> None:
        """
        Starts a render thread drawing for the current OpenGL context, with a context shared with it, and returns. Does nothing while an attach is pending. Raises ContextError if there is no current context; a later failure arrives as a GraphicsFailed event.
        """

    def present_frame(self) -> bool:
        """
        Copies the newest frame into the framebuffer bound for drawing, scaled to the last requested size. Returns False, drawing nothing, without a frame. Never waits for a load.
        """

    def release_graphics(self) -> None:
        """
        Frees the toolkit side OpenGL objects, whose context MUST be current, and asks the render thread to save the scene and destroy the engine, without waiting: has_graphics turns False once it has, and the notifier is called. Idempotent.
        """

    def attach_engine(self, engine: Engine) -> None:
        """
        Adopts a headless Engine on a render thread; it then raises Error when used directly. Any other engine raises Error and is kept. After Runtime.join_render_threads() the engine is destroyed and graphics_error says why.
        """

    def attach_offscreen(self, width_px: int, height_px: int) -> None:
        """
        Starts a render thread with its own offscreen engine. A failure to create it arrives as a GraphicsFailed event.
        """

    @property
    def has_graphics(self) -> bool:
        """True from an attach until the release is complete."""

    @property
    def release_requested(self) -> bool:
        """True once release_graphics() was called for the latest attach."""

    @property
    def graphics_error(self) -> str | None:
        """
        Why the engine could not be created, or None. Latched: no later attach is accepted.
        """

    def wait_until_idle(self, timeout_s: float) -> bool:
        """
        Waits until the requests are applied and their events published, or until a requested release is complete. Returns False without graphics, after a failure, or on timeout. Not from the notifier.
        """

    def snapshot(self, transparent_background: bool = False) -> Annotated[NDArray[numpy.uint8], dict(shape=(None, None, 4), order='C')]:
        """
        Renders an image on the render thread, after the requests made before, and waits for it: an array of shape (height, width, 4), dtype uint8 (RGBA), first row on top. Raises Error without graphics or if they are released meanwhile. Not from the notifier.
        """

    def set_notifier(self, notifier: Callable[[], object] | None) -> None:
        """
        Sets the function called, from any thread, whenever events are pending, a new frame is ready or a release is complete. It must only schedule that work on the GUI thread. Exceptions it raises are reported through sys.unraisablehook and swallowed. After close(), a callable raises Error; None is accepted.
        """

    def drain_events(self) -> list[ModelLoaded | LoadFailed | NavigatorChanged | OperationFailed | GraphicsFailed | LoadStarted]:
        """Takes the pending events."""

    @property
    def is_loading(self) -> bool:
        """
        A model is being loaded or waits to be: from an accepted request (or an attach with a model to restore) until the outcome of the last pending load. False after release_graphics() until the next request or attach, and after a graphics failure. Read it again after your own calls: they do not all call the notifier.
        """

    @property
    def needs_redraw(self) -> bool:
        """A frame newer than the last presented one is ready."""

    @property
    def navigator_state(self) -> NavigatorState: ...

    def scene_model(self) -> SceneModel: ...

    def close(self) -> None:
        """
        release_graphics() and drops the notifier: it is never called again. The OpenGL context MUST be current when toolkit graphics are attached. Does not wait for the render thread. Idempotent; attach_* and set_notifier(callable) raise Error afterwards.
        """

    @property
    def closed(self) -> bool: ...

    def __enter__(self) -> Viewer: ...

    def __exit__(self, exc_type: object | None, exc_value: object | None, traceback: object | None) -> None: ...

__version__: str
