# core

## Purpose

Layer 0: platform macros, logging and fail-fast, time, random numbers, hashing, `Rect` and type aliases. It knows nothing of the rest of the engine.

## Key types

- `Logger` (`OrcEngine/source/Orc/Core/Logger.cpp`): one global spdlog logger, console and file.
- `ORC_FATAL`, `ORC_FATAL_CHECK` (`OrcEngine/include/Orc/Core/Debug.hpp`): log, debug break, `std::abort`.
- `Clock` (`OrcEngine/include/Orc/Core/Clock.hpp`), `Random` (`OrcEngine/source/Orc/Core/Random.cpp`), `Rect<T>` (`OrcEngine/include/Orc/Core/Rect.hpp`).
- Aliases: `OrcEngine/include/Orc/Core/Types.hpp`, `OrcEngine/include/Orc/Core/Memory.hpp`.
- Tests: none.

## Relationships

- Core headers include only Core, the standard library, GLM (`OrcEngine/include/Orc/Core/Types.hpp`) and "fmt/core.h" (`OrcEngine/include/Orc/Core/Logger.hpp`). GLM and fmt are public dependencies, spdlog private (`CMakeLists.txt`).
- The precompiled header gives every engine source all of Core, hiding missing includes; consumers do not get it (`OrcEngine/include/Orc/OrcPch.hpp`, `CMakeLists.txt`).
- C# logs through the non-template `Logger::log` (`OrcEngine/source/Orc/Script/Scripting.cpp`).

## Rules

Fail-fast and logging:

- The check is always evaluated, Debug and Release. Debug also breaks first, which without a debugger may end the process before `abort` (`OrcEngine/include/Orc/Core/Platform.hpp`).
- Every message is flushed as logged, so the fatal line is on disk before the break. Both build types log Info and up (`OrcEngine/source/Orc/Core/Logger.cpp`).
- Before `init` and after `deinit`, every message goes to stderr and not to the log file, so logging in `getEngineConfig` is safe. A failing `init` is fatal and reports there too (`OrcEngine/source/Orc/Core/Logger.cpp`).
- Keep spdlog in the `.cpp`. A message must be a compile-time fmt string (pass runtime text as `"{}"`); types need an fmt formatter visible at the call. There is no `ORC_LOG_ERROR` macro (`OrcEngine/include/Orc/Core/Logger.hpp`).
- The log file is truncated at `init` and parent folders are created (`OrcEngine/source/Orc/Core/Logger.cpp`). The path is relative to the working directory; default "log.txt" (`OrcEngine/include/Orc/Engine/Config.hpp`).
- A log that cannot be written does not end the game: spdlog prints the failure to stderr. Set no own error handler: one that logs would call itself (`OrcEngine/source/Orc/Core/Logger.cpp`).
- Sinks are thread-safe, but `init` and `deinit` are not (`OrcEngine/source/Orc/Core/Logger.cpp`).

Values:

- `Random` is not thread-safe. Seeded from `std::random_device` on the first call, so a static initializer may use it. Int ranges include both ends, real ranges exclude `max`; `min > max` is undefined. No engine or demo code calls it (`OrcEngine/source/Orc/Core/Random.cpp`).
- `Clock` uses `steady_clock` and starts on construction. `elapsed`/`restart` give float seconds, `elapsedMs` whole milliseconds (truncated); `reset` returns nothing (`OrcEngine/include/Orc/Core/Clock.hpp`).
- `Rect::intersects` is strict (touching is not intersecting) and assumes non-negative sizes; converting `Rect` types truncates (`OrcEngine/include/Orc/Core/Rect.hpp`).
- `Matrix` is 3x3 (2D transforms), `Matrix4` is 4x4. `GLM_FORCE_CTOR_INIT` makes vectors zero and matrices identity only if `Types.hpp` comes before any other GLM include; never include GLM first (`OrcEngine/include/Orc/Core/Types.hpp`).
- `Ref` is `shared_ptr`, `UniquePtr` is `unique_ptr` (`OrcEngine/include/Orc/Core/Memory.hpp`).

Build:

- `ORC_DEBUG` comes from CMake, for config Debug only, and is public so that a game agrees with the engine; its absence means release (`CMakeLists.txt`).
- `OrcEngine/include/Orc/Core/Platform.hpp` alone detects the platform (`ORC_PLATFORM_*`); a file that uses its macros includes it.
- A new public header goes into `OrcEngine/include/Orc/Orc.hpp`, a Core one into `OrcEngine/include/Orc/Core/Core.hpp` only. CMake globs it (`CMakeLists.txt`).
