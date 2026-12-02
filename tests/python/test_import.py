"""Import of the package and its diagnostics."""

from __future__ import annotations

import os
import pickle
import subprocess
import sys

import pytest

import libsolid
from libsolid._diagnostics import explain_import_error

TLS_MESSAGE = "libjemalloc.so.2: cannot allocate memory in static TLS block"


def test_public_names_are_exported() -> None:
    for name in libsolid.__all__:
        assert hasattr(libsolid, name), name
    assert libsolid.__version__ == libsolid.Runtime.library_info().solid_version


def test_exception_hierarchy() -> None:
    assert issubclass(libsolid.Error, RuntimeError)
    for kind in (libsolid.ContextError, libsolid.OptionError, libsolid.LoadError):
        assert issubclass(kind, libsolid.Error)


def test_static_tls_failure_is_explained() -> None:
    explanation = explain_import_error(ImportError(TLS_MESSAGE))
    assert explanation is not None
    assert "GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096" in explanation
    assert TLS_MESSAGE in explanation
    assert "BEFORE" in explanation


def test_other_import_errors_are_left_alone() -> None:
    assert explain_import_error(ImportError("No module named 'nothing'")) is None


def test_load_error_pickles_with_its_kind() -> None:
    error = libsolid.LoadError("boom", libsolid.LoadErrorKind.NOT_FOUND)
    copy = pickle.loads(pickle.dumps(error))
    assert isinstance(copy, libsolid.LoadError)
    assert (copy.message, copy.kind, str(copy)) == (
        "boom",
        libsolid.LoadErrorKind.NOT_FOUND,
        "boom",
    )


def test_import_without_the_tunable_gives_the_helpful_message() -> None:
    environment = {k: v for k, v in os.environ.items() if k != "GLIBC_TUNABLES"}
    result = subprocess.run(
        [sys.executable, "-c", "import libsolid"],
        env=environment,
        capture_output=True,
        text=True,
        timeout=120,
        check=False,
    )
    if result.returncode == 0:
        pytest.skip("the static TLS failure does not reproduce on this system")
    if "static TLS block" not in result.stderr:
        pytest.skip(f"the import fails for another reason:\n{result.stderr}")
    assert "ImportError" in result.stderr
    assert "GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096" in result.stderr
