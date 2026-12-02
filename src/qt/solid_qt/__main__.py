"""Entry point: ``python -m solid_qt [FILE]``."""

from __future__ import annotations

import argparse
import sys
from pathlib import Path


def main(argv: list[str] | None = None) -> int:
    """Run the application.

    Args:
        argv: The command line. Defaults to ``sys.argv``.

    Returns:
        The exit status.
    """
    arguments = list(sys.argv if argv is None else argv)
    parser = argparse.ArgumentParser(prog="solid", description="View 3D models.")
    parser.add_argument("files", nargs="*", type=Path, metavar="FILE", help="a 3D model to open")
    parsed = parser.parse_args(arguments[1:])
    # Qt is imported only now: argument errors and --help need no display.
    from . import bootstrap
    from .application import LaunchOptions, SolidApplication

    app = bootstrap.create_application(arguments)
    options = LaunchOptions(files=tuple(path.resolve() for path in parsed.files))
    return SolidApplication(app, options).run()


if __name__ == "__main__":
    raise SystemExit(main())
