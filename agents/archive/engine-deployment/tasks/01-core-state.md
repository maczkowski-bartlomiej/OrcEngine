# 01 · Random, Logger and StringViewHash without leftovers

Session: engine-deployment · Effort: low · Blocked by: none

## Why

`Random` keeps its state as static class members, so another static initializer can use it before it is ready. The error handler of `Logger` logs through the logger that has just failed, so a disk error calls it again and again. `flush` and two hash overloads do nothing.

## Read first

- `OrcEngine/include/Orc/Core/Random.hpp` lines 1-31 (edit): `Random`
- `OrcEngine/source/Orc/Core/Random.cpp` lines 1-56 (edit): state and functions
- `OrcEngine/include/Orc/Core/Logger.hpp` lines 1-37 (edit): `flush`, `logImpl`
- `OrcEngine/source/Orc/Core/Logger.cpp` lines 44-95 (edit): `init`, `deinit`, `flush`
- `OrcEngine/include/Orc/Core/StringViewHash.hpp` lines 1-30 (edit): `StringViewHash`
- `agents/docs/core.md` lines 21-38 (edit): the rules on logging and `Random`

## Callers

- `Random`: none outside its own two files; `Orc.hpp` and `Core.hpp` only include the header.
- `<random>` through `Random.hpp`: no other file uses a type from it.
- `Logger::flush`: only `Logger::deinit` (`Logger.cpp:79`). `Renderer::flush` is another function.
- `Logger::logImpl`: only the `log` template (`Logger.hpp:33`).
- `StringViewHash`: the maps in `GameLayerManager.hpp:30`, `ResourceHolder.hpp:30` and `Animator.hpp:47`. They look up with `std::string` or `std::string_view`; both convert to the overload that stays. All three headers include `<string>` themselves.

## Change

- `Random.cpp`: an anonymous namespace with a struct (seed from `std::random_device{}()`, `std::mt19937` seeded with it) and a function that returns a function-local static of it. `setSeed` stores the seed and reseeds the engine; `getSeed` returns it. `nextInt()` returns `nextInt(min, max)` with the limits of `int32_t`; `nextFloat()` returns `nextFloat(0.0f, 1.0f)`; `nextDouble()` returns `nextDouble(0.0, 1.0)`. The ranged functions keep building their distribution per call.
- `Random.hpp`: the private section and `#include <random>` go. The public functions stay as they are.
- `Logger.hpp`: `flush` goes; `logImpl` moves to a `private:` section.
- `Logger.cpp`: `flush` and its call in `deinit` go, and the `set_error_handler` line. `flush_on(info)` stays: it is what puts every message on disk. `#include "Core/Debug.hpp"` stays for `ORC_FATAL` in `init`.
- `StringViewHash.hpp`: only `operator()(std::string_view) const` stays; `is_transparent` stays; `#include <string>` goes.
- `agents/docs/core.md`:
  - `Random` rule: seeded from `std::random_device` on the first call, so a static initializer may use it. Still not thread-safe; the ranges stay as described.
  - Logging: a new short rule that a log that cannot be written does not end the game: spdlog prints the failure to stderr. No own error handler, because one that logs would call itself.

## Tests

No new test: nothing calls `Random`, and the human decided against a test for it. The Smoke Test covers `Logger` and the three maps.

## Done when

- A search for `m_distribution`, `set_error_handler` and `Logger::flush` in `OrcEngine/` finds nothing.
- `grep -A 3 "^private:" OrcEngine/include/Orc/Core/Logger.hpp` prints the declaration of `logImpl`, and the file declares it only there.
- `Random.hpp` includes only `<cstdint>`.
- `ai.py verify` exits with 0 and the build prints no warning.

## Test filter

none

## Out of scope

- The build macros, `Orc.hpp` and `CODING_STANDARDS.md` (task 02).
- The vector aliases: all of them stay.

## Stop if

- A map lookup no longer compiles with the single hash overload.
