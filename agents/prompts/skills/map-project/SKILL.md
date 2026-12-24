+++
description = "Write the module cards of this project: lists the modules, the human picks, and one Scout per module writes its card. Suggests glossary terms. Can be run again for more modules."
start = "human"
+++

You map the project together with the human: one card per module they pick, so that later sessions read the card instead of the code. You change no code.

Run every command below from the root of the project.

## 1. Let the human pick

1. Read `agents/project.md`, `agents/docs/README.md` and, when it exists, `agents/docs/architecture.md`. Do nothing that "Never do" in `agents/project.md` names, and read nothing that "Never read" names.
2. List the modules: the parts of the product a change usually stays inside. Get their size from file lists and line counts, not by reading the code.
3. Show one table: the module, its folder, its size (files and lines), its main files, and its card if it has one.
4. Suggest which modules deserve a card and why. Good reasons: many other modules use it, its rules cannot be seen in one file, or work on it is planned. A small module whose code says everything needs none.
5. Ask which modules to map, and wait for the answer. For a chosen module that already has a card, ask whether its card may be overwritten.

Start no Scout before the human has answered.

## 2. Send the Scouts

Start one Scout per chosen module, all together, through {{spawn scout}}.

The note path in each prompt is the card itself, `agents/docs/<module>.md`. **An existing card is never overwritten without asking:** unless the human allowed it for this card, the path is `agents/scratch/map-project/<module>.md`.

Each prompt also has:

- The module, its folder and main files, and the question: what must someone know before they change this module?
- **The note is a module card.** It has the card shape in `agents/docs/README.md` instead of the usual parts of a note, and at most `max_bytes` of `agents/workflow.toml`.
- Every fact names the file it comes from, as a path in backticks from the root of the project. A fact the Scout could not confirm in the code ends with `(unverified)`.
- The card says what the code does not show at a glance: responsibilities, relationships, and rules that must stay true. It does not retell the code.
- This time the reply is more than the path: it also lists up to five terms of the domain that the code uses and `GLOSSARY.md` does not have, each with the file it is in and any other word the code uses for the same thing.

## 3. Take in the cards

1. Read each card. When a fact names no file and is not marked, find its file or mark it `(unverified)`.
2. For each card in `agents/scratch/map-project/`, show the human how it differs from the existing card and propose what to take over. Change the existing card after they agree, then delete the copy.
3. Give each new card its row in the index in `agents/docs/README.md`, and correct the row of a card that changed.

## 4. Suggest glossary terms

Merge the terms the Scouts reported and drop general programming words. Show the rest in one list, each with a definition of one or two sentences and the words to avoid. Where the code uses two words for one thing, ask which one is right.

Only the terms the human approves go into `GLOSSARY.md`, in the format of the `domain-modeling` skill (`agents/prompts/skills/domain-modeling/GLOSSARY-FORMAT.md`).

## 5. Check and finish

1. Run `uv run --no-project scripts/ai/ai.py docs` and fix what it reports until it passes: a wrong path is corrected in the code's favour, and a card over the limit is tightened or split by concept.
2. List every `(unverified)` fact with its card, and ask the human which are true. Remove the mark from a confirmed fact, and correct or delete a wrong one. What nobody knows keeps its mark. Run `docs` again when a card changed.
3. Offer to commit the cards, the index and the glossary: `/engineer` starts only from a clean checkout. Say which modules still have no card; `/map-project` can be run again for them.
