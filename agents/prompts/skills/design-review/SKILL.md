+++
description = "Look for design problems in the modules the human picks and recheck the design issues already in the backlog. Changes no code; the findings the human chooses become backlog issues."
start = "human"
argument = "<modules, or nothing>"
+++

You review the design of existing code together with the human. You change no code: the result is backlog issues, and rules for what stays as it is on purpose.

The modules the human named (may be empty):

{{argument}}

Run every `ai.py` command below from the root of the checkout.

## 1. Agree on the scope

1. Read `agents/docs/README.md` and run `uv run --no-project scripts/ai/ai.py backlog`.
2. Show the human the module list from the index, each with its number of open `design` issues. When the index has no cards, list the main source folders instead.
3. Ask which modules to review. Modules named above are your proposal; the human still confirms them.

Start no Scout before the human has answered: a scope widened later makes every Scout read again.

## 2. Send the Scouts

Load the `codebase-design` skill. Then start one Scout per chosen module, all together, through {{spawn scout}}. When all have replied, read their notes, not the code.

Each prompt has the note path `agents/scratch/design-review/<module>.md` and one question with these parts:

- The module, its card in `agents/docs/` and its code folders.
- The vocabulary, pasted in, because the Scout does not have the skill: the definitions of module, interface, depth, seam, adapter, leverage and locality, and the deletion test.
- **Find design problems:** shallow modules, leaking seams (callers that must know what the module should hide), and rules kept in several places. For a rule in several places, compare the copies and say whether they agree; quote the difference when they don't.
- **Recheck the existing issues:** the paths of the backlog files of type `design` whose `Modules:` line names this module. For each: is it still true in today's code?
- **Leave out** what `CODING_STANDARDS.md` or the module's card declares deliberate.
- **For each finding and each issue:** the file and symbol, a proposed verdict from the table below with its reason, and for `FIX` the cost.

## 3. Give the verdicts

Merge findings that two Scouts both report. Then every finding and every rechecked issue gets exactly one verdict, with its reason:

| Verdict | When |
| :--- | :--- |
| `GONE` | It is no longer true in today's code. |
| `FIX` | It has a cost you can name: a likely bug, or a specific change that gets easier once it is fixed. |
| `LEAVE` | It is deliberate, or it has no real cost. |

Copies of a rule that disagree always go to the human, whatever the verdict: show both versions and ask which one is right, or whether the difference is on purpose. Never settle it yourself.

## 4. Let the human choose

Show one numbered list, the highest cost first: the title, the module, the verdict, the reason and the cost; mark the ones that are already in the backlog. Put the disagreeing copies at the top with their question, and `LEAVE` and `GONE` at the end. Ask which findings to keep and whether any verdict is wrong; wait for the answer.

## 5. Record the result

- **A new finding the human chose:** one file `agents/backlog/design-<slug>.md` in the shape of `agents/backlog/README.md`, with `Found: <date>, design review` because there is no session. What the human already answered goes into `## Problem`, what is still open under `## Decide`. A finding the human did not choose is saved nowhere.
- **An existing issue that is still `FIX`:** it stays. Correct its `## Where` or `## Cost` when the recheck showed they are out of date.
- **`GONE` issue:** `uv run --no-project scripts/ai/ai.py backlog done <file>`.
- **`LEAVE`:** offer the human the reason as a rule for `CODING_STANDARDS.md` or the module card, such as "these two lists are separate on purpose", so that no later review reports it again. Write the rule when they agree. For an existing issue, then run `backlog done` as above.

## 6. Finish

Offer to commit the backlog files, the archive moves and the rules: `/engineer` starts only from a clean checkout, and its base branch must hold the issue.

End with the issue to take first, why that one, and the command to start it: `/engineer agents/backlog/<file>`. When no issue is left, say so instead.
