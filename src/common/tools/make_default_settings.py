"""Write the default settings of the application as JSON.

Usage: ``make_default_settings.py OUTPUT``. Run at build time, with libsolid importable.

The file is the ``ViewerSettings`` that a user who changed nothing gets, dumped from the very code
that validates it, so that it can never disagree with the application. It is application data
(installed in ``<prefix>/share/<app ID>/``): the frontends read it for the initial settings and for
"Restore Defaults".
"""

from __future__ import annotations

import os
import sys
import tempfile
from pathlib import Path

from libsolid import ViewerSettings


def main(arguments: list[str]) -> int:
    """Write the default settings.

    The data goes to a temporary file next to ``OUTPUT``, which then replaces it, so that a
    failed run never leaves a partial file that looks up to date.

    Args:
        arguments: ``[OUTPUT]``.

    Returns:
        The exit status.
    """
    if len(arguments) != 1:
        print(__doc__, file=sys.stderr)
        return 2
    output = Path(arguments[0])
    output.parent.mkdir(parents=True, exist_ok=True)
    descriptor, temporary = tempfile.mkstemp(
        dir=output.parent, prefix=f".{output.name}.", suffix=".tmp"
    )
    try:
        with os.fdopen(descriptor, "w", encoding="utf-8") as handle:
            handle.write(ViewerSettings().model_dump_json(indent=2))
            handle.write("\n")
        os.chmod(temporary, 0o644)  # mkstemp gives 0600: this is plain, shared data
        os.replace(temporary, output)
    except BaseException:
        Path(temporary).unlink(missing_ok=True)
        raise
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
