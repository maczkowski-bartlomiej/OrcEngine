"""Token cost per run of an Antigravity or Claude Code transcript, for retros.

Usage:
    uv run --no-project scripts/ai/ai.py costs <id-or-path>

<id-or-path> is a conversation or session id, or a path to a .jsonl transcript.
An id resolves to ~/.gemini/antigravity/brain/<id>/.system_generated/logs/transcript.jsonl
(Antigravity) if it exists, otherwise to ~/.claude/projects/*/<id>.jsonl (Claude Code).
Of several Claude Code files with one id, the one with the newest last record
timestamp is read; a file without timestamps counts by its modification time.

Prints one row per run (the main session first, then each subagent) with the
columns run, model, turns, fresh, cached, output, peak, minutes and failed,
then a TOTAL row. Fails when the transcript is not found or has an unknown format.

Antigravity: a turn is a MODEL step with input_tokens; fresh = input_tokens,
cached = cache_read_tokens; failed = steps with status ERROR.
Claude Code: a turn is one distinct assistant message.id; fresh = input_tokens +
cache_creation_input_tokens, cached = cache_read_input_tokens; failed = tool
results with is_error true. Peak = fresh + cached of the largest single turn.
A subagent's records, and so its minutes and its place in the order, start at its
first assistant record: the records before it carry the parent session's time.
"""

import datetime
import glob
import json
import os
import re

from ailib.core import Fail

HOME = os.path.expanduser("~")
BRAIN = os.path.join(HOME, ".gemini", "antigravity", "brain")
CLAUDE_PROJECTS = os.path.join(HOME, ".claude", "projects")


