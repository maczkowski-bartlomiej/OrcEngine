findings

| Spec item | Task · test |
| :--- | :--- |
| Within tolerance no lines; 48 pass, 49 fail; off by 8 equal, off by 9 differs | 04 · equal, 48_pixels, 49_pixels, off_by_8, off_by_9 |
| `312 pixels ... 48 are allowed`, three paths relative to the root | 04 · 312_pixels, relative_paths, one_layer_three_paths |
| Other size 1024x768 / 800x600: error, reference and new, no difference picture | 04 · other_size |
| `note: ... not approved yet ...`; exit 0, layer named | 04 · no_reference; 05 · No Reference Picture |
| Not Windows: `note: pictures not compared: the Reference Pictures were made on Windows. New pictures: <folder>` | MISSING: 04 · not_windows names only one `note: ` line with "not compared", not this text |
| `saved no picture` (every platform); old pictures deleted | 04 · missing_picture; 05 · Missing picture |
| `FooTest ... LAYERS in scripts/pictures.py does not name it` | 04 · unlisted_picture |
| Changed shape: `ai.py test` fails, that layer only, three paths | 05 · Changed shape (runs `smoke.main()` from scratch), Missing picture (`ai.py test` fails) |
| Two runs without change do not differ; limits 8 and 48 checked | 05 · Two runs in a row, Limits |
| Fixed 1/60 s and mouse point every frame; setting off by default | 02 · Tests, Done when |
| Capture in OrcEngine, own framebuffer, PNG, via `LayerContext::pictureCapture`; C++ only | 03 · Six pictures, Format; Out of scope (no binding) |
| Window pixels never read; captured frame reaches the window | 03 · Done when; spec checklist |
| After `renderScripts`, without ImGui; RGB without alpha | 03 · Content, Format |
| Six layers, one picture each, last frame of second visit | 03 · Six pictures, Last frame of the second visit |
| Only human approves: typed confirmation, real terminal, "Never do" | 04 · approve_* cases, manual run, Done when |
| References committed in `TestProject/reference/`, starts with README | 04 · Done when |
| `notes` regex per step, printed also on a pass | 01 · four hand checks; 05 · No Reference Picture |
| Pillow declared in both scripts | 04 · picture_cases; 05 · No Reference Picture |
| No unit tests | 04 · Tests, Done when |
| No task approves; human approves before merge, PR lists command | 05 · Done when |

Contradictions (checks 2 and 3): none.
