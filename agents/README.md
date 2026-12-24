# The agent workflow

This page is for you, the human. The agents do not load it: their own instructions are in `agents/prompts/`.

In short:

```
/engineer <what you want>      you answer questions and approve the plan
/orchestrate <slug>            in a new session; agents build the plan task by task
review the PR and merge it
```

In this page, `ai.py <command>` is short for `uv run --no-project scripts/ai/ai.py <command>`, run from the root of the project.

## 1. When to use it

**Use the workflow** for a feature or a larger change: something with decisions to make, or with more than one step.

**Use a normal session** for a bug fix, a changed label or a small tweak with nothing to decide. Just ask for it. The agent still follows `AGENTS.md` and runs `verify` before a commit. If you start `/engineer` for something small, it offers to do it directly.

Before you start:

- The project is set up: `/setup-workflow` has run once. `/map-project` is optional, but it makes later sessions cheaper.
- You are on the base branch, it is up to date, and `git status` shows no changes.
- You open a **new session** for each `/engineer` and each `/orchestrate`. A small context keeps them cheap.

## 2. The flow

```mermaid
flowchart TD
    start(["/engineer &lt;what you want&gt;"]) --> interview["<b>You: the interview</b><br/>answer the Engineer's questions"]
    interview --> plan["Planner writes the spec and the tasks"]
    plan --> plancheck{"Plan check"}
    plancheck -- "findings, at most two rounds" --> plan
    plancheck -- "clean" --> approval{"<b>You: the approval</b><br/>is the plan right?"}
    approval -- "changes" --> plan
    approval -- "yes" --> orchestrate(["/orchestrate &lt;slug&gt;<br/>you start it in a new session"])
    orchestrate --> build["Implementer builds one task<br/>and runs verify"]
    build --> commit["commit-task checks the report<br/>and commits"]
    commit -- "next task" --> build
    commit -- "all tasks done" --> review["Review of the whole change:<br/>Standards and Spec"]
    review --> fixes["One task with the fixes"]
    fixes --> finish["finish: all checks, archive, push"]
    finish --> pr["<b>You: the PR</b><br/>review, try it out, merge"]

    classDef human fill:#ffe8b3,stroke:#b37400,color:#000
    class interview,approval,pr human
```

You act at three points, the yellow boxes:

1. **The interview.** Questions come in numbered rounds, each with a recommended answer. Give concrete examples (a record, a code, a count): they become tests.
2. **The approval.** You see the problem, the solution, the task table and the result of the plan check. Nothing is built before you say yes. This is the cheapest moment to change something.
3. **The PR.** Read "For the human to check", try those things in the running app, and merge when CI is green.

Between the approval and the PR you only start `/orchestrate`. The Engineer ends with a prompt to paste into a new session: `/orchestrate <slug>`, or `/orchestrate <slug> in <full path>` when the session has its own worktree. With the path it works in that worktree, also when you open the new session in the main folder. After that the agents work alone, unless one stops and asks (section 4).

Good to know:

- The **slug** is the short name of the session. It is also the name of its branch and its folder.
- The **base** is the branch the work starts from and the PR goes into. It is `default_base` in `agents/workflow.toml`, unless you tell the Engineer another one.
- Work of more than about 10 tasks is split into several sessions, one after another.
- Two sessions at the same time each get their own folder in `.claude/worktrees/<slug>`. The Engineer creates it. When it splits work into parts that are planned in parallel, it gives you a prompt to paste for each part: `/engineer <slug> in <full path>`. After the merge, remove it with `git worktree remove .claude/worktrees/<slug>`.

## 3. Roles and skills

### Roles

A role is an agent with one job. The Engineer and the Orchestrator are sessions you start. The others are subagents: they run in their own context and cannot ask you anything.

