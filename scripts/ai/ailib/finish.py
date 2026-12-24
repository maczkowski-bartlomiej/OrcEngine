"""The end of a session: every check in full, the archive commit, the push and the PR."""

import argparse
import json
import shutil
from pathlib import Path
from typing import Any

from ailib import core
from ailib.backlog import BACKLOG, BACKLOG_ARCHIVE, archive_issue, resolve_issue
from ailib.config import load_config
from ailib.core import Fail
from ailib.docs import check_docs
from ailib.session import Session, read_lines
from ailib.steps import run_steps, verify

GH_TIMEOUT = 60  # seconds


def add_commands(subparsers: argparse._SubParsersAction) -> None:
    parser = subparsers.add_parser("finish", help="run every check, archive the session, push and open the PR")
    parser.add_argument("slug", help="the session, which is also its branch")
    parser.add_argument("--base", help="the branch the PR goes into, instead of the session's Base: line")
    parser.set_defaults(handler=_finish, label="FINISH")


def _finish(args: argparse.Namespace, root: Path) -> str:
    session = Session(root, args.slug)
    base = args.base or session.base(load_config(root).default_base)
    print(f"PR base: {base}", flush=True)

    # Everything that can be refused is refused here: the checks take minutes.
    branch = core.current_branch(root) or "HEAD"
    if branch != session.slug:
        raise Fail(f"on branch '{branch}', not the session branch '{session.slug}'")
    archived = _is_archived(session)
    _require_committed(root, session, archived)
    title, body = session.pull_request()
    issues = [] if archived else _settled_issues(root, session)
    if shutil.which("gh") is None:
        raise Fail("gh not found; install the GitHub CLI")
    merge_base = _merge_base(root, base)

    if archived:
        print(f"{session.name} is already archived; no checks and no archive commit.", flush=True)
    else:
        _run_checks(root)
        _require_committed(root, session, archived)  # a build can write a tracked file
        _archive(root, session, issues)

    core.git(root, "push", "-u", "origin", session.slug)
    return _open_pr(root, session.slug, base, title, body + _added_issues(root, merge_base))


def _is_archived(session: Session) -> bool:
    if session.folder.is_dir():
        if session.archive.exists():
            raise Fail(f"{session.name} and {session.archive_name} both exist; remove or rename one")
        return False
    if not session.archive.is_dir():
        raise Fail(f"neither {session.name} nor {session.archive_name} exists")
    return True


def _require_committed(root: Path, session: Session, archived: bool) -> None:
    """Only the archive commit takes changes along, and only those of the session and the backlog."""
    allowed = () if archived else (session.name, BACKLOG)
    outside = [f":(exclude){folder}" for folder in allowed]
    # Without --untracked-files a user's Git setting can hide new files.
    changed = core.git(root, "status", "--porcelain", "--untracked-files=all", "--", ".", *outside)
    if changed:
        where = f" outside {' and '.join(allowed)}" if allowed else ""
        raise Fail(f"uncommitted changes{where}; commit them first", changed.splitlines())


def _settled_issues(root: Path, session: Session) -> list[Path]:
    """The backlog files that the archive commit moves; one that is already archived is left out."""
    found = []
    for name in session.settled_issues():
        try:
            path = resolve_issue(root, name)
        except Fail as failure:
            if _is_archived_issue(root, name):
                continue
            raise Fail(f"{session.name}/decisions.md: {failure.message}") from None
        if (root / BACKLOG_ARCHIVE / path.name).exists():
            raise Fail(f"{session.name}/decisions.md: {BACKLOG_ARCHIVE}/{path.name} already exists")
        if path not in found:
            found.append(path)
    return found


def _is_archived_issue(root: Path, name: str) -> bool:
    given = Path(name)
    in_backlog = given.name == name or given.parent in (Path(BACKLOG), Path(BACKLOG_ARCHIVE))
    return in_backlog and (root / BACKLOG_ARCHIVE / given.name).is_file()


