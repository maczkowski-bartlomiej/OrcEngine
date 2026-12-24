# /// script
# requires-python = ">=3.11"
# ///
"""The agent workflow's commands: uv run --no-project scripts/ai/ai.py <command>"""

import argparse
import sys

sys.dont_write_bytecode = True  # before ailib: no __pycache__ in the project

from ailib import backlog, config, core, costs, docs, finish, pre_push, review_diff, steps, sync, tasks  # noqa: E402

# Each module has add_commands(subparsers). It sets `label`, the name in the status line, and `handler`,
# a function (args, root) that returns the OK message or raises core.Fail. Label None: no status line.
MODULES = (steps, docs, sync, tasks, finish, review_diff, backlog, costs, pre_push, config)


def main() -> int:
    # Windows gives Python the console's old code page, which has no Polish letters or symbols.
    for stream in (sys.stdin, sys.stdout, sys.stderr):
        stream.reconfigure(encoding="utf-8", errors="replace")

    parser = argparse.ArgumentParser(prog="ai.py", description="The commands of the agent workflow.")
    subparsers = parser.add_subparsers(dest="command", metavar="<command>", required=True)
    for module in MODULES:
        module.add_commands(subparsers)
    args = parser.parse_args()

    try:
        message = args.handler(args, core.ROOT)
    except core.Fail as failure:
        for line in failure.details:
            print(line)
        if args.label:
            core.print_status(args.label, failure.message, ok=False)
        return 1
    if args.label:
        core.print_status(args.label, message)
    return 0


if __name__ == "__main__":
    sys.exit(main())
