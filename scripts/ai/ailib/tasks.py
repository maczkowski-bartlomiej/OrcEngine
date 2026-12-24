"""The commands around one task: start-task, task-context, digest and commit-task."""

import argparse
import re
from collections.abc import Iterator, Sequence
from contextlib import contextmanager
from pathlib import Path

from ailib import core, report
from ailib.config import load_config
from ailib.core import Fail
from ailib.session import ReadFirst, Session, file_number, read_first, read_lines, task_header, task_number

MAX_LINES_PER_RANGE = 200
MAX_LINES = 800
DEFAULT_EFFORT = "medium"  # for a task file that names none


def add_commands(subparsers: argparse._SubParsersAction) -> None:
    parser = subparsers.add_parser("start-task", help="mark a task as in progress and count the attempt")
    _add_task(parser)
    parser.add_argument("--stopped", action="store_true", help="mark the task as stopped instead")
    parser.set_defaults(handler=_start_task, label="START-TASK")

    parser = subparsers.add_parser("task-context", help="print branch, status, task and its Read first ranges")
    _add_task(parser)
    parser.set_defaults(handler=_task_context, label="TASK-CONTEXT")

    parser = subparsers.add_parser("digest", help="print the base, the spec outline and one line per task")
    _add_slug(parser)
    parser.add_argument("--full", action="store_true", help="print the task files too")
    parser.set_defaults(handler=_digest, label="DIGEST")

    parser = subparsers.add_parser("commit-task", help="check the task's report, then commit everything")
    _add_slug(parser)
    parser.add_argument("task", metavar="NN|plan", type=task_number, help="the number of the task, or plan")
    parser.set_defaults(handler=_commit_task, label="COMMIT-TASK")


def _add_slug(parser: argparse.ArgumentParser) -> None:
    parser.add_argument("slug", help="the session, which is also its branch")


def _add_task(parser: argparse.ArgumentParser) -> None:
    _add_slug(parser)
    parser.add_argument("task", metavar="NN", type=task_number, help="the number of the task")


def _start_task(args: argparse.Namespace, root: Path) -> str:
    session = Session.open(root, args.slug)
    progress = session.progress()
    if not progress.exists:
        raise Fail(f"{progress.name} does not exist")
    _require_branch(root, session)
    path = session.task_file(args.task)
    row = progress.row(args.task)
    if row and row.status == "done":
        raise Fail(f"task {args.task} is already done")

    if args.stopped:
        progress.set_status(args.task, "stopped")
        return f"{args.task} stopped"

    header = task_header(path)
    attempt = progress.start(args.task, header.title)
    print(f"Task: {session.task_name(path)}")
    print(f"Effort: {DEFAULT_EFFORT if header.effort == '?' else header.effort}")
    print(f"Attempt: {attempt}")
    return f"{args.task} in progress"


def _require_branch(root: Path, session: Session) -> None:
    branch = _branch(root)
    if branch != session.slug:
        raise Fail(f"on branch '{branch}', not the session branch '{session.slug}'")


def _branch(root: Path) -> str:
    return core.current_branch(root) or "HEAD"


def _task_context(args: argparse.Namespace, root: Path) -> str:
    session = Session.open(root, args.slug)
    branch = _branch(root)
    print(f"Branch: {branch} (session branch: {'yes' if branch == args.slug else f'NO, expected {args.slug}'})")
    print("Status (outside agents/sessions and agents/backlog):")
    print(core.git(root, "status", "--short", "--", ".", ":!agents/sessions", ":!agents/backlog") or "(clean)")
    row = session.progress().row(args.task)
    print(f"Progress: {row.line if row else f'(no row for {args.task})'}")

    path = session.task_file(args.task)
    _print_file(session, path)
    entries = read_first(core.read_text(path))
    _print_files_to_edit([entry for entry in entries if entry.mode == "edit"])
    _print_ranges(root, [entry for entry in entries if entry.mode == "read"])
    print()
    _require_branch(root, session)
    return path.name


def _print_file(session: Session, path: Path) -> None:
    print(f"\n=== {session.task_name(path)} ===")
    for line in read_lines(path):
        print(line)


def _print_files_to_edit(entries: Sequence[ReadFirst]) -> None:
    if entries:
        print("\n=== Files to edit (not printed: open these ranges with your file tool) ===")
    for entry in entries:
        print(f"{entry.path}{_lines_label(entry.ranges)}")


def _lines_label(ranges: Sequence[tuple[int, int]]) -> str:
    """For example " line 7" or " lines 1-3, 7"; empty without ranges."""
    if not ranges:
        return ""
    texts = [str(start) if start == end else f"{start}-{end}" for start, end in ranges]
    word = "line" if len(ranges) == 1 and ranges[0][0] == ranges[0][1] else "lines"
    return f" {word} {', '.join(texts)}"


def _print_ranges(root: Path, entries: Sequence[ReadFirst]) -> None:
    left = MAX_LINES
    for entry in entries:
        if not (root / entry.path).is_file():
            print(f"\n=== Read first: {entry.path}: not found ===")
            continue
        lines = read_lines(root / entry.path)
        for start, end in entry.ranges:
            print(f"\n=== Read first: {entry.path}{_lines_label([(start, end)])} ===")
            wanted = lines[start - 1 : end]
            shown = wanted[: min(MAX_LINES_PER_RANGE, left)]
            for number, line in enumerate(shown, start):
                print(f"{number:5}  {line}")
            left -= len(shown)
            if len(shown) == len(wanted):
                continue
            if len(shown) == MAX_LINES_PER_RANGE:
                print(f"(cut at {MAX_LINES_PER_RANGE} lines; read the rest by line range)")
            else:
                print(f"(cut at {MAX_LINES} lines; read the rest by line range)")
                return