def _merge_base(root: Path, base: str) -> str:
    # The PR compares with the branch on GitHub; the local one can be old or missing.
    for ref in (f"refs/remotes/origin/{base}", f"refs/heads/{base}"):
        if core.git(root, "for-each-ref", ref):
            return core.git(root, "merge-base", ref, "HEAD")
    raise Fail(f"the base branch '{base}' exists neither here nor as origin/{base}; run git fetch or correct the name")


def _run_checks(root: Path) -> None:
    checks = (
        ("VERIFY", lambda: verify(root)),
        ("DOCS", lambda: _check_size(root)),
        ("SMOKE", lambda: run_steps("smoke", root)),
    )
    for label, run in checks:
        try:
            message = run()
        except Fail as failure:
            for line in failure.details:
                print(line)
            core.print_status(label, failure.message, ok=False)
            raise Fail(f"{label.lower()} failed; nothing was archived or pushed") from None
        core.print_status(label, message)


def _check_size(root: Path) -> str:
    findings = check_docs(root, load_config(root), links=False)
    if findings:
        raise Fail("too large; split or tighten, then commit", findings)
    return "no file is too large"


def _archive(root: Path, session: Session, issues: list[Path]) -> None:
    core.git(root, "add", "--all", "--", session.name)
    session.archive.parent.mkdir(parents=True, exist_ok=True)
    core.git(root, "mv", "--", session.name, session.archive_name)
    for path in issues:
        archive_issue(root, path)
    if core.git(root, "status", "--porcelain", "--untracked-files=all", "--", BACKLOG):
        core.git(root, "add", "--all", "--", BACKLOG)
    try:
        core.git(root, "commit", "--quiet", "--message", f"Archive session {session.slug}")
    except Fail as failure:
        message = "the archive commit failed; the moves are staged: commit them, then run finish again"
        raise Fail(message, failure.details) from None


def _added_issues(root: Path, merge_base: str) -> str:
    """The PR section with the issues this branch adds; empty when there are none."""
    # Without --no-renames a new issue that resembles an archived one counts as renamed, not as added.
    diff = ("diff", "--no-renames", "--diff-filter=A", "--name-only", merge_base, "HEAD", "--", BACKLOG)
    added = [path for path in core.git(root, *diff).splitlines() if path != f"{BACKLOG}/README.md"]
    if not added:
        return ""
    return "\n\n## Added to the backlog\n\n" + "\n".join(f"- {_title(root / path)} (`{path}`)" for path in added)


def _title(path: Path) -> str:
    return next((line[2:].strip() for line in read_lines(path) if line.startswith("# ")), path.stem)


def _open_pr(root: Path, slug: str, base: str, title: str, body: str) -> str:
    existing = _gh(root, "pr", "list", "--head", slug, "--state", "open", "--json", "url")
    if existing:
        return f"pushed; the PR was already open: {existing[0]['url']}"

    # As files: Polish letters, quotes and line breaks do not survive every shell as an argument.
    title_file, body_file = f"agents/scratch/{slug}-pr-title.txt", f"agents/scratch/{slug}-pr-body.md"
    core.write_text(root / title_file, title)
    core.write_text(root / body_file, f"{body}\n")
    fields = ("-f", f"base={base}", "-f", f"head={slug}", "-F", f"title=@{title_file}", "-F", f"body=@{body_file}")
    created = _gh(root, "api", "repos/{owner}/{repo}/pulls", *fields)
    return f"{created['html_url']} (base: {base})"


def _gh(root: Path, *args: str) -> Any:
    """The JSON answer of gh. The branch is pushed by now, so every failure can be repeated."""
    failed = f"gh {args[0]} failed; the branch is pushed, run finish again"
    try:
        env = {"GH_NO_UPDATE_NOTIFIER": "1"}
        done = core.run(["gh", *args], root, env=env, timeout=GH_TIMEOUT, split_stderr=True)
    except Fail as failure:
        raise Fail(failed, [failure.message, *failure.details]) from None
    try:
        if done.code == 0:
            return json.loads(done.text)
    except json.JSONDecodeError:
        pass
    raise Fail(failed, done.lines)
