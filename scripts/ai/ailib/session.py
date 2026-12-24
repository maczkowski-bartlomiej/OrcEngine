"""The only reader and writer of the session files in agents/sessions/<slug>/."""

import re
from collections.abc import Sequence
from dataclasses import dataclass
from pathlib import Path

from ailib import core
from ailib.core import Fail

SESSIONS = "agents/sessions"
ARCHIVE = "agents/archive"

_BASE = re.compile(r"^\s*Base:\s*`?([^`\s]+)`?\s*$")
_BACKLOG = re.compile(r"^\s*(?:[-*]\s+)?Backlog:\s*`?([^`\s]+)`?\s*$")
_TASK_FILE = re.compile(r"(\d+)-.+\.md")
_NOT_A_TASK = re.compile(r"\d+-(report|review)-\d+\.md")
_TITLE = re.compile(r"^#\s*\d+\s*·\s*(.+?)\s*$")
_FIELD = re.compile(r"^\s*(Effort|Blocked by):\s*(.+?)\s*$")

_DASH = "[-–]"
_RANGE = rf"\d+(?:\s*{_DASH}\s*\d+)?"
# - `path` lines a-b, c and d-e (edit): ...   The lines and the mark can be left out.
_READ_FIRST = re.compile(
    r"^\s*[-*]\s+`(?P<path>[^`]+)`"
    rf"(?:\s+lines?\s+(?P<ranges>{_RANGE}(?:\s*(?:,|and)\s*{_RANGE})*))?"
    r"(?:\s*\((?P<mode>edit|read)\))?"
)


@dataclass(frozen=True)
class Row:
    task: str
    title: str
    status: str
    attempts: str
    line: str  # as written in the file


@dataclass(frozen=True)
class Header:
    """The first lines of a task file; "?" for a missing part."""

    title: str = "?"
    effort: str = "?"
    blocked_by: str = "?"


@dataclass(frozen=True)
class ReadFirst:
    path: str
    mode: str  # "read" or "edit"
    ranges: tuple[tuple[int, int], ...]


def task_number(text: str) -> str:
    """3 becomes 03; a text that is not a number stays as it is."""
    return f"{int(text):02}" if re.fullmatch(r"\d+", text) else text


def read_lines(path: Path) -> list[str]:
    """The lines as an editor numbers them; splitlines() would also split at a form feed, for example."""
    lines = core.read_text(path).split("\n")
    return lines if lines[-1] else lines[:-1]


class Session:
    def __init__(self, root: Path, slug: str) -> None:
        self.slug = slug
        self.name = f"{SESSIONS}/{slug}"
        self.folder = root / self.name
        self.archive_name = f"{ARCHIVE}/{slug}"
        self.archive = root / self.archive_name

    @classmethod
    def open(cls, root: Path, slug: str) -> "Session":
        """The session, or Fail when its folder does not exist."""
        session = cls(root, slug)
        if not session.folder.is_dir():
            raise Fail(f"{session.name} does not exist")
        return session

    def base(self, default: str) -> str:
        """The branch the session merges into, also for an archived session."""
        return next(iter(self._decisions(_BASE)), default)

    def settled_issues(self) -> list[str]:
        """The `Backlog:` lines of decisions.md: file names or paths, as written."""
        return self._decisions(_BACKLOG)

    def pull_request(self) -> tuple[str, str]:
        """Title and body from pr.md, also for an archived session."""
        path = self._find("pr.md")
        if path is None:
            raise Fail(f"{self.name}/pr.md does not exist")
        first, _, rest = core.read_text(path).partition("\n")
        title, body = re.sub(r"^#+(\s+|$)", "", first.strip()), rest.strip()
        if not title or not body:
            raise Fail(f"{self.name}/pr.md needs the title on line 1 and the body below it")
        return title, body

    def _decisions(self, pattern: re.Pattern[str]) -> list[str]:
        path = self._find("decisions.md")
        return [match[1] for match in map(pattern.match, read_lines(path)) if match] if path else []

    def _find(self, name: str) -> Path | None:
        """The file in the session's folder, or in its archive."""
        return next((path for path in (self.folder / name, self.archive / name) if path.is_file()), None)

    def progress(self) -> "Progress":
        return Progress(self.folder / "progress.md", f"{self.name}/progress.md")

    def task_files(self) -> list[Path]:
        """Every task file in the order of the numbers, without reports and reviews."""
        found = [
            (int(match[1]), path.name, path)
            for path in (self.folder / "tasks").glob("*.md")
            if (match := _TASK_FILE.fullmatch(path.name)) and not _NOT_A_TASK.fullmatch(path.name)
        ]
        return [path for _, _, path in sorted(found)]

    def task_file(self, nn: str) -> Path:
        task = task_number(nn)
        found = [path for path in self.task_files() if file_number(path) == task]
        if not found:
            raise Fail(f"no task file {self.name}/tasks/{task}-*.md")
        if len(found) > 1:
            raise Fail(f"more than one task file for {task}: {', '.join(path.name for path in found)}")
        return found[0]

    def task_name(self, path: Path) -> str:
        """The path of a task file from the project's root, for output."""
        return f"{self.name}/tasks/{path.name}"


