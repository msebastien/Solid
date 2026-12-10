"""CI test gate: a test that was not registered, or that was skipped, is not a pass.

ctest alone cannot tell: a test whose tool is missing is simply not registered, a pytest file
with skipped cases is "Passed", and the reason of a GoogleTest skip is not in the JUnit file. The
gate therefore reads three files of one ctest run:

* the listing (``ctest --show-only=json-v1``, same label filter as the run): what is registered;
* the JUnit file (``ctest --output-junit``): the status of each test;
* ``Testing/Temporary/LastTest.log``: the complete output of each test, where skips are found.

The policy (``test-policy.toml``) says what must be registered and which skips are accepted.

Exit status: 0 the gate passed, 1 it failed, 2 bad usage or an input that is missing, empty or
malformed.
"""

import argparse
import logging
import os
import re
import sys
import tomllib
import xml.etree.ElementTree as ET
from collections import Counter
from collections.abc import Sequence
from dataclasses import dataclass, field
from enum import Enum
from pathlib import Path
from typing import Annotated, Literal, get_args

from pydantic import (
    AfterValidator,
    BaseModel,
    ConfigDict,
    Field,
    PositiveInt,
    StringConstraints,
    ValidationError,
)

logger = logging.getLogger("check_tests")

ProfileName = Literal["gtk", "qt", "asan", "gtk-system", "qt-system"]
Text = Annotated[str, StringConstraints(strip_whitespace=True, min_length=1)]

EXIT_PASSED = 0
EXIT_FAILED = 1
EXIT_BAD_INPUT = 2

# JUnit messages of ctest for a test that chose to skip. Any other "notrun" test (missing
# executable, failed fixture) is a failure.
_SKIP_MESSAGES = ("SKIP_REGULAR_EXPRESSION_MATCHED", "SKIP_RETURN_CODE=")

# One test of LastTest.log. Only <body> is the output of the test: the lines after it quote the
# skip regular expression of the test, which must not count as a skip.
_LOG_SECTION = re.compile(
    r"^\d+/\d+ Testing: (?P<name>[^\n]+)\n.*?^Output:\n-{10,}\n"
    r"(?P<body>.*?)^<end of output>\nTest time =",
    re.MULTILINE | re.DOTALL,
)
_ANSI_ESCAPE = re.compile(r"\x1b\[[0-9;]*m")
_GTEST_SKIP_START = re.compile(r".+:\d+: Skipped")
_GTEST_SKIPPED = "[  SKIPPED ]"
_PYTEST_SKIP = re.compile(r"^SKIPPED \[(?P<count>\d+)\] (?P<message>.*)$", re.MULTILINE)
# The last line of a pytest run, e.g. "1 passed, 5 skipped in 0.01s".
_PYTEST_TOTAL = re.compile(
    r"^(?:=+ )?(?:\d+ [a-z]+, )*(?P<count>\d+) skipped(?:, \d+ [a-z]+)* in \d+\.\d+s",
    re.MULTILINE,
)
_SOLID_SKIP = re.compile(r"SOLID_SKIP:(?P<message>.*)$", re.MULTILINE)
_NO_MESSAGE = "(no skip message)"
_CELL_LIMIT = 300


class InputError(Exception):
    """An input of the gate is missing, empty or malformed."""


# -- Policy --------------------------------------------------------------------------------------


class _PolicyModel(BaseModel):
    model_config = ConfigDict(extra="forbid", frozen=True)


def _not_empty(pattern: re.Pattern[str]) -> re.Pattern[str]:
    if not pattern.pattern:
        raise ValueError("an empty regular expression is not allowed")
    return pattern


Regex = Annotated[re.Pattern[str], AfterValidator(_not_empty)]


class NeverSkip(_PolicyModel):
    """Tests whose skip fails the gate whatever the allowlist says.

    Attributes:
        test: Regular expression that must match the whole ctest name.
        reason: Why these tests must run.
    """

    test: Regex
    reason: Text


