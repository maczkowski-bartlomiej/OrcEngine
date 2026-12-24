# Backlog

Design problems, bugs and ideas that wait for a decision, one file each. `uv run --no-project scripts/ai/ai.py backlog` lists them and warns when a file named under `## Where` is gone.

## File name

`<type>-<slug>.md`, without a number. The type is `design`, `bug` or `idea`; the slug says in a few words what the issue is about: `design-order-sorting.md`.

## File shape

```markdown
# <title: the problem in one sentence>

Type: <design, bug or idea>
Modules: <module>, <module>
Found: <date>, session <slug>

## Problem

<What is wrong or missing, and when someone notices it.>

## Where

- `<path/to/file>`: `<symbol>`

## Cost

<What it costs to leave it as it is.>

## Decide

- <An open question for the human.>
```

- The date is written as `2026-01-15`.
- `## Where` names the file and the symbol, never line numbers: they are wrong after the next edit.
- Write a path from the root of the project, in backticks and with a slash (`./setup.py` for a file in the root). Only such paths are checked.

## Example

`design-order-sorting.md`:

```markdown
# Orders sort differently in the app and in the export

Type: design
Modules: orders, export
Found: 2026-01-15, session order-filters

## Problem

The order list sorts by date and then by number. The export sorts by date only, so orders of the same day come out in another sequence than on the screen.

## Where

- `src/orders/list.py`: `sort_orders`
- `src/export/rows.py`: `build_rows`

## Cost

Users compare the two by hand. Every change to the sorting has to be made twice, and one of the two is easily forgotten.

## Decide

- Should the export always use the sorting of the app?
- If so, which module owns the sorting?
```

## Work on an issue

Start `/engineer agents/backlog/<file>`. The questions under `## Decide` become its first questions to you.

## Archive an issue

A settled issue moves to `agents/archive/backlog/`; it is not deleted.

- **Settled in a session:** the Engineer writes a line `Backlog: <file>` in the session's `decisions.md`, and `ai.py finish` moves the file.
- **Settled in a normal session:** run `uv run --no-project scripts/ai/ai.py backlog done <file>`, then commit the move together with the change.

## Leave it as it is

When the decision is to change nothing, first write the reason as a rule in `CODING_STANDARDS.md` or in the module card, for example "these two lists are separate on purpose". Reviews read both, so the issue is not reported again. Then archive the file.
