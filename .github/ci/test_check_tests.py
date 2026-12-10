"""Tests of the CI test gate. The fixtures copy the formats that ctest 4.x writes."""

import json
import re
from collections.abc import Sequence
from dataclasses import dataclass
from pathlib import Path
from xml.sax.saxutils import escape, quoteattr

import pytest

import check_tests

CI_DIR = Path(__file__).resolve().parent
REPOSITORY = CI_DIR.parents[1]
REGEX_SKIP = "SKIP_REGULAR_EXPRESSION_MATCHED"

PASS_OUTPUT = """[ RUN      ] Plain.Passes
[       OK ] Plain.Passes (0 ms)
[----------] 1 test from Plain (0 ms total)
[  PASSED  ] 1 test.
"""

GLX = "gpu.internal.Backends/FrameRingTest.Presents/GLX"
GTEST_SKIP_OUTPUT = """Running main() from /usr/src/debug/gtest/googletest/src/gtest_main.cc
Note: Google Test filter = Locale.Comma
[==========] Running 1 test from 1 test suite.
[----------] Global test environment set-up.
[----------] 1 test from Locale
[ RUN      ] Locale.Comma
/src/tests/cpp/locale_test.cpp:25: Skipped
no comma-decimal locale is installed

[  SKIPPED ] Locale.Comma (0 ms)
[----------] 1 test from Locale (0 ms total)

[----------] Global test environment tear-down
[==========] 1 test from 1 test suite ran. (0 ms total)
[  PASSED  ] 0 tests.
[  SKIPPED ] 1 test, listed below:
[  SKIPPED ] Locale.Comma
"""

TOO_FAST = "rendering is too fast (0.123 s) to observe the GIL"
NO_EGL = "offscreen EGL rendering is unavailable: no"
PYTEST_SKIP_OUTPUT = f""".sssss    [100%]
=========================== short test summary info ============================
SKIPPED [1] ../../../tests/python/test_engine.py:294: {TOO_FAST}
SKIPPED [3] ../../../tests/python/conftest.py:51: {NO_EGL}
SKIPPED [1] ../../../tests/python/test_import.py:66: the import fails for another reason:
Traceback: boom
1 passed, 5 skipped in 0.01s
"""

ONE_TIMING_SKIP = f"""s    [100%]
=========================== short test summary info ============================
SKIPPED [1] ../../../tests/python/test_engine.py:294: {TOO_FAST}
1 skipped in 0.30s
"""

SOLID_SKIP_OUTPUT = "-- SOLID_SKIP: /usr/local does not belong to root on this host\n"


@dataclass(frozen=True)
class Case:
    """One test of a fake ctest run.

    Attributes:
        name: The ctest name.
        output: What it printed; None leaves it out of LastTest.log.
        status: The JUnit status; None leaves it out of the JUnit file.
        message: The message of the JUnit ``skipped`` or ``failure`` element.
        listed: Whether it is in the test listing.
    """

    name: str
    output: str | bytes | None = PASS_OUTPUT
    status: str | None = "run"
    message: str = ""
    listed: bool = True


def listing_json(cases: Sequence[Case]) -> str:
    tests = [{"name": case.name, "properties": []} for case in cases if case.listed]
    return json.dumps({"kind": "ctestInfo", "version": {"major": 1, "minor": 0}, "tests": tests})


def junit_xml(cases: Sequence[Case]) -> str:
    lines = ['<?xml version="1.0" encoding="UTF-8"?>', '<testsuite name="(empty)">']
    for case in cases:
        if case.status is None:
            continue
        name = quoteattr(case.name)
        lines.append(f'<testcase name={name} classname={name} time="0" status="{case.status}">')
        if case.status == "fail":
            lines.append(f"<failure message={quoteattr(case.message)}/>")
        elif case.status == "notrun":
            lines.append(f"<skipped message={quoteattr(case.message)}/>")
        output = case.output if isinstance(case.output, str) else ""
        lines.append(f"<system-out>{escape(output.replace(chr(27), ''))}</system-out>")
        lines.append("</testcase>")
    lines.append("</testsuite>")
    return "\n".join(lines)


