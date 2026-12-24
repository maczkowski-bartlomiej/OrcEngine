# 04 · Put the three grids on one LabeledGrid

Session: demo-layer-base · Effort: medium · Blocked by: 03

## Why

`GridItem`, the item list and the draw loop exist three times, and all 29 cells place their label by hand at the same offset. One rectangle cell is called "Black + Negative Border" but sets a positive border.

## Read first

- `TestProject/include/DemoUtilities.hpp` (edit): `drawGrid`, `createShowcaseLabel`
- `TestProject/source/DemoUtilities.cpp` (edit): `createShowcaseLabel` (scale 0.25, top-centred)
- `TestProject/source/CirclesTest.cpp` (edit): constructor with 11 cells, `update`, `draw`; header: `GridItem`, `m_items`, `m_circle11`
- `TestProject/source/RectanglesTest.cpp` (edit): constructor with 12 cells, `update`, `draw`; header: `m_rectangle4`
- `TestProject/source/SpritesTest.cpp` (edit): constructor with 6 cells, `update`, `draw`; header: `m_sprite4`
- `OrcEngine/include/Orc/Graphics/Transformable.hpp` lines 15-40 (read): `setOrigin`, `setScale`, `setRotation`, `getPosition`
- `agents/docs/test-project.md` lines 7-12 (edit): the helpers line

The three headers in `TestProject/include/` change too.

## Callers

- `createShowcaseLabel` (renamed to `createGridLabel`): 11 calls in `CirclesTest.cpp`, 12 in `RectanglesTest.cpp`, 6 in `SpritesTest.cpp`; all replaced by one call in `LabeledGrid.hpp`. Also `agents/docs/test-project.md` line 10.
- `drawGrid`: `draw` in `CirclesTest.cpp`, `RectanglesTest.cpp`, `SpritesTest.cpp`; all replaced by one call in `LabeledGrid.hpp`.
- `GridItem`, `m_items`, `m_circle11`, `m_rectangle4`, `m_sprite4`: only in the header and source of their own layer.

## Change

`TestProject/include/LabeledGrid.hpp` (new), in `namespace demo`:

```cpp
template <typename T>
class LabeledGrid
{
public:
	explicit LabeledGrid(orc::Ref<orc::Font> font);

	// Scale the drawable before, because this puts its origin in the middle of its global size; rotate it after, because
	// a rotation makes that size larger. The reference is valid until the next add.
	T& add(T drawable, std::string_view label);

	T& getDrawable(size_t index);

	void draw(orc::Renderer& renderer) const;
	...
};
```

- `add`: sets the origin to `getGlobalRect().getSize() / 2.0f`, puts the label at `getPosition() + (0, -55)` with `createGridLabel`, and stores both in one cell.
- `draw`: each cell's drawable and then its label, in the order they were added; then `drawGrid`.
- The type has no knowledge of circles, rectangles or sprites.

`DemoUtilities`: rename `createShowcaseLabel` to `createGridLabel`; same parameters, same body.

The three layers:
- One `demo::LabeledGrid<...>` member instead of `GridItem`, `m_items` and the pointer. The font is still "arial_font".
- Each cell: construct with its position, set scale, texture, border and so on, then `add`. Drop the 29 `setOrigin` calls and the `reserve`.
- Only two cells rotate at construction, both after `add`: "Pink + Border + 45 degrees" (rectangle 10) and "Soldier + Rotated 45" (sprite 3), e.g. `m_grid.add(std::move(shape), "...").setRotation(45.0f)`.
- Scaled before `add`: rectangles 11 (0.5) and 12 (-0.5), and all six sprites (0.5; the sixth -0.5).
- `update` rotates through `getDrawable(<named constant>)`: circle 11 by 45 degrees/s, rectangle 4 by 65, sprite 4 by 45.
- Rectangle "Black + Negative Border": `setBorderThickness(-0.2f)`. The shader then draws no border (`TestProject/shaders/composite2d.frag.glsl`, shape type 1: every texture coordinate lies inside the bounds).
- All other values, labels, texts and the order of the cells stay.

`agents/docs/test-project.md`, helpers line: add `LabeledGrid` (`TestProject/include/LabeledGrid.hpp`) with its rule (scale before `add`, rotate after), rename `createShowcaseLabel`, and say that `drawGrid` is called by the grid.

## Tests

There are no unit tests; these are runs with an expected result. Put the results in the report.

- `Smoke Test`: `verify` passes with all three layers constructed, rotated and drawn.
- `29 cells`: a search for `.add(` finds 11 in `CirclesTest.cpp`, 12 in `RectanglesTest.cpp` and 6 in `SpritesTest.cpp`.
- `pictures as the base`: run `uv run --no-project agents/scratch/capture_layers.py after` (from task 01; the human allowed it) and compare `CirclesTest.png`, `RectanglesTest.png` and `SpritesTest.png` in `agents/scratch/demo-layer-base/after/` with those in `base/`. Allowed differences: the angle of circle 11, rectangle 4 and sprite 4, the missing border of "Black + Negative Border", and the swapped menu buttons Menu and InputTest. Look closely at rectangles 10 to 12 and sprite 3: a wrong origin shows there first.

## Done when

- A search for `GridItem`, `createShowcaseLabel`, `setOrigin` and `reserve` in the three grid layers and `DemoUtilities.hpp` finds nothing.
- `drawGrid` and `createGridLabel` are called only from `LabeledGrid.hpp`.
- `LabeledGrid::add` puts the label at the drawable's x and exactly 55 px above its y (`-55.0f`), and no grid layer sets a label position.
- The cell "Black + Negative Border" in `RectanglesTest.cpp` calls `setBorderThickness(-0.2f)`.
- The helpers line of `agents/docs/test-project.md` names `LabeledGrid` (`TestProject/include/LabeledGrid.hpp`) with its rule (scale before `add`, rotate after) and `createGridLabel`.
- The pictures differ only as listed above.

## Test filter

None: the full suite.

## Out of scope

The hooks of `TestLayer` (task 03), new cells, the grid lines themselves, and `InputTest` and `CameraTest`, which set their own origins.

## Stop if

- A picture differs in any other way and the cause is not an obvious slip.