| Role | What it does | Who starts it | What it writes |
| :--- | :--- | :--- | :--- |
| Engineer (`engineer`) | interviews you, has the plan written and checked, asks for your approval | you, with `/engineer` | `decisions.md`, the branch, the commit of the plan |
| Scout (`scout`) | answers one question that needs a lot of reading | the Engineer, `/design-review`, `/map-project` | a short note; for `/map-project` a module card |
| Planner (`planner`) | turns the decisions into a spec and one task per commit | the Engineer | `spec.md`, `tasks/NN-<task>.md`, `progress.md` |
| Plan Checker (`plan-checker`) | checks that every example has a test and no task contradicts the spec | the Engineer | `plan-check.md` |
| Orchestrator (`orchestrator`) | runs the tasks in order, then the review, the fixes and `finish`; reads no code | you, with `/orchestrate` | the later fix tasks, `open-questions.md`, `pr.md`, backlog issues |
| Implementer (`implementer`) | builds one task, tests first, and runs the checks; never commits | the Orchestrator | code, tests, `NN-report-K.md`, `NN-commit.txt` |
| Reviewer (`reviewer`) | reviews the change on one axis: Standards or Spec | `/code-review` | `review-standards.md` or `review-spec.md` |
| UI Checker (`ui-checker`), optional | clicks through the spec's checklist in the browser; Claude Code only | the Orchestrator | `ui-check.md` |

Some roles exist in variants, each with its own model: `implementer-low`, `implementer-medium` and `implementer-high` for the effort of a task, `reviewer-standards` and `reviewer-spec` for the two axes.

### Skills

| Skill | What it does | Who starts it | What it writes |
| :--- | :--- | :--- | :--- |
| `/engineer` | plans a feature or change with you | you | see the Engineer above |
| `/orchestrate` | builds a planned session and opens the PR | you | see the Orchestrator above |
| `/code-review` | reviews the changes since a commit or branch on two axes | the Orchestrator, you, or an agent you ask for a review | two reports, in the session's folder or `agents/scratch/`; the backlog issues you pick |
| `/design-review` | looks for design problems in the modules you pick; rechecks the open design issues | you | backlog issues, and rules for what stays as it is |
| `/retro` | looks at how a session went and suggests improvements to the prompts, checks and settings | you, in its own session | `agents/retros/<slug>.md`, if you want to keep it |
| `/setup-workflow` | fits the workflow to the project; can be run again | you | `agents/workflow.toml`, `agents/project.md`, the architecture card |
| `/map-project` | writes the cards of the modules you pick; can be run again | you | `agents/docs/<module>.md`, the card index, glossary terms you approve |
| `grilling` (hidden helper) | how to interview: rounds, recommended answers | the Engineer | nothing |
| `domain-modeling` (hidden helper) | how to settle terms and record hard decisions; has `GLOSSARY-FORMAT.md` | the Engineer | `GLOSSARY.md`, `decisions.md` |
| `codebase-design` (hidden helper) | the vocabulary for judging a design; has `DEEPENING.md` and `DESIGN-IT-TWICE.md` | `/design-review` | nothing |

A **hidden helper** is loaded by another skill. You never need to start one, and Claude Code leaves it out of the `/` menu.

## 4. When it stops

The Orchestrator stops when it needs a decision from you.

| It says | Do this |
| :--- | :--- |
| An Implementer **stopped** | Read the newest `tasks/NN-report-K.md` and its open questions. Decide, and tell the Orchestrator. |
| A commit was **refused twice** | Read the report and the `FAIL` line. Have the report or the task fixed, then say "continue". |
| A review fix **contradicts a decision** | Decide which of the two holds, then say "continue". |
| A **permission** was refused | Decide whether the action is fine. Allow it or do it yourself, then say "continue". |
| `finish` **failed again** after its fix task | Read its last lines; usually it is a test. Fix it or ask for a fix, then say "continue". |

A security finding is told to you at once, but does not stop the work.

**To resume** `/orchestrate` after a usage limit, a crash or a closed window, open a new session and paste the Engineer's prompt again: `/orchestrate <slug>` in the same folder, or `/orchestrate <slug> in <full path>` for a session in a worktree (`git worktree list` shows the path). It continues from `progress.md`, and an unfinished task goes on from the changes that are already there.

**An interrupted `/engineer`:** reopen that session if you can. If it is gone, open a new one in the same folder, name the slug and point it to `agents/sessions/<slug>/decisions.md`: every settled answer is there.

Messages of the scripts you may see:

| Message | Do this |
| :--- | :--- |
| `no [[test]] step in agents/workflow.toml` | Run `/setup-workflow`, or add the step by hand. |
| `... is out of date; run ai.py sync` | Run `ai.py sync` and commit the files it writes. |
| `no tests matched the filter` | The filter is wrong, or the test does not exist yet. |
| `gh ... failed; the branch is pushed, run finish again` | Check `gh auth status` and the network, then say "continue". |
| `Nothing was pushed: PR ... is MERGED` | The branch is finished. Follow the steps in the message to move the new commits to a new branch. |

