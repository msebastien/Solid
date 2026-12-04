"""Python binding of libsolid, the 3D visualization engine of Solid (powered by libf3d).

The native classes come from the compiled module ``libsolid._core``; the exceptions and
:class:`ViewerSettings` are pure Python. Importing this package requires
``GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096`` in the environment of the interpreter:
without it, the import fails with an explanation of how to set it.
"""

from __future__ import annotations

import atexit
from typing import TypeAlias

from ._diagnostics import explain_import_error
from ._errors import ContextError, Error, LoadError, OptionError

try:
    from ._core import (
        Antialiasing,
        CameraController,
        CameraPose,
        Engine,
        FormatInfo,
        GestureKind,
        GlBackend,
        GraphicsFailed,
        IndexDomain,
        LibraryInfo,
        Light,
        LightState,
        LightType,
        LoadErrorKind,
        LoadFailed,
        LoadStarted,
        LogLevel,
        ModelInfo,
        ModelLoaded,
        ModelNavigator,
        NavigatorChanged,
        NavigatorState,
        OperationFailed,
        OptionDescription,
        OptionType,
        RangeDomain,
        RenderSettings,
        Runtime,
        RuntimeConfig,
        SceneModel,
        Skybox,
        StandardView,
        Viewer,
        __version__,
    )
except ImportError as error:
    explanation = explain_import_error(error)
    if explanation is None:
        raise
    raise ImportError(explanation, name=error.name, path=error.path) from error

from .settings import ViewerSettings  # noqa: E402  (after the guarded import of _core)

# A render thread still running while the interpreter is torn down would crash it. The
# applications join them earlier, while their display exists; this is for everything else.
atexit.register(Runtime.join_render_threads)

OptionValue: TypeAlias = bool | int | float | str | list[float] | list[int]
"""Value of a generic option (``bool`` is checked before ``int``)."""

ViewerEvent: TypeAlias = (
    LoadStarted | ModelLoaded | LoadFailed | NavigatorChanged | OperationFailed | GraphicsFailed
)
"""Any event returned by :meth:`Viewer.drain_events`; usable with ``isinstance`` and ``match``."""

__all__ = [
    "Antialiasing",
    "CameraController",
    "CameraPose",
    "ContextError",
    "Engine",
    "Error",
    "FormatInfo",
    "GestureKind",
    "GlBackend",
    "GraphicsFailed",
    "IndexDomain",
    "LibraryInfo",
    "Light",
    "LightState",
    "LightType",
    "LoadError",
    "LoadErrorKind",
    "LoadFailed",
    "LoadStarted",
    "LogLevel",
    "ModelInfo",
    "ModelLoaded",
    "ModelNavigator",
    "NavigatorChanged",
    "NavigatorState",
    "OperationFailed",
    "OptionDescription",
    "OptionError",
    "OptionType",
    "OptionValue",
    "RangeDomain",
    "RenderSettings",
    "Runtime",
    "RuntimeConfig",
    "SceneModel",
    "Skybox",
    "StandardView",
    "Viewer",
    "ViewerEvent",
    "ViewerSettings",
    "__version__",
]