def last_test_log(cases: Sequence[Case]) -> bytes:
    rule = b"-" * 58 + b"\n"
    log = b"Start testing: Dec 10 21:51 CET\n" + rule
    for number, case in enumerate(cases, start=1):
        if case.output is None:
            continue
        name = case.name.encode()
        output = case.output.encode() if isinstance(case.output, str) else case.output
        if output and not output.endswith(b"\n"):
            output += b"\n"
        index = f"{number}/{len(cases)}".encode()
        log += index + b" Testing: " + name + b"\n" + index + b" Test: " + name + b"\n"
        log += b'Command: "/usr/bin/cmake" "-P" "script.cmake"\nDirectory: /build\n'
        log += b'"' + name + b'" start time: Dec 10 21:51 CET\nOutput:\n' + rule
        log += output + b"<end of output>\nTest time =   0.01 sec\n" + rule
        # ctest quotes the expression here: it is not a skip.
        log += b"Test Pass Reason:\nSkip regular expression found in output. Regex=[SOLID_SKIP:]\n"
        log += b'"' + name + b'" time elapsed: 00:00:00\n' + rule + b"\n"
    return log + b"End testing: Dec 10 21:51 CET\n"


def allow(test: str, match: str, *, profile: str = "gtk", optional: bool = False) -> str:
    return (
        f"[[allowed_skips]]\nprofiles = ['{profile}']\ntest = '{test}'\nmatch = '{match}'\n"
        f"reason = 'impossible here'\noptional = {str(optional).lower()}\n"
    )


def policy_toml(required: Sequence[str], extra: str = "") -> str:
    names = ", ".join(f"'{name}'" for name in required)
    return f"[profiles.gtk]\nrequired = [{names}]\n{extra}"


@dataclass(frozen=True)
class GateRun:
    code: int
    summary: str
    log: str


class Gate:
    """Writes the inputs of a fake run and runs the command line on them."""

    def __init__(self, directory: Path, caplog: pytest.LogCaptureFixture) -> None:
        self.directory = directory
        self.caplog = caplog
        self.policy = directory / "test-policy.toml"
        self.listing = directory / "ctest-tests.json"
        self.junit = directory / "ctest-junit.xml"
        self.log = directory / "LastTest.log"
        self.summary = directory / "gate-summary.md"

    def write(self, cases: Sequence[Case], policy: str | None = None) -> None:
        required = [cases[0].name]
        self.policy.write_text(policy if policy is not None else policy_toml(required))
        self.listing.write_text(listing_json(cases))
        self.junit.write_text(junit_xml(cases))
        self.log.write_bytes(last_test_log(cases))

    def arguments(self, profile: str = "gtk") -> list[str]:
        return [
            f"--profile={profile}",
            f"--policy={self.policy}",
            f"--tests-json={self.listing}",
            f"--junit={self.junit}",
            f"--log={self.log}",
            f"--summary={self.summary}",
        ]

    def main(self) -> GateRun:
        self.caplog.clear()
        code = check_tests.main(self.arguments())
        summary = self.summary.read_text() if self.summary.exists() else ""
        return GateRun(code, summary, self.caplog.text)

    def run(self, cases: Sequence[Case], extra: str = "") -> GateRun:
        self.write(cases, policy_toml([cases[0].name], extra))
        return self.main()


@pytest.fixture(autouse=True)
def no_step_summary(monkeypatch: pytest.MonkeyPatch) -> None:
    # In CI the variable is set: the fake runs must not reach the summary of the job.
    monkeypatch.delenv("GITHUB_STEP_SUMMARY", raising=False)


@pytest.fixture
def gate(tmp_path: Path, caplog: pytest.LogCaptureFixture) -> Gate:
    caplog.set_level("INFO")
    return Gate(tmp_path, caplog)


