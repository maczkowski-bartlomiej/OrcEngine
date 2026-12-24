"""Runs the project's own commands: the [[check]], [[build]], [[test]] and [[smoke]] steps."""

import argparse
import re
import shlex
import time
from collections.abc import Callable, Sequence
from pathlib import Path

from ailib import core
from ailib.config import CONFIG_FILE, Config, Step, load_config
from ailib.core import Fail
from ailib.docs import check_docs
from ailib.sync import check_prompts

MAX_LINES = 30
_HELP = {
    "check": "run every [[check]] step and list the failed ones",
    "build": "run the [[build]] steps, stop at the first failure",
    "test": "run every [[test]] step and list the failed ones",
    "smoke": "run the [[smoke]] steps, stop at the first failure",
}
_RUN_ALL = ("check", "test")
_WITH_FILTER = ("check", "test")

# Run by `check` before the steps: name to a function that returns one line per finding.
BUILT_IN_CHECKS: dict[str, Callable[[Path, Config], list[str]]] = {
    # Without the size: a card may grow during a session, `finish` and CI check it.
    "docs": lambda root, config: check_docs(root, config, size=False),
    "prompts": check_prompts,
}


def add_commands(subparsers: argparse._SubParsersAction) -> None:
    for kind, text in _HELP.items():
        parser = subparsers.add_parser(kind, help=text)
        parser.set_defaults(handler=_run_kind, label=kind.upper(), filter=[])
        if kind in _WITH_FILTER:
            _add_filter(parser)
    parser = subparsers.add_parser("verify", help="check, build and test; stop at the first that fails")
    parser.set_defaults(handler=_verify, label="VERIFY")
    _add_filter(parser)


def _add_filter(parser: argparse.ArgumentParser) -> None:
    parser.add_argument(
        "--filter",
        action="append",
        default=[],
        metavar="[STEP=]EXPR",
        help="run only the matching tests of a step; can be repeated",
    )


def _run_kind(args: argparse.Namespace, root: Path) -> str:
    return run_steps(args.command, root, args.filter)


def _verify(args: argparse.Namespace, root: Path) -> str:
    return verify(root, args.filter)


def verify(root: Path, filters: Sequence[str] = ()) -> str:
    """Check, build and test. The filters are for the tests only."""
    start = time.monotonic()
    for kind in ("check", "build", "test"):
        try:
            message = run_steps(kind, root, filters if kind == "test" else ())
        except Fail as failure:
            for line in failure.details:
                print(line)
            core.print_status(kind.upper(), failure.message, ok=False)
            raise Fail(f"{kind} failed ({_seconds(start)})") from None
        core.print_status(kind.upper(), message)
    return f"check, build and test passed ({_seconds(start)})"


def run_steps(kind: str, root: Path, filters: Sequence[str] = ()) -> str:
    """Runs the steps of one kind. Returns the OK message or raises Fail with the trimmed output."""
    start = time.monotonic()
    config = load_config(root)
    steps = config.steps[kind]
    if kind == "test" and not steps:
        raise Fail(f"no [[test]] step in {CONFIG_FILE}; run /setup-workflow")
    expressions = _expressions(kind, steps, filters)
    log = _Log(root, kind)
    failed: list[str] = []
    details: list[str] = []

    def record(name: str, lines: list[str]) -> None:
        if lines:
            failed.append(name)
            details.extend([f"--- {kind}: {name} failed ---", *lines])

    def fail_if_any() -> None:
        if failed:
            raise Fail(f"failed: {', '.join(failed)} ({_seconds(start)}). Full output: {log.name}", details)

    if kind == "check":
        for name, find in BUILT_IN_CHECKS.items():
            findings = find(root, config)
            log.add(name, "\n".join(findings))
            record(name, _first_lines(findings, log))

    if not steps:
        fail_if_any()
        return "no steps configured"

    for install in config.installs:
        if not (root / install.missing).exists():
            record(f"install ({install.run})", _run_logged(install.run, install.folder, root, log))
            fail_if_any()

    passed = 0
    for step in steps:
        if filters and step.filter is not None and step.name not in expressions:
            print(f"{kind}: {step.name} skipped, no filter names it", flush=True)
            continue
        lines = _run_step(step, expressions.get(step.name), root, log)
        record(step.name, lines)
        passed += not lines
        if kind not in _RUN_ALL:
            fail_if_any()
    fail_if_any()
    return f"{passed} {'step' if passed == 1 else 'steps'} passed ({_seconds(start)})"