The full output of a check is in `agents/scratch/logs/<command>.log`.

## 5. The backlog

Design problems, bugs and ideas that wait for a decision are in `agents/backlog/`, one file each. [`backlog/README.md`](./backlog/README.md) shows the shape of a file.

- **Add one:** tell any session "add this to the backlog". The Orchestrator adds what the review found beyond the session's own work; the PR lists those under "Added to the backlog".
- **List them:** `ai.py backlog`. It warns when a file that an issue names is gone.
- **Work on one:** `/engineer agents/backlog/<file>`. The questions in the issue are its first questions to you. `finish` moves the settled issue to `agents/archive/backlog/`.
- **Fix a small one** in a normal session: the agent runs `ai.py backlog done <file>` and commits the move with the fix.
- **Leave one as it is:** say why. The reason becomes a rule in `CODING_STANDARDS.md` or in the module card, so no review reports it again. Then the issue is archived.
- **Clean up and find more:** `/design-review`. You pick the modules. It rechecks their design issues, looks for new problems and asks which ones to keep. It changes no code.

## 6. Where things are

| Path | What |
| :--- | :--- |
| `AGENTS.md` | what every agent reads first; keep it short |
| `GLOSSARY.md` | the terms of the project |
| `CODING_STANDARDS.md` | the rules for code, which reviews check |
| `agents/project.md` | facts and rules of this project: stack, UI language, what never to do or read |
| `agents/workflow.toml` | models, commands and settings |
| `agents/docs/` | module cards; `agents/docs/README.md` is the index |
| `agents/prompts/roles/`, `agents/prompts/skills/` | the source of every role and skill; a skill is a folder with a `SKILL.md` |
| `agents/sessions/<slug>/` | a running session: decisions, notes, spec, tasks, reports, reviews, progress |
| `agents/archive/` | finished sessions and settled issues; agents do not read it |
| `agents/backlog/` | open issues |
| `agents/retros/` | saved retros |
| `agents/scratch/` | throwaway files and logs; Git ignores it, and you can empty it at any time |
| `agents/examples/ci.yml` | an example for CI, to copy to `.github/workflows/` |
| `scripts/ai/` | `ai.py` and its modules |
| `.claude/`, `.agents/` | the generated agents and skills of Claude Code and Antigravity; commit them, do not edit them |
| `.githooks/pre-push` | the optional push hook |

## 7. Changing things

### Models

The table `[models]` at the top of `agents/workflow.toml` has one row per role. Change a value, run `ai.py sync`, commit the changed files and open a new session. `sync` refuses a wrong name and lists the right ones.

```toml
planner = { claude = "opus, high", antigravity = "inherit" }
```

- **`claude`** is `"<model>, <effort>"`. The model is `opus`, `sonnet`, `haiku`, `fable` or a full name such as `claude-opus-5-6`. The effort is `low`, `medium`, `high`, `xhigh` or `max`.
- **`antigravity`** is only a model: `flash` or `pro`. Antigravity has no effort for subagents.
- **`session`** means: what you picked when you started the session. It works for the model and for the effort. For a model, `inherit` means the same.

In Claude Code, `/engineer` and `/orchestrate` switch to the model and effort of their row by themselves. Where the row says `session`, your own choice counts: the Engineer runs on the model you started with.

In Antigravity, a skill cannot choose its model, so the rows `engineer` and `orchestrator` must say `session` there. Pick the model yourself when you start the session:

- For `/engineer`, pick a strong one. The Planner inherits it.
- For `/orchestrate`, pick the model you want for **medium tasks**. `implementer-medium` inherits the model of the session, and medium is the normal effort of a task. So a cheap model for the session is also a cheap model for that code. Low and high tasks have their own model in the table.

The Planner gives each task its effort. You see it in the task table and can change it before you approve.

### Commands

The project's own commands are the steps `[[install]]`, `[[check]]`, `[[build]]`, `[[test]]` and `[[smoke]]` in `agents/workflow.toml`. The comments there explain every key. After a change, run `ai.py config`, then `ai.py verify`. A command does not go through a shell: put one with a pipe or `&&` into a script and run the script.

### Other settings in `agents/workflow.toml`