def test_clean_run_passes(gate: Gate) -> None:
    result = gate.run([Case("unit.Plain.Passes"), Case("install.scope", output="-- ok\n")])
    assert result.code == 0, result.log
    assert "## Test gate `gtk`: passed" in result.summary
    assert "| `unit.` | 1 |  | 1 | 0 | 0 | 0 | 0 |" in result.summary
    assert "| **Total** | 2 |  | 2 | 0 | 0 | 0 | 0 |" in result.summary


@pytest.mark.parametrize(
    ("status", "message"),
    [("notrun", REGEX_SKIP), ("run", "")],
    ids=["reported-by-ctest", "hidden-in-a-pass"],
)
def test_gtest_skip_fails_with_its_reason(gate: Gate, status: str, message: str) -> None:
    case = Case("unit.Locale.Comma", GTEST_SKIP_OUTPUT, status, message)
    result = gate.run([case])
    assert result.code == 1
    assert "unit.Locale.Comma: skip not in the allowlist: no comma-decimal locale" in result.log
    assert "| `unit.` | 1 |  | 0 | 0 | 0 | 1 | 0 |" in result.summary


def test_allowed_skip_passes_and_is_listed(gate: Gate) -> None:
    case = Case("unit.Locale.Comma", GTEST_SKIP_OUTPUT, "notrun", REGEX_SKIP)
    result = gate.run([case], allow(r"unit\.Locale\.Comma", "comma-decimal locale"))
    assert result.code == 0, result.log
    assert "### Allowed skips (1)" in result.summary
    assert "`impossible here`" in result.summary


@pytest.mark.parametrize(
    ("output", "message"),
    [
        (GTEST_SKIP_OUTPUT.replace("no comma-decimal locale is installed", ""), "(no skip"),
        (GTEST_SKIP_OUTPUT.replace("is installed", "is\ninstalled"), "locale is installed"),
        ("[  SKIPPED ] Locale.Comma (0 ms)\n", "(no skip message)"),
    ],
    ids=["no-message", "two-lines", "marker-only"],
)
def test_gtest_message_variants(output: str, message: str) -> None:
    skips = check_tests.find_skips("unit.Locale.Comma", output)
    assert len(skips) == 1
    assert message in skips[0].message


def test_pytest_skips_inside_a_passing_file_fail(gate: Gate) -> None:
    result = gate.run([Case("python.test_engine", PYTEST_SKIP_OUTPUT)])
    assert result.code == 1
    assert "test_engine.py:294" in result.log
    assert "offscreen EGL rendering is unavailable" in result.log
    assert "the import fails for another reason" in result.log
    assert "failed: 3 problem(s)" in result.log


def test_allowlist_entry_does_not_cover_other_skips_of_the_file(gate: Gate) -> None:
    result = gate.run(
        [Case("python.test_engine", PYTEST_SKIP_OUTPUT)],
        allow(r"python\.test_engine", "rendering is too fast"),
    )
    assert result.code == 1
    assert "offscreen EGL" in result.log
    assert "skip not in the allowlist: ../../../tests/python/test_engine.py" not in result.log


def test_pytest_skip_count_without_summary_lines_is_a_skip() -> None:
    skips = check_tests.find_skips("python.test_x", "s.\n==== 1 passed, 2 skipped in 65.10s ====\n")
    assert [skip.message for skip in skips] == [
        "unlisted pytest skips: 2 skipped, 0 in the summary"
    ]


def test_colored_output_is_read() -> None:
    output = "\x1b[33mSKIPPED\x1b[0m [1] test_x.py:1: no\n"
    [skip] = check_tests.find_skips("python.test_x", output)
    assert skip.message == "test_x.py:1: no"


@pytest.mark.parametrize("status", ["notrun", "run"])
def test_solid_skip_fails(gate: Gate, status: str) -> None:
    message = REGEX_SKIP if status == "notrun" else ""
    result = gate.run([Case("install.scope", SOLID_SKIP_OUTPUT, status, message)])
    assert result.code == 1
    assert "install.scope: skip not in the allowlist: /usr/local does not belong" in result.log


