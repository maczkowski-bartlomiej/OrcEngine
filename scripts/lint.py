"""Checks the C++ conventions that no compiler checks: uv run --no-project scripts/lint.py

Prints one line `path:line message` per finding. The rules are in CODING_STANDARDS.md.
"""

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
# Engine files that hold only macros, includes or the C entry point.
NO_NAMESPACE = {
    "OrcEngine/include/Orc/Core/Core.hpp",
    "OrcEngine/include/Orc/Core/Debug.hpp",
    "OrcEngine/include/Orc/Core/Platform.hpp",
    "OrcEngine/include/Orc/Orc.hpp",
    "OrcEngine/include/Orc/OrcPch.hpp",
    "OrcEngine/source/Orc/Audio/AudioUtility.hpp",
    "OrcEngine/source/Orc/Engine/EntryPoint.cpp",
    "OrcEngine/source/Orc/Graphics/StbImage.cpp",
}
NAMESPACE = re.compile(r"\bnamespace\s+orc\b")
SPACES = re.compile(r" {4,}[^\s*]")
TRAILING = re.compile(r"[ \t]+$")


def findings(name: str, text: str) -> list[str]:
    lines = text.split("\n")
    found = []
    if name.endswith((".hpp", ".inl")) and "#pragma once" not in (line.strip() for line in lines[:10]):
        found.append(f"{name}:1 #pragma once is missing")
    if name.startswith("OrcEngine/") and name not in NO_NAMESPACE and not NAMESPACE.search(text):
        found.append(f"{name}:1 the code is not in namespace orc")
    for number, line in enumerate(lines, start=1):
        if SPACES.match(line):
            found.append(f"{name}:{number} indented with spaces, use tabs")
        if TRAILING.search(line):
            found.append(f"{name}:{number} trailing whitespace")
    return found


def main() -> int:
    listed = subprocess.run(
        ["git", "ls-files", "-z", "-co", "--exclude-standard", "--", "*.hpp", "*.cpp", "*.inl"],
        cwd=ROOT, capture_output=True, text=True, encoding="utf-8", check=True,
    ).stdout
    names = [name for name in sorted(set(listed.split("\0")) - {""}) if (ROOT / name).is_file()]
    found = [line for name in names for line in findings(name, (ROOT / name).read_text(encoding="utf-8"))]
    print("\n".join(found) if found else f"{len(names)} files, no findings")
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
