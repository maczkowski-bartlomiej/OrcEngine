"""Checks that AGENTS.md and the module cards stay small and name only files and folders that exist."""

import argparse
import re
from collections.abc import Iterable
from pathlib import Path
from posixpath import dirname, join, normpath, splitext
from urllib.parse import unquote

from ailib import core
from ailib.config import Config, load_config
from ailib.core import Fail

CARDS = "agents/docs"
# They can be empty or ignored by Git, and still belong to the workflow.
SCRATCH = "agents/scratch"  # everything in it counts as existing: its files come and go
WORKFLOW_FOLDERS = ("agents/sessions", "agents/archive", SCRATCH, "agents/retros", "agents/backlog")

_FENCE = re.compile(r"\s*(`{3,}|~{3,})([^`]*)")
_CODE = re.compile(r"(?<!`)`([^`]+)`(?!`)")
_LINK = re.compile(r'\[[^\]]*\]\(\s*([^)\s]+)(?:\s+"[^"]*")?\s*\)')
_NO_FILE_LINK = re.compile(r"https?:|mailto:|#", re.IGNORECASE)
_NO_PATH = re.compile(r"/|.*(?:[{*<\s]|://)")
_ALLOW = re.compile(r"<!--\s*docs-allow\b(.*?)-->")


def add_commands(subparsers: argparse._SubParsersAction) -> None:
    parser = subparsers.add_parser("docs", help=f"check the links and the size of AGENTS.md and {CARDS}/*.md")
    parser.set_defaults(handler=_docs, label="DOCS")
    only = parser.add_mutually_exclusive_group()
    only.add_argument("--links-only", action="store_true", help="do not check the size")
    only.add_argument("--size-only", action="store_true", help="check only the size")


def _docs(args: argparse.Namespace, root: Path) -> str:
    findings = check_docs(root, load_config(root), links=not args.size_only, size=not args.links_only)
    if findings:
        raise Fail(f"{len(findings)} {'finding' if len(findings) == 1 else 'findings'}", findings)
    return "no findings"


def check_docs(root: Path, config: Config, links: bool = True, size: bool = True) -> list[str]:
    """One line `path:line message` per finding."""
    paths = [path for path in (root / "AGENTS.md", *sorted((root / CARDS).glob("*.md"))) if path.is_file()]
    # Without a document there is nothing to look up, so Git is not needed.
    known = _KnownPaths(root, config.docs_roots) if links and paths else None
    findings: list[str] = []
    for path in paths:
        name, text = path.relative_to(root).as_posix(), core.read_text(path)
        found: list[tuple[int, str]] = []
        length = len(text.encode("utf-8"))
        if size and length > config.docs_max_bytes:
            found.append((1, f"{length} bytes, limit {config.docs_max_bytes}"))
        if known:
            found += _check_links(dirname(name), text, known)
        findings += [f"{name}:{line} {message}" for line, message in sorted(found, key=lambda item: item[0])]
    return findings


class _KnownPaths:
    """The files Git tracks or would track, and their folders. A path only on disk and ignored is not known."""

    def __init__(self, root: Path, roots: Iterable[str]) -> None:
        listed = core.git(root, "ls-files", "-z", "-co", "--exclude-standard").split("\0")
        deleted = core.git(root, "ls-files", "-z", "--deleted").split("\0")
        files = set(listed) - set(deleted) - {""}
        self._roots = tuple(roots)
        self._names = {file.rpartition("/")[2] for file in files}
        self._extensions = {splitext(name)[1] for name in self._names} - {""}
        self._paths = {".", *files, *WORKFLOW_FOLDERS}
        for file in files:
            while file := dirname(file):
                self._paths.add(file)

    def has_link(self, folder: str, target: str) -> bool:
        path = normpath(join(folder, target))
        return path in self._paths or path.startswith(f"{SCRATCH}/")

    def has_path(self, path: str) -> bool:
        return any(self.has_link(root, path) for root in self._roots)

    def misses_name(self, name: str) -> bool:
        """A name with an extension that no file here has is no file name: `Orders.sort`."""
        return splitext(name)[1] in self._extensions and name not in self._names


def _check_links(folder: str, text: str, known: _KnownPaths) -> list[tuple[int, str]]:
    raw: list[tuple[int, str]] = []
    allows: dict[int, int] = {}  # the line a comment covers, to the line it is on
    found: list[tuple[int, str]] = []
    for number, line in _lines_outside_fences(text):
        prose = _CODE.sub("", line)  # a link or a comment in backticks is an example
        for target in _LINK.findall(prose):
            if not _NO_FILE_LINK.match(target) and not known.has_link(folder, unquote(target.partition("#")[0])):
                raw.append((number, f'link target "{target}" does not exist'))
        for token in _CODE.findall(line):
            if _NO_PATH.match(token):
                continue
            path = token.removeprefix("./")
            if "/" in path:
                if not known.has_path(path):
                    raw.append((number, f'path "{token}" does not exist'))
            elif known.misses_name(path):
                raw.append((number, f'file "{token}" does not exist'))
        if allow := _ALLOW.search(prose):
            if not allow[1].strip().removeprefix(":").strip():
                found.append((number, "docs-allow has no reason: <!-- docs-allow: <reason> -->"))
            # A comment on a line of its own covers the next line.
            allows[number + 1 if _ALLOW.fullmatch(line.strip()) else number] = number

    found += [(number, message) for number, message in raw if number not in allows]
    excused = {number for number, _ in raw}
    found += [(at, "unused docs-allow") for covered, at in allows.items() if covered not in excused]
    return found


def _lines_outside_fences(text: str) -> Iterable[tuple[int, str]]:
    fence = ""
    for number, line in enumerate(text.split("\n"), start=1):
        match = _FENCE.fullmatch(line)
        if not fence and match:
            fence = match[1]
        elif not fence:
            yield number, line
        elif match and match[1].startswith(fence) and not match[2].strip():
            fence = ""