def test_test_pattern_must_match_the_whole_name(gate: Gate) -> None:
    cases = [
        Case("install.local", SOLID_SKIP_OUTPUT, "notrun", REGEX_SKIP),
        Case("install.local_default", SOLID_SKIP_OUTPUT, "notrun", REGEX_SKIP),
    ]
    result = gate.run(cases, allow(r"install\.local", "does not belong to root"))
    assert result.code == 1
    assert "install.local_default: skip not in the allowlist" in result.log
    assert "install.local: skip" not in result.log


@pytest.mark.parametrize(
    ("status", "message", "shown"),
    [("disabled", "", "Disabled"), ("notrun", "SKIP_RETURN_CODE=77", "SKIP_RETURN_CODE=77")],
)
def test_skip_without_output(gate: Gate, status: str, message: str, shown: str) -> None:
    case = Case("unit.Plain.Off", "", status, message)
    refused = gate.run([case])
    assert refused.code == 1
    assert f"unit.Plain.Off: skip not in the allowlist: {shown}" in refused.log
    accepted = gate.run([case], allow(r"unit\.Plain\.Off", shown))
    assert accepted.code == 0, accepted.log


@pytest.mark.parametrize("message", ["Unable to find executable", "Fixture dependency failed"])
def test_test_that_could_not_run_fails_despite_the_allowlist(gate: Gate, message: str) -> None:
    case = Case("install.checks", "", "notrun", message)
    result = gate.run([case], allow(r"install\.checks", ".", optional=True))
    assert result.code == 1
    assert f"install.checks: did not run (status notrun: {message})" in result.log


def test_failed_test_fails_the_gate(gate: Gate) -> None:
    result = gate.run([Case("unit.Plain.Fails", status="fail", message="Failed")])
    assert result.code == 1
    assert "unit.Plain.Fails: failed (Failed)" in result.log
    assert "| `unit.` | 1 |  | 0 | 1 | 0 | 0 | 0 |" in result.summary


def test_never_skip_wins_over_the_allowlist(gate: Gate) -> None:
    never = "[[never_skip]]\ntest = '.*/GLX'\nreason = 'Xvfb runs them'\n"
    case = Case(GLX, GTEST_SKIP_OUTPUT, "notrun", REGEX_SKIP)
    result = gate.run([case], never + allow(".*", "."))
    assert result.code == 1
    assert f"{GLX}: skipped" in result.log
    assert "may never be skipped: Xvfb runs them" in result.log


def test_missing_required_test_fails(gate: Gate) -> None:
    cases = [Case("unit.Plain.Passes")]
    gate.write(cases, policy_toml(["unit.Plain.Passes", "gtk.resources"]))
    result = gate.main()
    assert result.code == 1
    assert "gtk.resources: required test is not registered" in result.log


def test_prefix_floor(gate: Gate) -> None:
    floors = "[profiles.gtk.min_count]\n'viewer.' = 2\n'gpu.' = 1\n'qt.' = 1\n"
    # gpu.viewer.* does not count as viewer.*
    result = gate.run([Case("viewer.A.B"), Case("gpu.viewer.A.B")], floors)
    assert result.code == 1
    assert "viewer.*: 1 tests registered, at least 2 expected" in result.log
    assert "qt.*: 0 tests registered, at least 1 expected" in result.log
    assert "gpu.*" not in result.log
    assert "| `qt.` | 0 | 1 | 0 | 0 | 0 | 0 | 0 |" in result.summary


def test_stale_allowlist_entry_fails(gate: Gate) -> None:
    result = gate.run([Case("unit.Plain.Passes")], allow(r"unit\.Gone", "never"))
    assert result.code == 1
    assert "stale allowlist entry" in result.log
    assert r"unit\.Gone" in result.log


@pytest.mark.parametrize(
    "entry",
    [allow(r"unit\.Gone", "never", optional=True), allow(r"unit\.Gone", "never", profile="qt")],
    ids=["optional", "other-profile"],
)
def test_unused_entry_that_is_not_stale(gate: Gate, entry: str) -> None:
    result = gate.run([Case("unit.Plain.Passes")], entry)
    assert result.code == 0, result.log