def _digest(args: argparse.Namespace, root: Path) -> str:
    session = Session.open(root, args.slug)
    if not (session.folder / "spec.md").is_file():
        raise Fail(f"{session.name}/spec.md does not exist")
    spec = read_lines(session.folder / "spec.md")
    files = session.task_files()
    progress = session.progress()

    print(f"Base: {session.base(load_config(root).default_base)}")
    print("\nSpec outline:")
    for line, is_heading in _with_headings(spec):
        if is_heading:
            print(line)
    print(f"\nProblem:\n{_problem(spec) or '?'}")

    print("\nTasks:")
    done = 0
    for path in files:
        task = file_number(path)
        header = task_header(path)
        row = progress.row(task)
        status = row.status if row and row.status else "-"
        done += status == "done"
        print(f"{task} | {header.title} | {header.effort} | blocked by {header.blocked_by} | {status}")

    if args.full:
        for path in files:
            _print_file(session, path)
    print()
    return f"{len(files)} {'task' if len(files) == 1 else 'tasks'}, {done} done"


def _commit_task(args: argparse.Namespace, root: Path) -> str:
    session = Session.open(root, args.slug)
    _require_branch(root, session)
    is_plan = args.task == "plan"
    message_file = f"{session.name}/{'plan' if is_plan else f'tasks/{args.task}'}-commit.txt"
    if not (root / message_file).is_file():
        raise Fail(f"{message_file} does not exist")
    report_file = None if is_plan else _accepted_report(root, session, args.task)

    progress = session.progress()
    with _restored_on_failure(root, session.folder / "progress.md"):
        if not is_plan:
            progress.set_status(args.task, "done")
        core.git(root, "add", "-A")
        scratch = core.git(root, "diff", "--cached", "--name-only", "--diff-filter=d", "--", "agents/scratch")
        if scratch:
            raise Fail(f"scratch files are not committed; delete them first: {', '.join(scratch.splitlines())}")
        if not core.git(root, "diff", "--cached", "--name-only"):
            raise Fail("nothing to commit")
        core.git(root, "commit", "--quiet", "-F", message_file)

    print(core.git(root, "show", "--stat", "--oneline", "HEAD"))
    if report_file:
        _print_open_questions(report_file)
    waiting = next((row for row in progress.rows if row.status != "done"), None)
    if waiting:
        print(f"Next task: {waiting.task} {waiting.title}")
    elif progress.rows:
        print("All tasks done.")
    return core.git(root, "log", "-1", "--format=%h %s")


def _accepted_report(root: Path, session: Session, task: str) -> Path:
    """The newest report of the task, or Fail when it does not allow a commit."""
    path = report.newest_report(session, task)
    if path is None:
        raise Fail(f"no report {session.name}/tasks/{task}-report-K.md; the implementer writes it before the commit")
    folders = load_config(root).product_folders
    # Without --untracked-files a user's Git setting can hide new files.
    changed = core.git(
        root, "status", "--porcelain", "--untracked-files=all", "--", *(folders or (".",)), ":!agents"
    )
    reason = report.refusal(core.read_text(path), bool(changed))
    if reason:
        product = ", ".join(folders) or "everything outside agents/"
        raise Fail(f"tasks/{path.name}: {reason} (product folders: {product})")
    return path


@contextmanager
def _restored_on_failure(root: Path, progress_file: Path) -> Iterator[None]:
    """Puts progress.md and Git's index back, byte for byte, when the block fails."""
    index_file = root / core.git(root, "rev-parse", "--git-path", "index")
    before = {path: path.read_bytes() if path.is_file() else None for path in (progress_file, index_file)}
    try:
        yield
    except BaseException:  # also Ctrl+C
        for path, content in before.items():
            if content is None:
                path.unlink(missing_ok=True)
            else:
                path.write_bytes(content)
        raise


def _print_open_questions(path: Path) -> None:
    questions = report.open_questions(core.read_text(path))
    name = f"tasks/{path.name}"
    if questions is None:
        print(f"Open questions: {name} has no '## Open questions' section; read the end of that report.")
    elif not questions:
        print("Open questions: none.")
    else:
        places = "review fixes, a backlog file, or For the human to check"
        print(f"Open questions in {name} (send each to one place: {places}):")
        for line in questions:
            print(line)


def _with_headings(lines: Sequence[str]) -> Iterator[tuple[str, bool]]:
    """Each line, and whether it is a heading: a # inside a fenced block is not."""
    fenced = False
    for line in lines:
        if re.match(r"\s*(```|~~~)", line):
            fenced = not fenced
            yield line, False
        else:
            yield line, not fenced and line.startswith("#")


def _problem(spec: Sequence[str]) -> str:
    """The text under "## Problem" up to the next heading."""
    found: list[str] = []
    inside = False
    for line, is_heading in _with_headings(spec):
        if is_heading:
            if inside:
                break
            inside = re.fullmatch(r"##\s+Problem\s*", line) is not None
        elif inside:
            found.append(line)
    return "\n".join(found).strip()
