# Standards review: demo-layer-base

## Must fix

1. `TestProject/source/CirclesTest.cpp:15-16` (likewise `RectanglesTest.cpp:15-16`, `SpritesTest.cpp:16-18`): the grid locals are named `shape`, and the rewritten `m_grid.add(std::move(shape), ...)` lines carry the name into `LabeledGrid`, whose own term is `drawable`. Rule: `CODING_STANDARDS.md` "Language": names in the code never use a term `GLOSSARY.md` lists under `_Avoid_`; "Drawable" lists `Shape`. For the sprites especially, rename to `sprite` (and `circle`, `rectangle`), or to `drawable`.

## Fix now

None.

## Backlog

None.
