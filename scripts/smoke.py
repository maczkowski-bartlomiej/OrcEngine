"""Runs the TestProject demo through all its layers and checks its log: uv run --no-project scripts/smoke.py [preset]

With ORC_SMOKE_TEST set, the demo opens every layer twice and closes itself. It opens a window, so it needs a
desktop session.
"""

import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WINDOWS = sys.platform == "win32"
TIMEOUT_SECONDS = 30  # a debug build can stop in an abort dialog, which would wait forever
EXPECTED = (
    "Scripting: managed runtime initialized",
    "SmokeTestScript: lifecycle OK",
    "Smoke test: every layer opened 2 times",
    "Requested switch to already active game layer 'LayerSwitchC'.",
    "Smoke test: layer switches in order",
    "Scripting: shutdown verified",
)


def main() -> int:
    preset = sys.argv[1] if len(sys.argv) > 1 else ("windows-debug" if WINDOWS else "linux-debug")
    folder = ROOT / "build" / preset
    program = folder / ("TestProject.exe" if WINDOWS else "TestProject")
    if not program.is_file():
        print(f"error: {program.relative_to(ROOT).as_posix()} does not exist; build first")
        return 1

    log = folder / "logs/TestProject.log"
    log.unlink(missing_ok=True)
    problems = []
    try:
        env = os.environ | {"ORC_SMOKE_TEST": "1"}
        # The demo loads its assets and shaders relative to its own folder.
        done = subprocess.run([program], cwd=folder, env=env, timeout=TIMEOUT_SECONDS, stdout=subprocess.DEVNULL)
        if done.returncode:
            problems.append(f"the demo ended with exit code {done.returncode}")
    except subprocess.TimeoutExpired:
        problems.append(f"the demo did not close itself within {TIMEOUT_SECONDS} s")

    text = log.read_text(encoding="utf-8", errors="replace") if log.is_file() else ""
    problems += [f"the log has a line with {level}" for level in ("[ERROR]", "[FATAL]") if level in text]
    problems += [f'the log misses "{line}"' for line in EXPECTED if line not in text]
    # The one in EXPECTED. A second one means that a switch that must be silent logs a warning.
    warnings = sum("[WARNING]" in line and "LayerSwitch" in line for line in text.splitlines())
    if warnings != 1:
        problems.append(f"the log has {warnings} [WARNING] lines with LayerSwitch, expected 1")

    if problems:
        print(text)
    for problem in problems:
        print(f"error: {problem}")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