| Setting | What it does |
| :--- | :--- |
| `tools` | the tools `sync` generates for: `claude`, `antigravity` or both; run `sync` after a change |
| `default_base` | the branch that sessions start from and open their PR into |
| `folders` under `[product]` | a task that changes something here needs `verify`, not only `check`; an empty list means everything outside `agents/` |
| `generated` under `[product]` | files a review sees only in the statistics |
| `max_bytes` under `[docs]` | the largest size of `AGENTS.md` and of a module card |
| `roots` under `[docs]` | the folders that a path in a card may start from |

### Project rules

- A fact or rule every role needs, such as "never call the paid API", goes into `agents/project.md`.
- A rule for code goes into `CODING_STANDARDS.md`. If a linter can check it, add a `[[check]]` step instead.
- What someone must know about one module goes into its card in `agents/docs/`.

Agents read these files directly, so no `sync` is needed.

### Prompts

Edit the file in `agents/prompts/`, run `ai.py sync` and commit both. Never edit the generated files in `.claude/agents/`, `.claude/skills/`, `.agents/agents/` or `.agents/skills/`: `sync` overwrites them, and `check` fails when they differ from their source.

After a session that went badly, run `/retro`. It says which file to change.

### The `ui-checker`

It is off at first; then the click-through checklist of a spec goes into the PR for you. To switch it on, for Claude Code only:

1. Under `[ui-checker]` in `agents/workflow.toml`, set `enabled = true`.
2. Set `servers` to the names of the app's servers in `.claude/launch.json`, and `screen` to the size of your screen.
3. Run `ai.py sync` and commit.

### The push hook

`.githooks/pre-push` refuses a push to a branch whose latest PR is merged or closed, because those commits would reach no PR. It is off until you switch it on, once per clone:

```
git config core.hooksPath .githooks
```

Git then uses only that folder, so move your other hooks there first. The hook lets a push through when `uv` is not installed or GitHub cannot be asked. It blocks the push when `uv` is there but cannot start Python; repair `uv` in that case. To push once without the hook, use `git push --no-verify`. To switch it off, run `git config --unset core.hooksPath`.

### CI

Copy `agents/examples/ci.yml` to `.github/workflows/` and add the project's toolchain at the marked place. It runs the same checks as the agents.

## 8. All commands of `ai.py`

You rarely need them: the agents run them. Useful for you are `verify`, `sync`, `backlog`, `costs` and `config`. `ai.py <command> --help` shows every option.

| Command | What it does | Who runs it |
| :--- | :--- | :--- |
| `check [--filter <expr>]` | checks the links in the docs and the generated prompts, then runs every `[[check]]` step | agents, CI, you |
| `build` | runs the `[[build]]` steps | agents, CI, you |
| `test [--filter <expr>]` | runs every `[[test]]` step | agents, CI, you |
| `smoke` | runs the `[[smoke]]` steps, the slow end-to-end checks | `finish`, CI, you |
| `verify [--filter <expr>]` | `check`, `build` and `test`; stops at the first that fails | agents before each commit, you |
| `docs [--links-only \| --size-only]` | checks the links and the size of `AGENTS.md` and the module cards | agents, CI, you |
| `sync [--check]` | generates the agents and skills from `agents/prompts/`; `--check` only lists what is out of date | you, after a change of a prompt or model |
| `config` | checks `agents/workflow.toml` and counts its steps | you, after a change there |
| `backlog` | lists the open issues; `backlog done <file>` archives one | agents, you |
| `costs <id or .jsonl file>` | shows what each run of a session cost in tokens | `/retro`, you |
| `review-diff [--base <ref>] [--path <path>] [--stat-only]` | prints a change for a review; without `--base` the uncommitted changes | `/code-review` |
| `start-task <slug> <NN> [--stopped]` | marks a task as in progress, or as stopped, and counts the attempts | the Orchestrator |
| `task-context <slug> <NN>` | prints the branch, the task and the code it starts from | the Implementer |
| `digest <slug> [--full]` | prints the outline of the spec and the status of each task | the Planner, the Plan Checker, the Orchestrator |
| `commit-task <slug> <NN or plan>` | checks the report of a task, then commits; `plan` commits the plan | the Engineer, the Orchestrator |
| `finish <slug> [--base <branch>]` | runs every check, archives the session, pushes and opens the PR | the Orchestrator |
| `pre-push` | the check behind the push hook | Git |

When several steps take a filter, name the step: `--filter <step>=<expr>`.