def file_number(path: Path) -> str:
    return task_number(path.name.partition("-")[0])


class Progress:
    """progress.md. A change is written at once and leaves every other line as it was."""

    def __init__(self, path: Path, name: str) -> None:
        self.name = name
        self.exists = path.is_file()
        self._path = path
        self._lines = core.read_text(path).split("\n") if self.exists else []

    @property
    def rows(self) -> list[Row]:
        return [row for row in map(_row, self._lines) if row]

    def row(self, task: str) -> Row | None:
        return next((row for row in self.rows if row.task == task_number(task)), None)

    def set_status(self, task: str, status: str) -> None:
        row = self.row(task)
        if row is None:
            raise Fail(f"task {task_number(task)} has no row in {self.name}")
        self._replace(row, status, None)

    def start(self, task: str, title: str) -> int:
        """Marks the task as in progress and returns the number of this attempt."""
        row = self.row(task)
        if row is None:
            self._add(task_number(task), title)
            return 1
        attempt = int(row.attempts) + 1 if re.fullmatch(r"\d+", row.attempts) else 1
        self._replace(row, "in progress", attempt)
        return attempt

    def _replace(self, row: Row, status: str, attempts: int | None) -> None:
        cells = row.line.split("|")
        end = _end(cells)
        cells[end - 2] = f" {status} "
        if attempts is not None:
            cells[end - 1] = f" {attempts} "
        self._lines[self._lines.index(row.line)] = "|".join(cells)
        self._write()

    def _add(self, task: str, title: str) -> None:
        escaped = title.replace(r"\|", "|").replace("|", r"\|")
        table = [number for number, line in enumerate(self._lines) if line.startswith("|")]
        # Without a table: at the end, before the empty text after the last line break.
        place = table[-1] + 1 if table else len(self._lines) - (self._lines[-1] == "")
        self._lines.insert(place, f"| {task} | {escaped} | in progress | 1 |")
        self._write()

    def _write(self) -> None:
        core.write_text(self._path, "\n".join(self._lines))


def _end(cells: Sequence[str]) -> int:
    """The index after the Attempts cell: the text after the closing | is not a cell."""
    return len(cells) if cells[-1].strip() else len(cells) - 1


def _row(line: str) -> Row | None:
    cells = line.split("|")  # cells[0] is the text before the first |
    end = _end(cells)
    if cells[0] or end < 5 or not re.fullmatch(r"\s*\d+\s*", cells[1]):
        return None
    title = "|".join(cells[2 : end - 2]).replace(r"\|", "|").strip()
    return Row(task_number(cells[1].strip()), title, cells[end - 2].strip(), cells[end - 1].strip(), line)


def task_header(path: Path) -> Header:
    lines = read_lines(path)[:3]
    found = {}
    if lines and (match := _TITLE.match(lines[0])):
        found["title"] = match[1]
    if len(lines) == 3:
        for field in lines[2].split("·"):
            if match := _FIELD.match(field):
                found["effort" if match[1] == "Effort" else "blocked_by"] = match[2]
    return Header(**found)


def read_first(text: str) -> list[ReadFirst]:
    """The bullets of "## Read first" that name lines or are marked (edit)."""
    entries = []
    inside = False
    for line in text.split("\n"):
        if re.match(r"##\s", line):
            inside = re.fullmatch(r"##\s+Read first\s*", line) is not None
        elif inside and (match := _READ_FIRST.match(line)):
            mode = match["mode"] or "read"
            ranges = tuple(map(_range, re.findall(_RANGE, match["ranges"] or "")))
            if ranges or mode == "edit":
                entries.append(ReadFirst(match["path"].strip(), mode, ranges))
    return entries


def _range(text: str) -> tuple[int, int]:
    numbers = [max(1, int(number)) for number in re.findall(r"\d+", text)]
    return min(numbers), max(numbers)
