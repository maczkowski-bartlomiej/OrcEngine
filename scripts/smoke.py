# /// script
# requires-python = ">=3.11"
# dependencies = ["pillow>=11"]
# ///
"""Runs the TestProject demo through all its layers, checks its log and compares the pictures it saves with the
Reference Pictures: uv run --no-project scripts/smoke.py [preset]

With ORC_SMOKE_TEST set, the demo opens every layer twice and closes itself. Its window stays hidden, but it still
needs a desktop session.
"""

import shutil
import subprocess
import sys

sys.dont_write_bytecode = True  # Git does not ignore scripts/__pycache__
import demo
import pictures

TIMEOUT_SECONDS = 30
EXPECTED = (
    "Scripting: managed runtime initialized",
    "SmokeTestScript: lifecycle OK",
    "Type: Shaders\n\tManifest: assets/shaders.xml\n\tLoaded: 1",
    "Smoke test: every layer opened 2 times",
    "Requested switch to already active game layer 'LayerSwitchC'.",
    "Smoke test: layer switches in order",
    "Scripting: shutdown verified",
)


def main() -> int:
    preset = sys.argv[1] if len(sys.argv) > 1 else demo.DEFAULT_PRESET
    program = demo.program(preset)
    if not program.is_file():
        print(f"error: {program.relative_to(demo.ROOT).as_posix()} does not exist; build first")
        return 1

    log = demo.folder(preset) / "logs/TestProject.log"
    log.unlink(missing_ok=True)
    # An error here (a picture that is open in a viewer) stops the run: an old picture must not pass as a new one.
    new_pictures = pictures.new_pictures(preset)
    if new_pictures.exists():
        shutil.rmtree(new_pictures)

    problems = []
    with demo.start(preset, smoke_test=True) as process:
        try:
            if process.wait(timeout=TIMEOUT_SECONDS):
                problems.append(f"the demo ended with exit code {process.returncode}")
        except subprocess.TimeoutExpired:
            process.kill()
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

    # Last: after a crash the lines about missing pictures would hide the cause.
    lines = pictures.compare(new_pictures, pictures.REFERENCES)
    for line in lines:
        print(line)
    return 1 if problems or any(line.startswith("error: ") for line in lines) else 0


if __name__ == "__main__":
    sys.exit(main())
