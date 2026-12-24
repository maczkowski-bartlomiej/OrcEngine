"""The backlog: one file per open issue in agents/backlog/, moved to the archive when it is settled."""

import argparse
import re
from pathlib import Path

from ailib import core
from ailib.core import Fail
from ailib.session import ARCHIVE, read_lines

BACKLOG = "agents/backlog"
BACKLOG_ARCHIVE = f"{ARCHIVE}/backlog"
FIELDS = ("Type", "Modules", "Found")

_ISSUE_FILE = re.compile(r"(design|bug|idea)-.+\.md")
_FIELD = re.compile(rf"({'|'.join(FIELDS)}):\s*(\S.*?)\s*")
# A path in backticks has a slash, but not at the start: `/orders` is a route and `Orders.sort` a symbol.
_PLACE = re.compile(r"`([^`/\s*<>{}][^`\s*<>{}]*/[^`\s*<>{}]*)`")


def add_commands(subparsers: argparse._SubParsersAction) -> None:
    parser = subparsers.add_parser("backlog", help="list the open issues, or archive one with: backlog done <file>")
    parser.set_defaults(handler=_backlog, label="BACKLOG")
    actions = parser.add_subparsers(metavar="done")
    done = actions.add_parser("done", help="move a settled issue to the archive, without a commit")
    done.add_argument("file", help=f"the file name, or its path in {BACKLOG}/")
    done.set_defaults(handler=_done)


def _backlog(args: argparse.Namespace, root: Path) -> str:
    folder = root / BACKLOG
    names = sorted(path.name for path in folder.iterdir()) if folder.is_dir() else []
    issues = [name for name in names if _ISSUE_FILE.fullmatch(name)]
    for name in issues:
        _print_issue(root, folder / name)
    for name in names:
        if name not in issues and name != "README.md":
            print(f"warning: {name} is not named <type>-<slug>.md with type design, bug or idea")
    if not issues:
        return "no issues"
    return f"{len(issues)} {'issue' if len(issues) == 1 else 'issues'}"


def _print_issue(root: Path, path: Path) -> None:
    title = "?"
    fields: dict[str, str] = {}
    places: list[str] = []
    section = ""
    for line in read_lines(path):
        if match := re.fullmatch(r"##\s+(.+?)\s*", line):
            section = match[1]
        elif section == "Where":
            places += _PLACE.findall(line)
        elif not section and (match := re.fullmatch(r"#\s+(.+?)\s*", line)):
            title = match[1]
        elif not section and (match := _FIELD.fullmatch(line)):
            fields[match[1]] = match[2]

    date = fields.get("Found", "?").partition(",")[0]
    print(f"{path.name.partition('-')[0]} | {title} | {fields.get('Modules', '?')} | {date} | {path.name}")
    for field in FIELDS:
        if field not in fields:
            print(f"  warning: no {field}: line")
    for place in dict.fromkeys(places):
        if not (root / place).exists():
            print(f"  warning: {place} under Where does not exist")


def _done(args: argparse.Namespace, root: Path) -> str:
    target = archive_issue(root, resolve_issue(root, args.file))
    return f"moved to {target.relative_to(root).as_posix()}, not committed"


def resolve_issue(root: Path, name: str) -> Path:
    """The issue with this file name or path, or Fail when the backlog does not have it."""
    folder = root / BACKLOG
    given = Path(name)
    path = folder / name if given.name == name else root / given
    # Compared with the names in the folder: Windows would also find a name in other letter case.
    names = [entry.name for entry in folder.iterdir()] if folder.is_dir() else []
    if path.parent.resolve() != folder.resolve() or path.name not in names or not _ISSUE_FILE.fullmatch(path.name):
        raise Fail(f"no issue {name} in {BACKLOG}/")
    return folder / path.name


def archive_issue(root: Path, path: Path) -> Path:
    """Moves the issue to the archive and stages the move; returns the new path."""
    source = f"{BACKLOG}/{path.name}"
    target = f"{BACKLOG_ARCHIVE}/{path.name}"
    if (root / target).exists():
        raise Fail(f"{target} already exists")
    (root / target).parent.mkdir(parents=True, exist_ok=True)
    if core.git(root, "ls-files", "--", f":(literal){source}"):
        core.git(root, "mv", "--", source, target)
    else:
        (root / source).rename(root / target)
        core.git(root, "add", "--", f":(literal){target}")
    return root / target