def test_entry_of_another_profile_does_not_apply(gate: Gate) -> None:
    case = Case("install.scope", SOLID_SKIP_OUTPUT, "notrun", REGEX_SKIP)
    result = gate.run([case], allow(r"install\.scope", ".", profile="qt"))
    assert result.code == 1


@pytest.mark.parametrize(
    ("case", "problem"),
    [
        (Case("unit.B", status=None), "unit.B: registered but has no result"),
        (Case("unit.B", output=None), "unit.B: no output in LastTest.log"),
        (Case("unit.B", listed=False), "unit.B: has a result but is not in the test listing"),
    ],
    ids=["no-junit-result", "no-log-section", "not-listed"],
)
def test_inconsistent_inputs_fail(gate: Gate, case: Case, problem: str) -> None:
    result = gate.run([Case("unit.A"), case])
    assert result.code == 1
    assert problem in result.log


def test_log_may_hold_any_bytes(gate: Gate) -> None:
    binary = b"bad \xff\xfe bytes \x01\x1b[31mred\x0c\r ]]> <x> no newline at end"
    result = gate.run([Case("unit.Bytes", binary), Case("install.scope", SOLID_SKIP_OUTPUT)])
    assert result.code == 1
    assert "failed: 1 problem(s)" in result.log


def test_text_of_a_test_cannot_break_the_summary_table(gate: Gate) -> None:
    output = "SKIPPED [1] x.py:1: a | b `c` " + "d" * 400 + "\n"
    result = gate.run([Case("python.test_x", output)], allow(".*", "a"))
    assert result.code == 0, result.log
    assert "a \\| b 'c'" in result.summary
    assert "d" * 400 not in result.summary


def test_summary_is_appended_to_the_github_step_summary(
    gate: Gate, monkeypatch: pytest.MonkeyPatch
) -> None:
    step = gate.directory / "step.md"
    step.write_text("earlier step\n")
    monkeypatch.setenv("GITHUB_STEP_SUMMARY", str(step))
    result = gate.run([Case("unit.A")])
    assert result.code == 0, result.log
    assert step.read_text() == "earlier step\n" + result.summary


def test_unwritable_step_summary_only_warns(gate: Gate, monkeypatch: pytest.MonkeyPatch) -> None:
    monkeypatch.setenv("GITHUB_STEP_SUMMARY", str(gate.directory))
    result = gate.run([Case("unit.A")])
    assert result.code == 0
    assert "cannot append to GITHUB_STEP_SUMMARY" in result.log


def test_unwritable_summary_is_an_error(gate: Gate) -> None:
    gate.write([Case("unit.A")])
    gate.summary = gate.directory / "missing" / "gate-summary.md"
    assert gate.main().code == 2


@pytest.mark.parametrize("name", ["policy", "listing", "junit", "log"])
@pytest.mark.parametrize("content", [None, b"", b"  \n", b"garbage ["])
def test_unusable_input_never_passes(gate: Gate, name: str, content: bytes | None) -> None:
    gate.write([Case("unit.A")])
    path: Path = getattr(gate, name)
    if content is None:
        path.unlink()
    else:
        path.write_bytes(content)
    result = gate.main()
    assert result.code == 2
    assert str(path) in result.log


@pytest.mark.parametrize(
    ("name", "content"),
    [
        ("listing", '{"kind": "ctestInfo", "tests": []}'),
        ("listing", '{"tests": [{"name": "unit.A"}]}'),
        ("junit", '<testsuite name="(empty)"></testsuite>'),
        ("junit", '<testsuite><testcase name="unit.A"/></testsuite>'),
        ("log", "Start testing: Dec 10 21:51 CET\nEnd testing: Dec 10 21:51 CET\n"),
        ("log", "1/1 Testing: unit.A\n1/1 Test: unit.A\nOutput:\n" + "-" * 58 + "\ncut"),
    ],
    ids=["no-test", "not-ctest", "no-result", "no-status", "no-section", "truncated"],
)
def test_input_without_content_never_passes(gate: Gate, name: str, content: str) -> None:
    gate.write([Case("unit.A")])
    getattr(gate, name).write_text(content)
    assert gate.main().code == 2


