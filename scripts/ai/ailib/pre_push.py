"""The Git hook that refuses a push to a branch whose latest PR is merged or closed."""

import argparse
import json
import os
import sys
from pathlib import Path

from ailib import core
from ailib.core import Fail

BRANCH_PREFIX = "refs/heads/"
GH_TIMEOUT = 8  # seconds; the environment variable AI_PRE_PUSH_TIMEOUT overrides it


def add_commands(subparsers: argparse._SubParsersAction) -> None:
    parser = subparsers.add_parser("pre-push", help="the Git hook; reads Git's lines from stdin")
    parser.set_defaults(handler=_pre_push, label=None)


def _pre_push(args: argparse.Namespace, root: Path) -> None:
    try:
        refusals = [line for branch in _pushed_branches(sys.stdin.read()) for line in _refusal(root, branch)]
    except Exception:  # a broken hook must never block a push
        return
    if refusals:
        raise Fail("the push was refused", [f"[PRE-PUSH] {line}" for line in refusals])


def _pushed_branches(text: str) -> list[str]:
    """The branches on the remote. Each line is `<local ref> <local sha> <remote ref> <remote sha>`."""
    branches = []
    for line in text.splitlines():
        fields = line.split()
        if len(fields) < 3:
            continue
        local_ref, local_sha, remote_ref = fields[:3]
        is_delete = local_ref == "(delete)" or not local_sha.strip("0")
        if not is_delete and remote_ref.startswith(BRANCH_PREFIX):
            branches.append(remote_ref.removeprefix(BRANCH_PREFIX))
    return branches


def _refusal(root: Path, branch: str) -> list[str]:
    """The lines that refuse the push; empty when it is allowed, also when GitHub cannot be asked."""
    try:
        # ISO 8601 UTC times sort as text.
        latest = max(_list_prs(root, branch), key=lambda pr: pr["createdAt"], default=None)
    except (Fail, ValueError):
        return []
    if latest is None or latest["state"] not in ("MERGED", "CLOSED"):
        return []
    return [
        f"Nothing was pushed: PR {latest['number']}, the latest of branch {branch}, is {latest['state']}, "
        "so new commits would reach no PR.",
        "Run: git fetch origin",
        f"Then: git switch -c <new-branch> origin/{latest['baseRefName']}",
        "Then cherry-pick the new commits and push the new branch.",
    ]


def _list_prs(root: Path, branch: str) -> list[dict]:
    fields = "number,state,createdAt,baseRefName,isCrossRepository"
    query = ["--head", branch, "--state", "all", "--json", fields, "--limit", "30"]
    env = {"GH_PROMPT_DISABLED": "1", "GH_NO_UPDATE_NOTIFIER": "1"}
    timeout = float(os.environ.get("AI_PRE_PUSH_TIMEOUT", GH_TIMEOUT))
    done = core.run(["gh", "pr", "list", *query], root, env=env, timeout=timeout, split_stderr=True)
    if done.code != 0:
        raise Fail(f"gh failed (exit {done.code})", done.lines)
    # --head matches the name only, so it also finds a fork's branch that is called the same.
    return [pr for pr in json.loads(done.text) if not pr["isCrossRepository"]]
