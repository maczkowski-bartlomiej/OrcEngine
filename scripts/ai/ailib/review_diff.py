"""The whole change once, for a reviewer: the stat, the new files in full and the diff."""

import argparse
import os
from collections.abc import Sequence
from pathlib import Path

from ailib import core
from ailib.backlog import BACKLOG
from ailib.config import load_config
from ailib.core import Fail
from ailib.session import ARCHIVE, SESSIONS
from ailib.sync import GENERATED_FOLDERS

# Shown only in the stat, like the globs in [product].generated. Only Git interprets these globs.
STAT_ONLY = tuple(f"{folder}/**" for folder in (SESSIONS, ARCHIVE, BACKLOG, *GENERATED_FOLDERS))


def add_commands(subparsers: argparse._SubParsersAction) -> None:
    parser = subparsers.add_parser("review-diff", help="print the stat, the new files and the diff of a change")
    parser.add_argument("--base", metavar="REF", help="show the commits since REF; without it the uncommitted changes")
    parser.add_argument("--path", metavar="P", action="append", help="only this file or folder; can be repeated")
    parser.add_argument("--stat-only", action="store_true", help="leave out the new files and the diff")
    parser.set_defaults(handler=_review_diff, label="REVIEW-DIFF")


def _review_diff(args: argparse.Namespace, root: Path) -> str:
    globs = (*load_config(root).generated, *STAT_ONLY)
    paths = args.path or ["."]
    compared = "HEAD" if args.base is None else f"{_commit(root, args.base)}...HEAD"
    changed = _names(root, "diff", "--name-only", "-z", compared, "--", *paths)
    new = _untracked(root, paths) if args.base is None else []
    if not changed and not new:
        raise Fail(f"no changes against {args.base or 'HEAD'}")

    print("=== Stat ===")
    if changed:
        print(core.git(root, "diff", "--stat=160", compared, "--", *paths))
    if args.base is None:
        print("New files:")
        for name in new:
            print(f" {name} ({_size(root / name)})")
        if not new:
            print("(none)")

    if not args.stat_only:
        stat_only = set(_untracked(root, [f":(glob){glob}" for glob in globs])) if new else set()
        _print_new_files(root, [name for name in new if name not in stat_only])
        excludes = [f":(exclude,glob){glob}" for glob in globs]
        print("\n=== Diff ===")
        print(core.git(root, "diff", "--no-ext-diff", "-U3", compared, "--", *paths, *excludes) or "(none)")

    print()
    return f"{len(changed)} files changed, {len(new)} new."


def _commit(root: Path, ref: str) -> str:
    try:
        return core.git(root, "rev-parse", "--verify", "--quiet", f"{ref}^{{commit}}")
    except Fail:
        raise Fail(f"'{ref}' is not a commit") from None


def _names(root: Path, *args: str) -> list[str]:
    return [name for name in core.git(root, *args).split("\0") if name]


def _untracked(root: Path, pathspecs: Sequence[str]) -> list[str]:
    return _names(root, "ls-files", "-z", "--others", "--exclude-standard", "--", *pathspecs)


def _print_new_files(root: Path, names: Sequence[str]) -> None:
    print("\n=== New files ===")
    for name in names:
        print(f"--- {name} ---")
        lines = _lines(root / name)
        if lines is None:
            print(f"({_size(root / name)})")
        else:
            for line in lines:
                print(line)
    if not names:
        print("(none)")


def _size(path: Path) -> str:
    lines = _lines(path)
    if lines is not None:
        return f"{len(lines)} lines"
    if path.is_dir():  # Git lists a repository inside this one as one name
        return "folder with its own Git repository"
    return f"binary, {path.stat().st_size} bytes"


def _lines(path: Path) -> list[str] | None:
    """The lines of a text file, whatever its encoding; None for a binary file or a folder."""
    if path.is_symlink():  # to Git its text is the target, which can be missing
        return [os.readlink(path)]
    if path.is_dir():
        return None
    data = path.read_bytes()
    if b"\0" in data[:8000]:  # Git's own rule
        return None
    lines = data.decode("utf-8-sig", errors="replace").replace("\r\n", "\n").split("\n")
    return lines if lines[-1] else lines[:-1]
