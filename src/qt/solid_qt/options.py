"""The render preferences as the engine options that ``SolidView.setOption`` takes, free of Qt.

``ViewerSettings.to_options()`` already returns plain values (``None`` to unset an option, bool,
float, str, list of floats). They must reach the plugin as they are: PySide6 turns a ``float``
into a ``double`` and a list of floats into a list of doubles, which the C++ side keeps as
doubles. Passing them through JavaScript would not do, because JavaScript has one number type
and a whole number such as ``1.0`` or ``[0, 1, 0]`` would arrive as integers.
"""

from __future__ import annotations

from collections.abc import Collection

from libsolid import OptionValue, ViewerSettings

__all__ = ["OptionValue", "options_to_send"]


def options_to_send(
    settings: ViewerSettings, changed: Collection[str] | None = None
) -> list[tuple[str, OptionValue | None]]:
    """Return the options to send to a view.

    Args:
        settings: The render preferences.
        changed: The names to send (the result of ``AppState.update_settings``), or ``None`` to
            send every option (a new view).

    Returns:
        ``(name, value)`` pairs in the order of the settings. A ``None`` value unsets the option.
    """
    return [
        (name, value)
        for name, value in settings.to_options().items()
        if changed is None or name in changed
    ]