class AllowedSkip(_PolicyModel):
    """A skip that is accepted.

    Attributes:
        profiles: Profiles the entry applies to.
        test: Regular expression that must match the whole ctest name.
        match: Regular expression searched in the message of the skip, so that the entry does
            not cover the other skips of the same test file.
        reason: Why the skip is accepted.
        optional: The skip depends on timing: the entry is not stale when it matches nothing.
    """

    profiles: tuple[ProfileName, ...] = Field(min_length=1)
    test: Regex
    match: Regex
    reason: Text
    optional: bool = False

    def covers(self, skip: "Skip") -> bool:
        """Tell whether this entry accepts a skip."""
        return bool(self.test.fullmatch(skip.test) and self.match.search(skip.message))


class ProfilePolicy(_PolicyModel):
    """What one CI build must register.

    Attributes:
        required: Exact ctest names that must be registered.
        min_count: For a name prefix, the smallest number of registered tests.
    """

    required: tuple[Text, ...] = Field(min_length=1)
    min_count: dict[Text, PositiveInt] = Field(default_factory=dict)


class Policy(_PolicyModel):
    """The content of ``test-policy.toml``."""

    profiles: dict[ProfileName, ProfilePolicy]
    never_skip: tuple[NeverSkip, ...] = ()
    allowed_skips: tuple[AllowedSkip, ...] = ()


# -- Inputs --------------------------------------------------------------------------------------


class _ListedTest(BaseModel):
    name: Text


class _Listing(BaseModel):
    kind: Literal["ctestInfo"]
    tests: list[_ListedTest] = Field(min_length=1)


@dataclass(frozen=True)
class JUnitCase:
    """The result of one test in the JUnit file of ctest.

    Attributes:
        status: ``run``, ``fail``, ``notrun`` or ``disabled``.
        message: Message of the ``skipped`` or ``failure`` element, or empty.
    """

    status: str
    message: str = ""

    @property
    def is_skip(self) -> bool:
        """Whether the test did not run because it is skipped or disabled."""
        if self.status in ("disabled", "skipped"):
            return True
        return self.status == "notrun" and self.message.startswith(_SKIP_MESSAGES)

    @property
    def failure(self) -> str | None:
        """Why the test failed, or None when it passed or was skipped."""
        if self.status == "run" or self.is_skip:
            return None
        if self.status == "fail":
            return f"failed ({self.message or 'no message'})"
        return f"did not run (status {self.status}: {self.message or 'no message'})"


def _read(path: Path) -> bytes:
    try:
        data = path.read_bytes()
    except OSError as error:
        raise InputError(f"cannot read {path}: {error.strerror}") from error
    if not data.strip():
        raise InputError(f"{path} is empty")
    return data


def load_policy(path: Path) -> Policy:
    """Read the policy file.

    Raises:
        InputError: The file cannot be read, is not TOML or does not follow the schema.
    """
    data = _read(path)
    try:
        return Policy.model_validate(tomllib.loads(data.decode("utf-8")))
    except (UnicodeDecodeError, tomllib.TOMLDecodeError, ValidationError) as error:
        raise InputError(f"invalid policy {path}: {error}") from error


def load_listing(path: Path) -> list[str]:
    """Read the names of the registered tests from ``ctest --show-only=json-v1``.

    Raises:
        InputError: The file cannot be read, is not such a listing or lists no test.
    """
    data = _read(path)
    try:
        listing = _Listing.model_validate_json(data)
    except ValidationError as error:
        raise InputError(f"invalid test listing {path}: {error}") from error
    return [test.name for test in listing.tests]


def load_junit(path: Path) -> dict[str, JUnitCase]:
    """Read the results of the JUnit file of ctest, by test name.

    Raises:
        InputError: The file cannot be read, is not XML or holds no result.
    """
    data = _read(path)
    try:
        root = ET.fromstring(data)
    except ET.ParseError as error:
        raise InputError(f"invalid JUnit file {path}: {error}") from error
    cases: dict[str, JUnitCase] = {}
    for element in root.iter("testcase"):
        name = element.get("name")
        status = element.get("status")
        if not name or not status:
            raise InputError(f"invalid JUnit file {path}: a testcase has no name or no status")
        detail = element.find("skipped")
        if detail is None:
            detail = element.find("failure")
        message = "" if detail is None else detail.get("message", "")
        cases[name] = JUnitCase(status, message)
    if not cases:
        raise InputError(f"invalid JUnit file {path}: it holds no test result")
    return cases


