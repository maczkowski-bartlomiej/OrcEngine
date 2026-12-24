"""Reads and checks agents/workflow.toml."""

import argparse
import re
import tomllib
from collections.abc import Mapping
from dataclasses import dataclass
from pathlib import Path
from typing import Any, NoReturn

from ailib.core import Fail, read_text

CONFIG_FILE = "agents/workflow.toml"
STEP_KINDS = ("check", "build", "test", "smoke")

# Every table with fixed keys, with its defaults. A value must have the type of its default.
_TABLES: dict[str, dict[str, Any]] = {
    "workflow": {"tools": ["claude", "antigravity"], "default_base": "main"},
    "product": {"folders": [], "generated": ["**/package-lock.json"]},
    "docs": {"max_bytes": 4096, "roots": [""]},
    "ui-checker": {"enabled": False, "claude": "sonnet, low", "servers": [], "screen": "1920x1080"},
}
_MODEL_KEYS = ("claude", "antigravity")
_STEP_KEYS = ("name", "run", "in", "filter", "errors", "notes", "no_tests")
_INSTALL_KEYS = ("run", "in", "missing")
_TYPE_NAMES = {str: "a text", bool: "true or false", int: "a whole number", list: "a list of texts"}


@dataclass(frozen=True)
class Step:
    name: str
    run: str
    folder: str
    filter: str | None
    errors: str | None
    notes: str | None
    no_tests: str | None


@dataclass(frozen=True)
class Install:
    run: str
    folder: str
    missing: str


@dataclass(frozen=True)
class UiChecker:
    enabled: bool
    claude: str
    servers: tuple[str, ...]
    screen: str


@dataclass(frozen=True)
class Config:
    models: Mapping[str, Mapping[str, str]]  # role to tool to the raw value
    tools: tuple[str, ...]
    default_base: str
    product_folders: tuple[str, ...]
    generated: tuple[str, ...]
    docs_max_bytes: int
    docs_roots: tuple[str, ...]
    ui_checker: UiChecker
    installs: tuple[Install, ...]
    steps: Mapping[str, tuple[Step, ...]]  # every kind of STEP_KINDS, also without steps


def add_commands(subparsers: argparse._SubParsersAction) -> None:
    parser = subparsers.add_parser("config", help=f"check {CONFIG_FILE} and count its steps")
    parser.set_defaults(handler=_config, label="CONFIG")


def _config(args: argparse.Namespace, root: Path) -> str:
    return f"{sum(len(steps) for steps in load_config(root).steps.values())} steps"


def load_config(root: Path) -> Config:
    path = root / CONFIG_FILE
    if not path.is_file():
        raise Fail(f"{CONFIG_FILE}: the file does not exist")
    try:
        data = tomllib.loads(read_text(path))
    except tomllib.TOMLDecodeError as error:
        raise Fail(f"{CONFIG_FILE}: not valid TOML: {error}") from None

    _check_keys("top level", data, ("models", *_TABLES, "install", *STEP_KINDS))
    tables = {name: _table(name, data.get(name, {})) for name in _TABLES}
    workflow, product, docs = tables["workflow"], tables["product"], tables["docs"]
    return Config(
        models=_models(data.get("models", {})),
        tools=workflow["tools"],
        default_base=workflow["default_base"],
        product_folders=product["folders"],
        generated=product["generated"],
        docs_max_bytes=docs["max_bytes"],
        docs_roots=docs["roots"],
        ui_checker=UiChecker(**tables["ui-checker"]),
        installs=_installs(data.get("install", [])),
        steps={kind: _steps(kind, data.get(kind, [])) for kind in STEP_KINDS},
    )


def _fail(place: str, problem: str) -> NoReturn:
    raise Fail(f"{CONFIG_FILE}: {place}: {problem}")


def _check_keys(place: str, table: Mapping[str, Any], known: tuple[str, ...]) -> None:
    for key in table:
        if key not in known:
            _fail(place, f"unknown key {key} (known: {', '.join(known)})")


def _check_type(place: str, key: str, value: Any, expected: type) -> None:
    # type() and not isinstance(): true is also an int in Python.
    if type(value) is not expected or (expected is list and any(type(item) is not str for item in value)):
        _fail(place, f"{key} must be {_TYPE_NAMES[expected]}")


def _table(name: str, table: Any) -> dict[str, Any]:
    place = f"[{name}]"
    if not isinstance(table, dict):
        _fail(place, f"must be a table, written as {place}")
    defaults = _TABLES[name]
    _check_keys(place, table, tuple(defaults))
    for key, value in table.items():
        _check_type(place, key, value, type(defaults[key]))
    return {key: tuple(value) if isinstance(value, list) else value for key, value in (defaults | table).items()}


def _models(table: Any) -> dict[str, dict[str, str]]:
    if not isinstance(table, dict):
        _fail("[models]", "must be a table, written as [models]")
    for role, row in table.items():
        place = f"[models] {role}"
        if not isinstance(row, dict):
            _fail(place, 'must be written as { claude = "...", antigravity = "..." }')
        _check_keys(place, row, _MODEL_KEYS)
        for key, value in row.items():
            _check_type(place, key, value, str)
    return table


def _entries(kind: str, entries: Any, known: tuple[str, ...], required: tuple[str, ...]) -> list[tuple[str, dict[str, str]]]:
    """The [[kind]] entries, each with the place to name in a message. Every value in them is a text."""
    if not isinstance(entries, list) or any(not isinstance(entry, dict) for entry in entries):
        _fail(f"[[{kind}]]", "must be written with two brackets")
    found = []
    for number, entry in enumerate(entries, start=1):
        name = entry.get("name")
        place = f'[[{kind}]] "{name}"' if "name" in known and name else f"[[{kind}]] entry {number}"
        _check_keys(place, entry, known)
        for key, value in entry.items():
            _check_type(place, key, value, str)
        for key in required:
            if not entry.get(key, "").strip():
                _fail(place, f"{key} is missing")
        found.append((place, entry))
    return found


def _installs(entries: Any) -> tuple[Install, ...]:
    return tuple(
        Install(run=entry["run"], folder=entry.get("in", "."), missing=entry["missing"])
        for _, entry in _entries("install", entries, _INSTALL_KEYS, ("run", "missing"))
    )


def _steps(kind: str, entries: Any) -> tuple[Step, ...]:
    steps: dict[str, Step] = {}
    for place, entry in _entries(kind, entries, _STEP_KEYS, ("name", "run")):
        if entry["name"] in steps:
            _fail(place, "two steps have this name")
        for key in ("errors", "notes", "no_tests"):
            _check_regex(place, key, entry.get(key, ""))
        if "{filter}" not in entry.get("filter", "{filter}"):
            _fail(place, "filter must contain {filter}, or the step would ignore the filter it is given")
        if kind == "test" and "filter" in entry and not entry.get("no_tests"):
            _fail(place, "no_tests is missing; a [[test]] step with filter needs it")
        steps[entry["name"]] = Step(
            name=entry["name"],
            run=entry["run"],
            folder=entry.get("in", "."),
            filter=entry.get("filter"),
            errors=entry.get("errors"),
            notes=entry.get("notes"),
            no_tests=entry.get("no_tests"),
        )
    return tuple(steps.values())


def _check_regex(place: str, key: str, pattern: str) -> None:
    try:
        re.compile(pattern)
    except re.error as error:
        _fail(place, f"{key} is not a valid regex: {error}")
