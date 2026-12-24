# The build does not pick the .NET host pack of the version it targets

Type: design
Modules: build
Found: 2026-12-24, design review

## Problem

CMake lists the installed host packs, sorts them as text and takes the last one. The projects target .NET 10, but on this machine the build uses the headers and the library of 11.0.1. With 9.x and 10.x installed, 9.x would win, because "9" sorts after "10". When no pack is found, the two lookups for the headers and the library do not stop the configure step.

The list of folders where `dotnet` may be is written twice. The copies agree.

Decided: finding the .NET that comes with Rider or CLion stays.

## Where

- `./CMakeLists.txt`: `_DOTNET_ROOT`, `_DOTNET_PACK_NATIVE_DIRS`, `DOTNET_HOST_INC`, `NETHOST_LIB`, `DOTNET_EXECUTABLE`

## Cost

Which version the engine is built against depends on what else is installed. A missing pack shows up as a later, unclear error. About 10 lines less.

## Decide

- Without a 10.x pack, does the configure step stop, or does it take the newest one with a warning?