def load_log(path: Path) -> dict[str, str]:
    """Read the output of each test from ``LastTest.log``.

    The file holds whatever the tests printed, so bytes that are not UTF-8 are replaced.

    Raises:
        InputError: The file cannot be read or holds no complete test section.
    """
    text = _read(path).decode("utf-8", errors="replace")
    outputs: dict[str, str] = {}
    for section in _LOG_SECTION.finditer(text):
        name = section["name"]
        outputs[name] = outputs.get(name, "") + section["body"]
    if not outputs:
        raise InputError(f"invalid test log {path}: it holds no complete test section")
    return outputs


# -- Skips ---------------------------------------------------------------------------------------


@dataclass(frozen=True)
class Skip:
    """One reason why a test, or a case of it, was skipped."""

    test: str
    message: str


def _gtest_messages(output: str) -> list[str]:
    """The messages of GTEST_SKIP(): the lines between "file:line: Skipped" and the result."""
    lines = output.split("\n")
    if not any(line.startswith(_GTEST_SKIPPED) for line in lines):
        return []
    messages: list[str] = []
    for start, line in enumerate(lines):
        if not _GTEST_SKIP_START.fullmatch(line):
            continue
        message: list[str] = []
        for following in lines[start + 1 :]:
            if following.startswith("["):
                break
            message.append(following.strip())
        messages.append(" ".join(filter(None, message)) or _NO_MESSAGE)
    return messages or [_NO_MESSAGE]


def _pytest_messages(output: str) -> list[str]:
    """The skips of the ``-ra`` summary of pytest, checked against its total."""
    found = list(_PYTEST_SKIP.finditer(output))
    messages = [match["message"].strip() or _NO_MESSAGE for match in found]
    listed = sum(int(match["count"]) for match in found)
    total = sum(int(match["count"]) for match in _PYTEST_TOTAL.finditer(output))
    if total > listed:
        messages.append(f"unlisted pytest skips: {total} skipped, {listed} in the summary")
    return messages


def find_skips(test: str, output: str) -> list[Skip]:
    """Find the skips that the output of a test reports.

    Args:
        test: The ctest name.
        output: What the test printed.

    Returns:
        One entry for each skip reported by GoogleTest, pytest or an install test.
    """
    output = _ANSI_ESCAPE.sub("", output)
    messages = _gtest_messages(output) + _pytest_messages(output)
    messages += [match["message"].strip() or _NO_MESSAGE for match in _SOLID_SKIP.finditer(output)]
    return [Skip(test, message) for message in messages]


# -- Decisions -----------------------------------------------------------------------------------


class Outcome(Enum):
    """What happened to a registered test. The values are the columns of the summary."""

    PASSED = "Passed"
    FAILED = "Failed"
    SKIPPED_ALLOWED = "Skipped (allowed)"
    SKIPPED_REFUSED = "Skipped (not allowed)"
    NO_RESULT = "No result"


@dataclass
class Report:
    """The result of the gate.

    Attributes:
        profile: The profile that was checked.
        outcomes: The outcome of each registered test.
        problems: Why the gate fails; empty when it passes.
        allowed: The accepted skips, each with the entry that accepts it.
    """

    profile: ProfileName
    outcomes: dict[str, Outcome] = field(default_factory=dict)
    problems: list[str] = field(default_factory=list)
    allowed: list[tuple[Skip, AllowedSkip]] = field(default_factory=list)

    @property
    def passed(self) -> bool:
        """Whether the gate passes."""
        return not self.problems


def _check_registration(expected: ProfilePolicy, registered: Sequence[str]) -> list[str]:
    names = set(registered)
    problems = [
        f"{name}: required test is not registered (missing tool or failed configure probe?)"
        for name in expected.required
        if name not in names
    ]
    for prefix, minimum in expected.min_count.items():
        count = sum(name.startswith(prefix) for name in registered)
        if count < minimum:
            problems.append(f"{prefix}*: {count} tests registered, at least {minimum} expected")
    return problems