def _expressions(kind: str, steps: Sequence[Step], filters: Sequence[str]) -> dict[str, str]:
    """The filter expression of each step that a filter names."""
    names = [step.name for step in steps]
    filterable = [step.name for step in steps if step.filter is not None]
    listed = ", ".join(filterable) or "none"
    found: dict[str, str] = {}
    for text in filters:
        name, equals, expression = text.partition("=")
        if not equals or name not in names:  # a bare expression, which may hold = itself
            if not filterable:
                raise Fail(f'--filter "{text}" cannot be used: no [[{kind}]] step has a filter')
            if len(filterable) != 1:
                raise Fail(f'--filter "{text}" needs a step: --filter <step>=<expr>. [[{kind}]] steps with a filter: {listed}')
            name, expression = filterable[0], text
        if name not in filterable:
            raise Fail(f"[[{kind}]] {name} has no filter key. [[{kind}]] steps with a filter: {listed}")
        if not expression.strip():
            raise Fail(f"the filter for {name} is empty")
        if name in found:
            raise Fail(f"two filters for {name}; give each step one")
        found[name] = expression
    return found


def _run_step(step: Step, expression: str | None, root: Path, log: "_Log") -> list[str]:
    return _run_logged(step.run, step.folder, root, log, step, expression)


def _run_logged(
    command: str, folder: str, root: Path, log: "_Log", step: Step | None = None, expression: str | None = None
) -> list[str]:
    """Runs one command and logs its output. Returns the lines to print; none when it passed."""
    title = step.name if step else f"install ({command})"
    try:
        argv = _split(command)
        if step and step.filter is not None and expression is not None:
            # Replaced after the split, so an expression with spaces stays one argument.
            argv += [part.replace("{filter}", expression) for part in _split(step.filter)]
        if not (root / folder).is_dir():
            raise Fail(f"the folder {folder} does not exist")
        done = core.run(argv, root / folder)
    except Fail as failure:
        lines = [failure.message, *failure.details]
        log.add(title, "\n".join(lines))
        return lines

    log.add(f"{title} (exit {done.code})", done.text)
    lines = [line.rstrip() for line in done.text.splitlines() if line.strip()]
    if step and step.notes:
        for line in _first_lines(_matching(step.notes, lines), log):
            print(line, flush=True)
    if step and step.no_tests and expression is not None and re.search(step.no_tests, done.text, re.MULTILINE):
        return [f'no tests matched the filter "{expression}"']
    if done.code == 0:
        return []
    if step and step.errors:
        matching = _matching(step.errors, lines)
        if matching:
            return _first_lines(matching, log)
    return lines[-MAX_LINES:] or [f"no output, exit {done.code}"]


def _matching(pattern: str, lines: list[str]) -> list[str]:
    """The lines that match, each once."""
    return list(dict.fromkeys(line for line in lines if re.search(pattern, line)))


def _split(command: str) -> list[str]:
    try:
        return shlex.split(command)
    except ValueError as error:
        raise Fail(f"cannot split the command {command}: {error}") from None


def _first_lines(lines: list[str], log: "_Log") -> list[str]:
    more = len(lines) - MAX_LINES
    return lines[:MAX_LINES] + ([f"({more} more in {log.name})"] if more > 0 else [])


def _seconds(start: float) -> str:
    return f"{time.monotonic() - start:.1f} s"


class _Log:
    """The full output of one run; the file is replaced when a run starts."""

    def __init__(self, root: Path, kind: str) -> None:
        self.name = f"agents/scratch/logs/{kind}.log"
        self._path = root / self.name
        self._text = ""
        core.write_text(self._path, "")

    def add(self, title: str, text: str) -> None:
        self._text += f"--- {title} ---\n{text.rstrip()}\n"
        core.write_text(self._path, self._text)
