"""Entry point: ``python -m solid_qt [FILE]``."""

from __future__ import annotations

import argparse
import os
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
    parser.add_argument(
        "files", nargs="*", type=Path, metavar="FILE", help="3D models to open (the first is shown)"
    )
    parser.add_argument(
        "--no-single-instance",
        action="store_true",
        help="do not hand the files to a running Solid: always start a new process",
    )
    parsed = parser.parse_args(arguments[1:])
    # Qt takes this variable out of the environment when it starts: read it first.
    activation_token = os.environ.get("XDG_ACTIVATION_TOKEN", "")
    # Qt is imported only now: argument errors and --help need no display.
    from . import _config, bootstrap, instance_message
    from .application import LaunchOptions, SolidApplication

    app = bootstrap.create_application(arguments)
    files = tuple(path.resolve() for path in parsed.files)
    instance = None
    if not parsed.no_single_instance:
        from .single_instance import Claim, SingleInstance

        instance = SingleInstance(_config.APP_ID, app)
        claim = instance.claim(instance_message.Request(files, activation_token))
        if claim is Claim.DELIVERED:
            return 0  # the running Solid shows the files
        if claim is Claim.ALONE:
            instance = None
    return SolidApplication(app, LaunchOptions(files=files, instance=instance)).run()


if __name__ == "__main__":
    raise SystemExit(main())
