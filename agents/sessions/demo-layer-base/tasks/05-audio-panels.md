# 05 · Build the audio panels and buttons from one function and one table

Session: demo-layer-base · Effort: low · Blocked by: 03

## Why

The three bus panels differ only in title and bus, and the six play buttons only in label and path.

## Read first

- `TestProject/source/AudioTest.cpp` (edit): `renderGui` (before task 03: `onGuiRender`)
- `TestProject/include/AudioTest.hpp` (edit): `Buses`, `m_buses`; changes only if the function becomes a member
- `OrcEngine/include/Orc/Audio/Bus.hpp` lines 9-33 (read): `pause`, `resume`, `stop`, `getVolume`, `setVolume`, `isPaused`

## Callers

None: no symbol is removed or renamed. `audio.play` takes `const std::string&`, so a literal from the table works.

## Change

`TestProject/source/AudioTest.cpp` only:

- A function in the anonymous namespace, `void renderBusPanel(const char* title, orc::Bus& bus)`: window `title` with the buttons Pause, Resume, Stop (200x50), the slider "Volume" from 0 to 1, and the texts "Volume = %f" and "Is paused = %s" ("True" or "False").
- `renderGui` calls it in this order: "SFX bus control" with `Buses::Sfx`, "Music bus control" with `Buses::Music`, "Master bus control" with `Buses::Master`.
- A `constexpr` table for the window "Audio testing", in this order: "SFX 1", "SFX 2", "SFX 3" with "event:/SFX/sfx1" to "event:/SFX/sfx3", then "Music 1", "Music 2", "Music 3" with "event:/Music/music1" to "event:/Music/music3". One loop draws the six buttons (200x50).
- The seventh button, "Play not existing event", stays on its own after the loop and plays "bad_event", because it aborts on purpose.
- The map `m_buses` and the constructor stay.

## Tests

- `Smoke Test`: `verify` passes with `AudioTest` opened twice, which draws all four windows.
- The buttons, the slider and the sounds are checked by the human (checklist in `spec.md`). Name them under UI changes in the report.

## Done when

- `AudioTest.cpp` has one `ImGui::SliderFloat`, one "Pause" and one "Is paused".
- The six play buttons come from one table and one loop: `AudioTest.cpp` calls `audio.play` twice, once in the loop and once for "bad_event".
- The four window titles, seven button labels and seven paths are the same as before.

## Test filter

None: the full suite.

## Out of scope

The ownership of buses and the map in the header (backlog `design-bus-ownership.md`); the shared hooks (task 03).

## Stop if

- Nothing special.
