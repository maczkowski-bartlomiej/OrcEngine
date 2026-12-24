# 06 · Card Keeper

Session: picture-check · Effort: low · Blocked by: none

## Why

`agents/docs/smoke-test.md:1 5262 bytes, limit 4096`

## Read first

- `agents/docs/smoke-test.md` lines 1-32 (edit): whole file; split or tighten it
- `agents/docs/README.md` (edit): the card index

## Change

- Split each card that is too large by concept into a new card, or tighten its wording, keeping every fact, path and link.
- Add each new card to `agents/docs/README.md`.

## Tests

None (docs).

## Done when

- `uv run --no-project scripts/ai/ai.py docs --size-only` and `uv run --no-project scripts/ai/ai.py check` exit 0.

## Test filter

None: `check` only.

## Stop if

- A card cannot be split without dropping a fact.
