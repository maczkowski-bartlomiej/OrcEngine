Give the demo layers one base class, one order and one grid

## Summary

- 01: `std::getenv` stays, and its C4996 warning is silenced for that one use, for MSVC only.
- 02: the unused `player.xml` and `copperplate.ttf` are deleted, and `AllowUnsafeBlocks` leaves the demo's script project.
- 03: all nine Test Layers derive from `TestLayer`, which does the title, log line, clear color, scene, navigation keys and menu. `LAYER_NAMES` is the only order, and `ScriptTest` joins the ring.
- 04: `CirclesTest`, `RectanglesTest` and `SpritesTest` share one `LabeledGrid`; "Black + Negative Border" now really uses a negative border.
- 05: the three bus panels of `AudioTest` come from one function, its six play buttons from one table.
- 06: the camera speed in `CameraTest` no longer depends on the frame rate, and Q/E turn the same way in both camera demos.
- 07: the grid locals are named after their Drawable (review finding).

## Evidence

- `verify` (check, build and Smoke Test) exited 0 in every task.
- No automated test was added: `spec.md` rules that out. The Smoke Test opens every Test Layer but sends no keys or scroll.
- Pictures of all nine layers were taken before the first and after the last layer change. Task 07 came later and only renames locals.
- Review: one Standards finding, fixed in task 07. The Spec review found nothing missing or wrong. It lists five behaviours without an automated test: the order of the layers, the wrap-around of the ring, the stop on an unknown layer name, the camera speeds and zoom in `CameraTest`, and the Q/E direction.

## For the human to check

Start `build/windows-debug/TestProject.exe` from its own folder. The pictures exist only on the PC that ran the session: `agents/scratch/demo-layer-base/base/` and `agents/scratch/demo-layer-base/after/`, one `<layer>.png` each.

- [ ] Pictures of AnimationTest, AudioTest, CirclesTest, SpritesTest, ScriptTest: as the base, except the two swapped menu buttons and the angle of rotating shapes. `AudioTest` also has the "Pause" difference described below.
- [ ] Picture of RectanglesTest: as the base, except that "Black + Negative Border" has no border, the two swapped menu buttons and the angle of the rotating cell.
- [ ] Picture of CameraTest: as the base, except the second help line "E - rotate clockwise" and the two swapped menu buttons.
- [ ] Picture of InputTest: as the base, except the two swapped menu buttons (the soldier's angle and the mouse values differ only if the mouse was over the window).
- [ ] Picture of Menu: the button InputTest is now above the button Menu; the rest as the base.
- [ ] Any layer, Right key nine times: AnimationTest, AudioTest, CameraTest, CirclesTest, InputTest, Menu, RectanglesTest, SpritesTest, ScriptTest, and around again; Left goes the other way.
- [ ] Menu > CameraTest, W/A/S/D: the camera moves 250 px per second, clearly slower than the base.
- [ ] Menu > CameraTest, hold Q, then E: Q turns the picture counterclockwise, E clockwise, 45 degrees per second.
- [ ] Menu > CameraTest, scroll one step up from the start: "Camera info" shows zoom = 1.100000; one step down brings back 1.000000.
- [ ] Menu > ScriptTest, hold Q, then E: Q turns the picture counterclockwise, E clockwise (the base does the opposite).
- [ ] Menu > ScriptTest, W/A/S/D and scroll: as the base.
- [ ] Menu > AudioTest, the buttons SFX 1 to 3 and Music 1 to 3: each plays its own sound, as the base.
- [ ] Menu > AudioTest, the panels "SFX bus control", "Music bus control", "Master bus control": Pause, Resume, Stop and the Volume slider change only their own bus, as the base.
- [ ] Menu > AudioTest, "Play not existing event": the demo aborts, as the base.

From the open questions of task 06:

- Already accepted: in the pictures of `AudioTest`, the "Pause" button is bright blue before and dark blue after. The likely cause is mouse movement during the capture, not the code: the new build also showed the bright button in one of five extra runs. The cause is not confirmed.
- To decide: the throwaway script `capture_layers.py` (in the git-ignored `agents/scratch/`) is not reliable while the PC is in use. Its first run and one of five extra walks ended with exit 1; the cause was not found. Repair it before the next use, or drop it?

## Merge Danger

- **Door:** two-way. The change touches only the demo, its script project and three module cards; a revert brings everything back, the deleted assets too.
- **Blast Radius:** `TestProject` and the Smoke Test, which follows `LAYER_NAMES`. No engine or C# SDK code changes. A new Test Layer must now derive from `TestLayer` and be listed in `LAYER_NAMES`, or the demo stops at startup.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
