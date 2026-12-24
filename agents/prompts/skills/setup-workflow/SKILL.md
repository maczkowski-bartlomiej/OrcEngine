+++
description = "Fit the freshly installed agent workflow to this project: merge the installer's conflicts, fill agents/workflow.toml and agents/project.md, write the architecture card and prove the checks. Safe to run again."
start = "human"
+++

You fit the agent workflow to this project together with the human. You change the workflow's own files and nothing in the product: a check that fails because of the project is shown, not fixed.

Find out yourself what the files can tell you, and ask only about the rest. Show a proposal before you write it, and write it when the human agrees.

**On a second run,** everything already filled in stays. Compare it with the project as it is today, propose only the differences, and skip a step that has nothing to do.

Run every command below from the root of the project.

## 1. Check the tools

Run `git rev-parse --show-toplevel`, `gh auth status` and `uv --version`. When a program is missing, `gh` is not logged in, or the project is not the root of a Git repository, say what is missing and how to fix it, and stop.

## 2. Merge the conflicts

The installer never overwrites a file. Where the project had its own, the template's version is in `agents/scratch/install-conflicts/`, under its name in the template: `dot-x` stands for `.x`, and `X.template.md` for `X.md`. For each file there:

1. Compare it with the project's file and show the human what the template adds.
2. Propose a merge that keeps the project's own content. `AGENTS.md` has the size limit of a module card (`max_bytes` in `agents/workflow.toml`): facts and rules that do not fit there move to `agents/project.md` or `CODING_STANDARDS.md`.
3. Write the merge after the human agrees, then delete the copy. When they do not agree, keep both files and name the open conflict at the end.

When the project has a `CLAUDE.md` that does not load `AGENTS.md` yet, propose the line `@AGENTS.md` in it.

When the conflicts are done, run `uv run --no-project scripts/ai/ai.py sync`. It names each file in `.claude/` and `.agents/` that it kept because it is the project's own; ask the human whether to rename or delete such a file.

## 3. Fill `agents/workflow.toml`

Look at the build files, the CI jobs, the test folders and the README. The commands CI runs are the best evidence of what works. The comments in `agents/workflow.toml` explain every key. Propose:

- **Steps:** `[[install]]`, `[[check]]` (lint, types, format), `[[build]]`, `[[test]]` and `[[smoke]]` (slow end-to-end checks). Typical sources are the scripts in `package.json`, a `Makefile`, `pyproject.toml` or `Cargo.toml`. A command does not go through a shell: one that needs a pipe, `&&` or a variable goes into a script that the step runs. Leave out a kind the project has no command for, except `[[test]]`: `test` and `verify` fail without one, so tell the human when the project has no tests.
- **`errors`:** a regex for the lines worth reading when the step fails. Without it the last lines are printed.
- **`[product]`:** `folders` with the product's code and tests, and `generated` with the files nobody reads in a review.
- **`[workflow]`:** `default_base`, the branch that finished work goes into, and `tools`, the tools the human uses.
- **`[models]`:** show the table and ask whether to change a row; the shipped values are a good start.

For each test step whose runner can select tests, fill `filter` and `no_tests` from what the runner prints, never from memory:

1. Run the step's plain command once with a filter that matches nothing, such as `no_such_test_zzz`, and once with a filter that matches one real test.
2. Take `no_tests` from the first output: a text that the second output does not have. A pattern such as `0 tests` also matches `10 tests`, so anchor it.
3. When one command runs several test projects and the runner reports "no match" per project, a filter for one project would fail on the others. Make one step per test project.

Write the file after the human agrees, then run `uv run --no-project scripts/ai/ai.py config`, which checks it.

## 4. Fill `agents/project.md`

Propose the text of every section from what you found. Ask only about what the code cannot say, in one message:

- the language of the texts a user sees;
- what an agent must never do, paid calls above all;
- folders with large data, and files that are not worth reading.

A section with nothing to say keeps `None.`.

## 5. Ask about the optional parts

Ask about all three in one message; each is off until the human wants it.

- **`ui-checker`:** a role that checks UI changes in the browser, in Claude Code only. For a project with a UI: set `enabled = true` under `[ui-checker]`, `servers` to the names in `.claude/launch.json`, and `screen` to the size of the human's screen.
- **CI:** `agents/examples/ci.yml` is an example that runs the workflow's checks on each PR. Adapt it to the project's setup steps and copy it to `.github/workflows/`; when the project has CI already, propose what to add to it.
- **Push hook:** `.githooks/pre-push` refuses a push to a branch whose PR is already merged or closed. The human switches it on with `git config core.hooksPath .githooks`, once per clone. First look at `git config core.hooksPath` and the hooks in `.git/hooks`: Git then uses only the new folder, so existing hooks must move there or the hook stays off. On Windows the human also runs `git add .githooks/pre-push` and `git update-index --chmod=+x .githooks/pre-push`, so that it can run on other systems; the second command fails on a file Git does not track yet.

## 6. Write the architecture card

Draft one card, `agents/docs/architecture.md`, in the card shape of `agents/docs/README.md`: the parts of the project, how they depend on each other, where a request or a job enters, where data is stored. Read the code for it. Every fact names the file it comes from, and an uncertain one ends with `(unverified)`. Stay under `max_bytes`.

Show the card to the human and correct it with them. Then add its row to the index in `agents/docs/README.md`. When the card exists already, show the differences and change it only after the human agrees.

Write no other card, and leave `GLOSSARY.md` as it is: `/map-project` and `/engineer` fill them.

## 7. Prove the settings

Run each command once, in this order, and require exit code `0`:

```
uv run --no-project scripts/ai/ai.py sync
uv run --no-project scripts/ai/ai.py verify
uv run --no-project scripts/ai/ai.py smoke
uv run --no-project scripts/ai/ai.py docs
```

- **A failure caused by the settings** (a wrong command, folder, regex or path): fix it and run that command again.
- **A failure of the project itself** (a failing test, a lint finding, a broken build): show it to the human and leave it. It does not stop the setup, but say clearly that `verify` stays red until it is fixed: no task can be committed before that.

Then prove the filter of each test step that has one: `uv run --no-project scripts/ai/ai.py test --filter <step>=no_such_test_zzz` must fail with `no tests matched the filter`. When it passes, or fails with another text, `no_tests` is wrong: go back to step 3.

## 8. Finish

1. List what was set up, what is still open (conflicts, failures of the project, `(unverified)` facts) and which optional parts are on.
2. Offer to commit the workflow's files, and commit only when the human agrees. Stage them by path, so that no other change of the human's goes along. `/engineer` starts from a clean checkout, and its base branch must hold this commit.
3. Name the next step: `/map-project`, which writes the cards of the modules the human picks.
