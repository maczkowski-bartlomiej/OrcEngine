# 04 · Card Keeper

Session: deferred-layer-switch · Effort: low · Blocked by: none

## Why

- agents/docs/engine.md:1 4746 bytes, limit 4096
- agents/docs/test-project.md:1 4776 bytes, limit 4096

## Read first

- `agents/docs/engine.md` lines 1-48 (edit): whole file; split or tighten it
- `agents/docs/test-project.md` lines 1-44 (edit): whole file; split or tighten it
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
