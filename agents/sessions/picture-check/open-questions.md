# Open questions

- 02: After a `[FATAL]` line the demo ends slowly (19 s to more than 30 s), and the smoke timeout adds a misleading line -> backlog: bug-slow-exit-after-fatal.md
- 03: When a game calls `setClearColor` in `onUpdate` of the captured frame, the picture gets the new color, while an uncaptured frame would still show the old one (`OrcEngine/source/Orc/Graphics/PictureCapture.cpp` line 37). The demo is not affected. Is this acceptable? -> human
- 05: Before the merge, approve the six pictures with `uv run --no-project scripts/pictures.py approve <layer>` and commit them -> human
