# Core and Config hold settings, aliases and state that do nothing

Type: design
Modules: core, engine, build
Found: 2026-12-24, design review

## Problem

- **Config:** `majorVersion`, `minorVersion`, `patchVersion`, `gameName` and `shadersPath` are read by nothing. The const overload of `Engine::getLayerContext` has no caller.
- **Random:** its state is static in the header, so another static initializer can use it before it is ready. Three stored distributions repeat the ranged functions. `Random` itself stays, although nothing uses it yet.
- **Platform:** CMake and `Platform.hpp` both detect the platform. The copies agree; the header alone is enough, if every file that uses the macros includes it.
- **Macros:** nothing reads `ORC_DEBUG_ASSERTS`, and `ORC_RELEASE` only defines an empty macro. `CODING_STANDARDS.md` names `ORC_DEBUG_ASSERTS` and changes with it.
- **Aliases:** most vector aliases, such as `Vector2d` and `Vector4u`, have no use.
- **Logger:** `flush` repeats what `flush_on` already does, the error handler reports disk errors as invalid arguments, and `logImpl` is public.
- **StringViewHash:** three overloads where the one for `std::string_view` does it all.
- **Includes:** `Orc.hpp` lists headers that `Core.hpp` already includes.

## Where

- `OrcEngine/include/Orc/Engine/Config.hpp`: `Config`
- `OrcEngine/include/Orc/Engine/Engine.hpp`: `getLayerContext`
- `OrcEngine/include/Orc/Core/Random.hpp`: `Random`
- `OrcEngine/include/Orc/Core/Platform.hpp`: the platform and build macros
- `OrcEngine/include/Orc/Core/Types.hpp`: the vector aliases
- `OrcEngine/include/Orc/Core/StringViewHash.hpp`: `StringViewHash`
- `OrcEngine/source/Orc/Core/Logger.cpp`: `flush`, the error handler
- `OrcEngine/include/Orc/Orc.hpp`: the list of includes
- `./CMakeLists.txt`: `ORC_RELEASE`, `ORC_PLATFORM_WINDOWS`, `ORC_PLATFORM_LINUX`

## Cost

A game can set a name or a version and nothing happens. A new platform or Core header is added in two places. About 90 lines less.

## Decide

- `ShaderResources` stays, but `Engine` never loads a shader Manifest. Does `shadersPath` go, or does `Engine` load it when the file exists?
