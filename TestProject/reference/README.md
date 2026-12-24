# Reference Pictures

A Reference Picture is the picture of a Test Layer that the human approved as correct, saved here as `<layer>.png`. The Smoke Test compares each new picture with it.

Only the human changes the pictures in this folder, in a terminal, after a smoke run and a look at the new picture:

```
uv run --no-project scripts/pictures.py approve <layer>
```

Then commit the file. An agent never adds, changes or deletes a picture here: it could hide its own bug.

The pictures are made on Windows with an NVIDIA RTX 5060 Ti. Another graphics card or driver can draw edges differently.
