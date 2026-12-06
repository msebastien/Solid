"""Fill the MIME types of the desktop file from the formats that libsolid can load.

Usage: ``make_desktop.py TEMPLATE OUTPUT [TEMPLATE OUTPUT]...``. Run at build time, with libsolid
importable. Each template is filled and written to the output that follows it: libsolid is
initialized once for all of them.
"""

from __future__ import annotations

import sys
from pathlib import Path

import libsolid
from solid_common import build_file_filter


def main(arguments: list[str]) -> int:
    """Write the desktop file.

    Args:
        arguments: ``[TEMPLATE, OUTPUT, ...]``: pairs of a template and the file to write.

    Returns:
        The exit status.
    """
    if not arguments or len(arguments) % 2 != 0:
        print(__doc__, file=sys.stderr)
        return 2
    libsolid.Runtime.initialize()

    def navigable(extension: str) -> bool:
        return libsolid.Runtime.is_navigable_file_name(f"model.{extension}")

    # Only the standard model/* types are declared: Solid must not claim images, and the
    # application/vnd.* types are unknown to shared-mime-info, so they would match nothing.
    mime_types = tuple(
        mime
        for mime in build_file_filter(libsolid.Runtime.supported_formats(), navigable).mime_types
        if mime.startswith("model/")
    )
    mime_list = "".join(f"{mime};" for mime in mime_types)
    for template, output in zip(arguments[0::2], arguments[1::2], strict=True):
        text = Path(template).read_text(encoding="utf-8")
        text = text.replace("@SOLID_MIME_TYPES@", mime_list)
        Path(output).parent.mkdir(parents=True, exist_ok=True)
        Path(output).write_text(text, encoding="utf-8")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