@pytest.mark.parametrize(
    "policy",
    [
        policy_toml(["unit.A"], "unknown = 1\n"),
        policy_toml([]),
        policy_toml(["unit.A"], allow("(", "x")),
        policy_toml(["unit.A"], allow(".*", "")),
        policy_toml(["unit.A"], allow(".*", "x").replace("'impossible here'", "' '")),
        policy_toml(["unit.A"], allow(".*", "x").replace("reason = 'impossible here'\n", "")),
        policy_toml(["unit.A"], allow(".*", "x", profile="nope")),
        policy_toml(["unit.A"]).replace("profiles.gtk", "profiles.qt"),
    ],
    ids=[
        "unknown-key",
        "nothing-required",
        "bad-regex",
        "empty-regex",
        "blank-reason",
        "no-reason",
        "unknown-profile",
        "profile-not-defined",
    ],
)
def test_invalid_policy_is_rejected(gate: Gate, policy: str) -> None:
    gate.write([Case("unit.A")], policy)
    assert gate.main().code == 2


@pytest.mark.parametrize("arguments", [[], ["--profile=windows"]])
def test_bad_usage_exits_with_2(gate: Gate, arguments: list[str]) -> None:
    with pytest.raises(SystemExit) as error:
        check_tests.main(gate.arguments()[1:] + arguments)
    assert error.value.code == 2


# -- The policy of the repository ----------------------------------------------------------------


@pytest.fixture(scope="module")
def policy() -> check_tests.Policy:
    return check_tests.load_policy(CI_DIR / "test-policy.toml")


def declared_install_tests() -> set[str]:
    cmake = (REPOSITORY / "tests" / "install" / "CMakeLists.txt").read_text()
    return {f"install.{name}" for name in re.findall(r"solid_add_install_test\((\w+) ", cmake)}


@pytest.mark.parametrize(
    ("profile", "not_registered"),
    [
        ("gtk", set()),
        ("qt", set()),
        ("gtk-system", {"venv_refused"}),
        ("qt-system", {"venv_refused"}),
        (
            "asan",
            {"venv_refused", "generated", "consumer", "import", "system_modules", "frontend"},
        ),
    ],
)
def test_policy_names_every_install_test(
    policy: check_tests.Policy, profile: check_tests.ProfileName, not_registered: set[str]
) -> None:
    required = {name for name in policy.profiles[profile].required if name.startswith("install.")}
    assert required == declared_install_tests() - {f"install.{name}" for name in not_registered}


@pytest.mark.parametrize(
    "name",
    [
        GLX,
        "gpu.internal.Backends/SharedContext.MirrorsTheToolkitAttributes/GLX",
        "gpu.viewer.Backends/ViewerGpuTest.SeveralViewersShareTheToolkit/GLX",
        "gpu.internal.XErrorTrap.RecordsTheErrorsOfItsDisplay",
        "gpu.internal.XErrorTrapDeathTest.UntrappedErrorsEndTheProcess",
    ],
)
def test_policy_never_skips_glx(policy: check_tests.Policy, name: str) -> None:
    assert any(never.test.fullmatch(name) for never in policy.never_skip)


def test_policy_allows_egl_cases_to_be_listed(policy: check_tests.Policy) -> None:
    name = "gpu.internal.Backends/FrameRingTest.Presents/EGL"
    assert not any(never.test.fullmatch(name) for never in policy.never_skip)


def test_policy_accepts_the_timing_skip(policy: check_tests.Policy) -> None:
    [skip] = check_tests.find_skips("python.test_engine", ONE_TIMING_SKIP)
    assert any(rule.optional and rule.covers(skip) for rule in policy.allowed_skips)
    source = (REPOSITORY / "tests" / "python" / "test_engine.py").read_text()
    assert "rendering is too fast ({duration:.3f} s) to observe the GIL" in source