def load(path):
    if not os.path.exists(path):
        return []
    records = []
    with open(path, encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line:
                continue
            try:
                records.append(json.loads(line))
            except json.JSONDecodeError:
                pass
    return records


def parse_time(value):
    if not value:
        return None
    try:
        return datetime.datetime.fromisoformat(str(value).replace("Z", "+00:00"))
    except ValueError:
        return None


def minutes(times):
    times = [t for t in times if t is not None]
    if len(times) < 2:
        return 0.0
    return (max(times) - min(times)).total_seconds() / 60


def row(label, models, turns, fresh, cached, output, peak, mins, failed):
    return dict(run=label, model=",".join(sorted(m for m in models if m)), turns=turns,
                fresh=fresh, cached=cached, output=output, peak=peak, minutes=mins, failed=failed)


# ---- Antigravity ----

def antigravity_path(cid):
    return os.path.join(BRAIN, cid, ".system_generated", "logs", "transcript.jsonl")


def antigravity_row(label, steps):
    turns = fresh = cached = output = peak = failed = 0
    models = set()
    for s in steps:
        if s.get("source") == "MODEL" and "input_tokens" in s:
            turns += 1
            i = s.get("input_tokens") or 0
            c = s.get("cache_read_tokens") or 0
            fresh += i
            cached += c
            output += s.get("output_tokens") or 0
            peak = max(peak, i + c)
            models.add(s.get("model"))
        if s.get("status") == "ERROR":
            failed += 1
    mins = minutes(parse_time(s.get("created_at")) for s in steps)
    return row(label, models, turns, fresh, cached, output, peak, mins, failed)


def antigravity_rows(parent_id, steps):
    subagents = {}
    pending = []
    for s in steps:
        for tc in s.get("tool_calls") or []:
            if tc.get("name") == "invoke_subagent":
                args = tc.get("args") or {}
                role = str(args.get("Role") or args.get("role") or args.get("TypeName") or "?").strip('"')
                pending.append(role)
        text = json.dumps(s)
        for cid in re.findall(r'conversationId\\*"\s*:\s*\\*"([0-9a-f-]{36})', text):
            if cid not in subagents and cid != parent_id:
                subagents[cid] = pending.pop(0) if pending else "?"
    rows = [antigravity_row("main", steps)]
    for cid, role in subagents.items():
        rows.append(antigravity_row(f"{role} {cid[:8]}", load(antigravity_path(cid))))
    return rows


# ---- Claude Code ----

def claude_row(label, records, fallback_model=None):
    seen = set()
    turns = fresh = cached = output = peak = failed = 0
    models = set()
    for r in records:
        msg = r.get("message") if isinstance(r.get("message"), dict) else {}
        if r.get("type") == "assistant" and msg.get("usage"):
            mid = msg.get("id") or r.get("uuid")
            if mid in seen:
                continue
            seen.add(mid)
            u = msg["usage"]
            f = (u.get("input_tokens") or 0) + (u.get("cache_creation_input_tokens") or 0)
            c = u.get("cache_read_input_tokens") or 0
            turns += 1
            fresh += f
            cached += c
            output += u.get("output_tokens") or 0
            peak = max(peak, f + c)
            if msg.get("model") and msg.get("model") != "<synthetic>":
                models.add(msg.get("model"))
        elif r.get("type") == "user" and isinstance(msg.get("content"), list):
            for part in msg["content"]:
                if isinstance(part, dict) and part.get("type") == "tool_result" and part.get("is_error") is True:
                    failed += 1
    if not models and fallback_model:
        models.add(fallback_model)
    mins = minutes(parse_time(r.get("timestamp")) for r in records)
    return row(label, models, turns, fresh, cached, output, peak, mins, failed)


def from_first_reply(records):
    first = next((i for i, r in enumerate(records) if r.get("type") == "assistant"), len(records))
    return records[first:]


def claude_rows(path, records):
    rows = [claude_row("main", records)]
    sub_dir = os.path.join(os.path.splitext(path)[0], "subagents")
    agents = []
    for agent_path in glob.glob(os.path.join(sub_dir, "agent-*.jsonl")):
        meta_path = agent_path[: -len(".jsonl")] + ".meta.json"
        meta = {}
        if os.path.exists(meta_path):
            try:
                with open(meta_path, encoding="utf-8") as f:
                    meta = json.load(f)
            except (OSError, json.JSONDecodeError):
                meta = {}
        agent_records = from_first_reply(load(agent_path))
        times = [parse_time(r.get("timestamp")) for r in agent_records]
        start = min((t for t in times if t), default=None)
        label = " ".join(x for x in (meta.get("agentType") or "?", meta.get("description") or "") if x)
        agents.append((start, label, agent_records, meta.get("model")))
    agents.sort(key=lambda a: (a[0] is None, a[0] or datetime.datetime.min.replace(tzinfo=datetime.timezone.utc)))
    for _, label, agent_records, model in agents:
        rows.append(claude_row(label, agent_records, model))
    return rows


# ---- the command ----

def last_activity(path):
    times = [t for t in (parse_time(r.get("timestamp")) for r in load(path)) if t]
    if times:
        return times[-1]
    return datetime.datetime.fromtimestamp(os.path.getmtime(path), datetime.timezone.utc)


def resolve(arg):
    if os.path.isfile(arg):
        return arg
    path = antigravity_path(arg)
    if os.path.isfile(path):
        return path
    matches = glob.glob(os.path.join(CLAUDE_PROJECTS, "*", f"{arg}.jsonl"))
    return max(matches, key=last_activity, default=None)


def print_table(rows):
    total = row("TOTAL", [], *(sum(r[k] for r in rows) for k in ("turns", "fresh", "cached", "output")),
                max((r["peak"] for r in rows), default=0), sum(r["minutes"] for r in rows),
                sum(r["failed"] for r in rows))
    width = max([len(r["run"]) for r in rows] + [5])
    width = min(width, 60)
    mwidth = max([len(r["model"]) for r in rows] + [5])
    header = (f"{'run':<{width}} {'model':<{mwidth}} {'turns':>6} {'fresh':>11} {'cached':>12} "
              f"{'output':>10} {'peak':>9} {'minutes':>8} {'failed':>6}")
    print(header)
    print("-" * len(header))
    for r in rows + [total]:
        print(f"{r['run'][:width]:<{width}} {r['model']:<{mwidth}} {r['turns']:>6} {r['fresh']:>11,} "
              f"{r['cached']:>12,} {r['output']:>10,} {r['peak']:>9,} {r['minutes']:>8.1f} {r['failed']:>6}")


def add_commands(subparsers):
    parser = subparsers.add_parser("costs", help="print the token cost per run of a transcript")
    parser.add_argument("transcript", metavar="<id-or-path>", help="a session id, or the path of a .jsonl file")
    parser.set_defaults(handler=_costs, label="COSTS")


def _costs(args, root):
    path = resolve(args.transcript)
    if not path:
        raise Fail(f"transcript not found: {args.transcript}")
    records = load(path)
    if any("step_index" in r for r in records):
        parent_id = os.path.basename(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(path)))))
        rows = antigravity_rows(parent_id, records)
    elif any("sessionId" in r for r in records):
        rows = claude_rows(path, records)
    else:
        raise Fail(f"unknown transcript format: {path}")
    print_table(rows)
    return f"{len(rows)} runs in {path}"
