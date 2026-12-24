# The Manifest loader exists in four copies

Type: design
Modules: engine
Found: 2026-12-24, design review

## Problem

`loadResources` is written out for fonts, shaders, textures and animations. Each copy opens the file, accepts an empty document, loops over the `RESOURCE` elements, reads the name, checks, stores and logs. The copies agree today. One template can do this and take a function that turns one element into an asset, next to one helper for required attributes.

A value in an animation that is not a number throws from `std::stof`. Nothing catches it, so the program ends without a log line, against the Fail-Fast Crash Contract.

## Where

- `OrcEngine/source/Orc/Engine/ResourceHolder.cpp`: the four `loadResources` functions
- `OrcEngine/include/Orc/Engine/ResourceHolder.hpp`: `Resources`, also its unused constructor that takes a path
- `agents/docs/engine.md`: the rule about non-numeric values

## Cost

A change to the format or to its error messages has to be made four times. A typo in an animation Manifest crashes without saying where. About 72 lines less.

## Decide

- A gap in the frame numbers silently drops the rest of the animation. Does that become fatal too?