class _Gate:
    """Applies the skip rules of one profile and remembers which entries were used."""

    def __init__(self, policy: Policy, profile: ProfileName) -> None:
        self.never_skip = policy.never_skip
        self.rules = [rule for rule in policy.allowed_skips if profile in rule.profiles]
        self.used: set[AllowedSkip] = set()
        self.report = Report(profile)

    def accepts(self, skip: Skip) -> bool:
        """Judge one skip, and record it as accepted or as a problem."""
        for never in self.never_skip:
            if never.test.fullmatch(skip.test):
                self.report.problems.append(
                    f"{skip.test}: skipped ({skip.message}), and it may never be skipped: "
                    f"{never.reason}"
                )
                return False
        matching = [rule for rule in self.rules if rule.covers(skip)]
        if not matching:
            self.report.problems.append(f"{skip.test}: skip not in the allowlist: {skip.message}")
            return False
        self.used.update(matching)
        self.report.allowed.append((skip, matching[0]))
        return True

    def assess(self, name: str, case: JUnitCase | None, output: str | None) -> Outcome:
        """Decide the outcome of one test, and record its problems."""
        if case is None:
            self.report.problems.append(f"{name}: registered but has no result in the JUnit file")
            return Outcome.NO_RESULT
        skips = find_skips(name, output or "")
        if case.is_skip and not skips:
            skips = [Skip(name, "Disabled" if case.status == "disabled" else case.message)]
        # Every skip is judged, also after one is refused: all of them are reported.
        accepted = [self.accepts(skip) for skip in skips]
        if case.failure is not None:
            self.report.problems.append(f"{name}: {case.failure}")
            return Outcome.FAILED
        if output is None and not case.is_skip:
            self.report.problems.append(
                f"{name}: no output in LastTest.log, so a hidden skip cannot be ruled out"
            )
            return Outcome.NO_RESULT
        if not skips:
            return Outcome.PASSED
        return Outcome.SKIPPED_ALLOWED if all(accepted) else Outcome.SKIPPED_REFUSED

    def check_stale(self) -> None:
        """Report the entries of the allowlist that matched nothing."""
        self.report.problems.extend(
            f"{rule.test.pattern}: stale allowlist entry, no skip matches "
            f"'{rule.match.pattern}': remove it"
            for rule in self.rules
            if not rule.optional and rule not in self.used
        )


def evaluate(
    policy: Policy,
    profile: ProfileName,
    registered: Sequence[str],
    results: dict[str, JUnitCase],
    outputs: dict[str, str],
) -> Report:
    """Check one ctest run against the policy.

    Args:
        policy: The policy.
        profile: The profile of the build.
        registered: Names of the registered tests.
        results: JUnit results by test name.
        outputs: Output of each test by name, from ``LastTest.log``.

    Returns:
        The report of the gate.

    Raises:
        InputError: The policy does not define the profile.
    """
    expected = policy.profiles.get(profile)
    if expected is None:
        raise InputError(f"the policy does not define the profile '{profile}'")
    gate = _Gate(policy, profile)
    gate.report.problems.extend(_check_registration(expected, registered))
    for name in registered:
        gate.report.outcomes[name] = gate.assess(name, results.get(name), outputs.get(name))
    gate.report.problems.extend(
        f"{name}: has a result but is not in the test listing (different ctest filters?)"
        for name in sorted(results.keys() - set(registered))
    )
    gate.check_stale()
    return gate.report


# -- Summary -------------------------------------------------------------------------------------


def _code(text: str) -> str:
    """Text printed by a test, as an inline code span that fits in a Markdown table cell."""
    flat = " ".join(text.split()).replace("`", "'").replace("|", "\\|")
    if len(flat) > _CELL_LIMIT:
        flat = flat[:_CELL_LIMIT] + "..."
    return f"`{flat}`"


def _group(name: str) -> str:
    return name.split(".", 1)[0] + "."


