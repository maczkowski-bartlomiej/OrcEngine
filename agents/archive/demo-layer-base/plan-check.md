findings

| Spec item | Task · test |
| :--- | :--- |
| `TestLayer` in `TestProject`; `Menu` derives from it, `LayerSwitchCheck` does not | 03 · Done when (`public orc::GameLayer`, `LayerSwitchCheck` unchanged) |
| Title, log line, scene, navigation, menu in the base; clear color `(25, 25, 25, 255)` | 03 · ring wraps around, tour in `LAYER_NAMES` order, Done when (searches, color) |
| The hooks are `final`; a layer fills in only update, draw, GUI | MISSING for `final` (only in 03 Change; no Done when or test states it) |
| Name passed once; a name missing from `LAYER_NAMES` stops the demo at startup | 03 · missing name is fatal, tour in `LAYER_NAMES` order |
| Only order, the nine names, `ScriptTest` in the ring, wraps both ways; `Menu` not first | 03 · tour, ring wraps around, Done when (cards), Smoke Test (5 updates) |
| Shared grid, 11 + 12 + 6 cells, label 55 px above, shapes, labels, lines | 04 · 29 cells, pictures as the base, Done when |
| Origins set after scale, before rotation; `add` uses half the global size | 04 · pictures as the base |
| `createGridLabel` replaces `createShowcaseLabel` | 04 · Done when |
| Three bus panels from one function | 05 · Done when (one slider, "Pause", "Is paused") |
| Six play buttons from one table | MISSING (05 Done when checks labels and paths, not that one table makes them) |
| Audio titles, labels, paths, order, "Play not existing event" stay | 05 · Done when; 06 · final pictures |
| `CameraTest` 250 px/s, pi/4 rad/s, zoom `1.1^scroll`; one step up shows 1.100000 | 06 · Tests (human), Done when |
| One scroll step down brings back 1.000000 | MISSING (06 Tests names only the step up to 1.1) |
| Q counterclockwise, E clockwise; `ScriptTestScript` swaps signs | 06 · Tests (human), Done when |
| Help line "E - rotate clockwise" | 06 · Done when |
| "Black + Negative Border" uses `-0.2f`, no border | 04 · Done when, pictures as the base |
| `player.xml`, `copperplate.ttf` deleted; `animations.xml` stays; no `AllowUnsafeBlocks` | 02 · Done when |
| `getenv` stays, C4996 silenced for that use, MSVC only, comment, no unknown pragma | 01 · no C4996, Done when |
| Module cards: test-project, rendering, smoke-test, `player_animation` line | 02, 03, 04 · Done when |
| Base and final pictures of nine layers; only the listed differences | 01 · base pictures; 06 · final pictures |
| Smoke Test and `verify` pass; `smoke.py` unchanged | every task · Smoke Test; 03 · Done when |
| Hand checks: audio buttons, panels; camera keys, wheel | 05 · Tests; 06 · Tests |

Contradictions (checks 2 and 3): none found.
