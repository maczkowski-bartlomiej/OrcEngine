# AGENTS.md

OrcEngine is a modular 2D game engine in C++20 (OpenGL 4.6, GLFW, FreeType, FMOD Studio) with C# scripting on .NET 10. `OrcEngine/` is the engine, `OrcEngine.Scripting/` its C# SDK, `TestProject/` the demo that shows and checks the features.

A feature or a larger change starts with `/engineer`. A bug fix or a small tweak is done in a normal session.

## Read

- [`GLOSSARY.md`](./GLOSSARY.md): the project's terms.
- [`CODING_STANDARDS.md`](./CODING_STANDARDS.md): before you write or review code.
- [`agents/project.md`](./agents/project.md): stack, what never to do or read, tests, logs.
- **Module cards:** read the index [`agents/docs/README.md`](./agents/docs/README.md), then only the cards your work touches. A change that makes a card untrue updates that card in the same commit, in every session.

## Commands

Run `uv run --no-project scripts/ai/ai.py <command>` from the root of the project and require exit code `0`.

| Command | When |
| :--- | :--- |
| `check` | After each batch of edits |
| `build` | When you need only the build; `verify` includes it |
| `test` | Runs the demo for a few seconds; it needs a build |
| `verify` | Before each commit: `check`, `build`, `test`; stops at the first failure |
| `docs` | After a change to this file or a module card: links, paths and size |
| `backlog` | To list the open issues |
| `costs <session id or .jsonl file>` | When the human asks what a session cost |

The other commands of `ai.py` belong to the agent workflow; do not run them by hand. The project's own commands are in `agents/workflow.toml`.

## Backlog

- "Add this to the backlog" means: write one file `agents/backlog/<type>-<slug>.md`. The type is `design`, `bug` or `idea`; the shape is in [`agents/backlog/README.md`](./agents/backlog/README.md).
- An issue fixed in a normal session: run `ai.py backlog done <file>` and commit the move together with the fix.

## Rules

- When several designs or libraries are possible, or a requirement is unclear, show the options with their trade-offs and ask before you write code.
- Keep a change small and delete the code it makes obsolete. Reusable features go into `OrcEngine/`, demos and checks into `TestProject/`.
- Edit files with the editor tool, never with `sed` or an inline script.
- Text that is not ASCII goes to other programs through a UTF-8 file in `agents/scratch/`: `git commit -F <file>`.
- Read source by line ranges; never print a file of more than about 300 lines as a whole.
- Do not pipe the output of `ai.py` into `tail` or a similar filter: the pipe hides the exit code. The full output is in `agents/scratch/logs/<command>.log`.
- Ad-hoc scripts are Python, stored in `agents/scratch/` and run with `uv run --no-project <file>.py`. If `uv` is not found, stop and ask the human to install it.
- A bug in `ai.py` goes to the backlog. Until it is fixed, run the plain commands from `agents/workflow.toml`.