def _table(report: Report, expected: ProfilePolicy) -> list[str]:
    columns = ["Prefix", "Registered", "Minimum", *(outcome.value for outcome in Outcome)]
    lines = [f"| {' | '.join(columns)} |", "|---" + "|---:" * (len(columns) - 1) + "|"]
    counts = Counter((_group(name), outcome) for name, outcome in report.outcomes.items())
    registered = Counter(_group(name) for name in report.outcomes)
    for group in sorted(registered.keys() | expected.min_count.keys()):
        total = sum(name.startswith(group) for name in report.outcomes)
        cells = [f"`{group}`", str(total), str(expected.min_count.get(group, ""))]
        cells += [str(counts[group, outcome]) for outcome in Outcome]
        lines.append(f"| {' | '.join(cells)} |")
    totals = Counter(report.outcomes.values())
    cells = ["**Total**", str(len(report.outcomes)), ""]
    cells += [str(totals[outcome]) for outcome in Outcome]
    lines.append(f"| {' | '.join(cells)} |")
    return lines


def render_summary(report: Report, expected: ProfilePolicy) -> str:
    """Format a report as Markdown."""
    verdict = "passed" if report.passed else "FAILED"
    lines = [f"## Test gate `{report.profile}`: {verdict}", "", *_table(report, expected)]
    if report.problems:
        lines += ["", f"### Problems ({len(report.problems)})", ""]
        lines += [f"- {_code(problem)}" for problem in report.problems]
    if report.allowed:
        lines += ["", f"### Allowed skips ({len(report.allowed)})", ""]
        lines += ["| Test | Skip message | Why it is allowed |", "|---|---|---|"]
        lines += [
            f"| {_code(skip.test)} | {_code(skip.message)} | {_code(rule.reason)} |"
            for skip, rule in report.allowed
        ]
    return "\n".join(lines) + "\n"


def _write_summary(path: Path, summary: str) -> None:
    try:
        path.write_text(summary, encoding="utf-8")
    except OSError as error:
        raise InputError(f"cannot write the summary {path}: {error.strerror}") from error
    step_summary = os.environ.get("GITHUB_STEP_SUMMARY")
    if not step_summary:
        return
    try:
        with Path(step_summary).open("a", encoding="utf-8") as stream:
            stream.write(summary)
    except OSError as error:
        logger.warning("cannot append to GITHUB_STEP_SUMMARY: %s", error)


# -- Command line --------------------------------------------------------------------------------


def _parse_arguments(argv: Sequence[str] | None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Fail on unregistered or skipped tests.")
    parser.add_argument("--profile", required=True, choices=get_args(ProfileName))
    parser.add_argument("--policy", required=True, type=Path, help="test-policy.toml")
    parser.add_argument(
        "--tests-json", required=True, type=Path, help="ctest --show-only=json-v1 output"
    )
    parser.add_argument("--junit", required=True, type=Path, help="ctest --output-junit file")
    parser.add_argument("--log", required=True, type=Path, help="Testing/Temporary/LastTest.log")
    parser.add_argument("--summary", required=True, type=Path, help="Markdown file to write")
    return parser.parse_args(argv)


def main(argv: Sequence[str] | None = None) -> int:
    """Run the gate from the command line.

    Args:
        argv: Arguments without the program name; ``sys.argv`` when None.

    Returns:
        The exit status: 0 passed, 1 failed, 2 unusable input. Bad usage exits with 2.
    """
    logging.basicConfig(format="%(levelname)s: %(message)s", level=logging.INFO)
    arguments = _parse_arguments(argv)
    profile: ProfileName = arguments.profile
    try:
        policy = load_policy(arguments.policy)
        report = evaluate(
            policy,
            profile,
            load_listing(arguments.tests_json),
            load_junit(arguments.junit),
            load_log(arguments.log),
        )
        _write_summary(arguments.summary, render_summary(report, policy.profiles[profile]))
    except InputError as error:
        logger.error("%s", error)
        return EXIT_BAD_INPUT
    for problem in report.problems:
        logger.error("%s", " ".join(problem.split()))
    if not report.passed:
        logger.error("test gate '%s' failed: %d problem(s)", profile, len(report.problems))
        return EXIT_FAILED
    logger.info(
        "test gate '%s' passed: %d tests, %d allowed skip(s)",
        profile,
        len(report.outcomes),
        len(report.allowed),
    )
    return EXIT_PASSED


if __name__ == "__main__":
    sys.exit(main())
