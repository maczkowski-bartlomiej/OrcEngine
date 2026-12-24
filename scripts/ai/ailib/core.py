"""The one place for failing, printing the status line, reading and writing text, and running programs."""

import os
import re
import shutil
import subprocess
from collections.abc import Mapping, Sequence
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]  # the project: two folders above ai.py

_ANSI = re.compile(r"\x1b(?:\[[0-?]*[ -/]*[@-~]|\][^\x07\x1b]*(?:\x07|\x1b\\))")


class Fail(Exception):
    """A command failed: ai.py prints the details, then the message in the status line, and exits 1."""

    def __init__(self, message: str, details: Sequence[str] = ()) -> None:
        super().__init__(message)
        self.message = message
        self.details = tuple(details)


def print_status(label: str, message: str, ok: bool = True) -> None:
    print(f"[AI-{label} OK] {message}" if ok else f"[AI-{label} FAIL] {message}", flush=True)


def read_text(path: Path) -> str:
    try:
        return Path(path).read_bytes().decode("utf-8-sig").replace("\r\n", "\n")
    except FileNotFoundError:
        raise Fail(f"{path}: the file does not exist") from None
    except UnicodeDecodeError as error:
        raise Fail(f"{path}: not a UTF-8 file ({error})") from None


def write_text(path: Path, text: str) -> None:
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(text.replace("\r\n", "\n").encode("utf-8"))


@dataclass(frozen=True)
class Completed:
    code: int
    text: str  # stdout and stderr together, or only stdout after split_stderr
    errors: str = ""  # stderr after split_stderr

    @property
    def lines(self) -> list[str]:
        """Everything the program printed, for a failure message."""
        return [*self.text.splitlines(), *self.errors.splitlines()]


def run(
    argv: Sequence[str],
    cwd: Path,
    *,
    env: Mapping[str, str] | None = None,
    stdin: str | None = None,
    timeout: float | None = None,
    split_stderr: bool = False,
) -> Completed:
    """Runs a program without a shell. `env` is added to the current environment; without `stdin` the
    program reads an empty input, so it cannot wait for an answer. Use `split_stderr` when the output is
    parsed: a warning on stderr then stays out of it. Without it both streams keep their order."""
    full_env = {**os.environ, **(env or {})}
    program = _find_program(argv[0], Path(cwd), full_env)
    command: str | list[str] = [program, *argv[1:]]
    if program.lower().endswith((".cmd", ".bat")):
        command = _cmd_line(command)
    try:
        process = subprocess.Popen(
            command,
            cwd=cwd,
            env=full_env,
            stdin=subprocess.DEVNULL if stdin is None else subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE if split_stderr else subprocess.STDOUT,
        )
    except OSError as error:
        raise Fail(f"{argv[0]} did not start in {cwd}: {error}") from None
    with process:
        try:
            output, errors = process.communicate(None if stdin is None else stdin.encode("utf-8"), timeout)
        except subprocess.TimeoutExpired:
            _kill(process)
            raise Fail(f"{argv[0]} did not finish within {timeout:g} s") from None
    return Completed(process.returncode, _decode(output), _decode(errors or b""))


def _decode(output: bytes) -> str:
    return _ANSI.sub("", output.decode("utf-8", errors="replace").replace("\r\n", "\n"))


def _find_program(name: str, cwd: Path, env: Mapping[str, str]) -> str:
    if "/" not in name and "\\" not in name:
        found = shutil.which(name, path=env.get("PATH"))
    else:
        found = _find_file(cwd / name, env)
    if found is None:
        raise Fail(f"program not found: {name}")
    return found


def _find_file(path: Path, env: Mapping[str, str]) -> str | None:
    if os.name != "nt":
        return shutil.which(str(path))
    # npm and Gradle put a shell script `x` next to `x.cmd`; Windows can only start the second.
    # shutil.which before Python 3.12 returns the first.
    extensions = env.get("PATHEXT", ".COM;.EXE;.BAT;.CMD").lower().split(";")
    names = [str(path)] if path.suffix.lower() in extensions else [f"{path}{ext}" for ext in extensions if ext]
    return next((name for name in names if os.path.isfile(name)), None)


def _cmd_line(argv: Sequence[str]) -> str:
    """cmd.exe reads a bare | & < > in an argument as its own syntax, so every argument is quoted."""
    for argument in argv:
        if re.search(r'["%\r\n]', argument):
            raise Fail(f'{argv[0]}: an argument for a .cmd or .bat file cannot hold ", % or a line break: {argument}')
    # A backslash before the closing quote would escape it for the program behind the .cmd file.
    quoted = " ".join('"' + re.sub(r"(\\+)$", r"\1\1", argument) + '"' for argument in argv)
    return f'cmd.exe /d /s /c "{quoted}"'


def _kill(process: subprocess.Popen) -> None:
    if os.name == "nt":  # with its children, which otherwise keep the output open
        subprocess.run(["taskkill", "/F", "/T", "/PID", str(process.pid)], capture_output=True)
    process.kill()


def git(root: Path, *args: str, check: bool = True) -> str:
    """Git's output without its warnings and the last line break. Without `check` a failure returns Git's
    error text."""
    done = run(["git", "-c", "core.quotepath=off", "-c", "core.safecrlf=false", *args], root, split_stderr=True)
    if done.code == 0:
        return done.text.rstrip("\n")
    if check:
        raise Fail(f"git {' '.join(args)} failed (exit {done.code})", done.lines)
    return "\n".join(done.lines)


def current_branch(root: Path) -> str:
    """The branch name; empty when no branch is checked out."""
    return git(root, "branch", "--show-current")
