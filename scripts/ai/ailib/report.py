"""Reads an implementer's report: whether it allows a commit, and its open questions."""

import re
from pathlib import Path

from ailib.session import Session, task_number

_LIST_MARKER = re.compile(r"^[-*]\s+")
# From the command on: the first exit code must be 0, a later one can be of a rerun or another command.
_FIRST_EXIT_ZERO = re.compile(r"\b((?!\bexit).)*\bexit\s+(code\s+)?0\b", re.IGNORECASE)
_HEADING = re.compile(r"^#{1,6}\s")
_OPEN_QUESTIONS = re.compile(r"^#{1,6}\s+open questions\s*:?\s*$", re.IGNORECASE)
_NONE = re.compile(r"\s*([-*]\s+)?none\.?", re.IGNORECASE)


def newest_report(session: Session, nn: str) -> Path | None:
    """The report with the highest attempt number: 10 is newer than 9."""
    name = re.compile(rf"{re.escape(task_number(nn))}-report-(\d+)\.md")
    found = [
        (int(match[1]), path)
        for path in (session.folder / "tasks").glob("*.md")
        if (match := name.fullmatch(path.name))
    ]
    return max(found)[1] if found else None


def refusal(text: str, product_changed: bool) -> str | None:
    """Why the report does not allow a commit; None when it does. Only its first two lines with text count."""
    lines = [_LIST_MARKER.sub("", line.strip()) for line in text.splitlines() if line.strip()]
    first, second = (lines + ["", ""])[:2]
    if re.fullmatch(r"status:\s*stopped", first, re.IGNORECASE):
        return "the report says 'Status: stopped'; only a task with 'Status: done' is committed"
    if not re.fullmatch(r"status:\s*done", first, re.IGNORECASE):
        return f"line 1 must be 'Status: done'; it is '{first}'"

    if _passed("verify", second) or (not product_changed and _passed("check", second)):
        return None
    if product_changed:
        return f"product files changed, so line 2 must be 'verify: exit 0'; it is '{second}'"
    return f"line 2 must be 'verify: exit 0' or, as no product file changed, 'check: exit 0'; it is '{second}'"


def _passed(command: str, line: str) -> bool:
    return line.lower().startswith(command) and _FIRST_EXIT_ZERO.match(line, len(command)) is not None


def open_questions(text: str) -> list[str] | None:
    """The lines with text under "Open questions", up to the next heading; empty when they only say
    "None.", and None without the section."""
    found: list[str] | None = None
    for line in text.splitlines():
        if _HEADING.match(line):
            if found is not None:
                break
            if _OPEN_QUESTIONS.match(line):
                found = []
        elif found is not None and line.strip():
            found.append(line.rstrip())
    if found and len(found) == 1 and _NONE.fullmatch(found[0]):
        return []
    return found
