"""Entry point: ``python -m solid_gtk [FILE]``."""

from __future__ import annotations

import sys

from . import bootstrap, opengl


def main(argv: list[str] | None = None) -> int:
    """Run the application.

    Args:
        argv: The command line. Defaults to ``sys.argv``.

    Returns:
        The exit status.
    """
    opengl.disable_opengl_es()  # before anything imports Gtk
    try:
        bootstrap.prepare()
    except RuntimeError as error:
        print(f"solid: {error}", file=sys.stderr)
        return 1
    # Only now: importing these loads the .ui templates from the registered resources, and the
    # SolidGLArea type must exist before the window template is instantiated.
    from . import view  # noqa: F401
    from .application import SolidApplication

    return int(SolidApplication().run(sys.argv if argv is None else argv))


if __name__ == "__main__":
    raise SystemExit(main())
