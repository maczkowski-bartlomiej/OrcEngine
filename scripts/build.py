"""Configures (the first time) and builds a CMake preset: uv run --no-project scripts/build.py [preset]

On Windows it loads the Visual Studio environment when no compiler is on the PATH; that also brings
CMake, Ninja and vcpkg. FMOD_ROOT must point to the FMOD Engine SDK (README.md).
"""

import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WINDOWS = sys.platform == "win32"


def visual_studio_environment() -> dict[str, str]:
    installer = Path(os.environ["ProgramFiles(x86)"]) / "Microsoft Visual Studio/Installer"
    found = subprocess.run(
        [
            installer / "vswhere.exe", "-latest", "-products", "*", "-property", "installationPath",
            "-requires", "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
        ],
        capture_output=True, text=True, check=True,
    ).stdout.strip()
    if not found:
        sys.exit("error: no Visual Studio with the C++ tools found")
    script = Path(found) / "VC/Auxiliary/Build/vcvars64.bat"
    # vcvars64.bat calls vswhere.exe by its name.
    start = os.environ | {"PATH": f"{installer};{os.environ['PATH']}"}
    listed = subprocess.run(
        f'cmd /s /c ""{script}" >nul && set"', capture_output=True, text=True, check=True, env=start
    ).stdout
    return dict(line.split("=", 1) for line in listed.splitlines() if "=" in line[1:])


def main() -> int:
    preset = sys.argv[1] if len(sys.argv) > 1 else ("windows-debug" if WINDOWS else "linux-debug")
    env = dict(os.environ)
    if WINDOWS and not shutil.which("cl"):
        env = visual_studio_environment()
    path = next((value for key, value in env.items() if key.upper() == "PATH"), "")
    cmake = shutil.which("cmake", path=path)
    if not cmake:
        sys.exit("error: cmake was not found")

    commands = [[cmake, "--build", "--preset", preset]]
    # Not CMakeCache.txt: a configure that failed leaves that file behind.
    if not (ROOT / "build" / preset / "build.ninja").exists():
        commands.insert(0, [cmake, "--preset", preset])
    for command in commands:
        code = subprocess.run(command, cwd=ROOT, env=env).returncode
        if code:
            return code
    return 0


if __name__ == "__main__":
    sys.exit(main())
