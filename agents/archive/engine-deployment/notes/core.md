# Core cleanup: what it touches

## Answer
Changes stay in `Core/{Random,Platform,Logger,StringViewHash}`, `Logger.cpp`, `Random.cpp`, `Orc.hpp`, `CMakeLists.txt:140-147` and docs. No caller outside Core changes. Vector aliases stay (decision), and need a "complete on purpose" rule.
Trap: `ORC_DEBUGBREAK` is empty only under `#ifdef ORC_RELEASE` (`Platform.hpp:31-33`); removing the define needs an `#else` of `#ifdef ORC_DEBUG` instead.
Paths below are under `OrcEngine/` unless they start at the root.

## Facts
- `Random` has no caller (grep over OrcEngine, TestProject). Nothing else uses `<random>` types, so the header can keep just `<cstdint>`; `Random.cpp` already includes `<random>`, `<limits>`. A function-local static (seed + engine) is ready at first use, also after `setSeed` first. Std uniform distributions built per call give the same results as the stored ones (library knowledge, not tested).
- Platform macro users: `Platform.hpp`; `Debug.hpp:12` (`ORC_DEBUGBREAK`, includes Platform.hpp itself, `:5`); `Engine.cpp:32` (`ORC_DEBUG`), `:38` (`ORC_PLATFORM_WINDOWS`), gets it via `Core.hpp`/`Debug.hpp` it includes; `Script/Scripting.cpp:16` (`ORC_PLATFORM_WINDOWS`), only indirect: `LayerContext.hpp` -> `ResourceHolder.hpp:7` -> `Core.hpp:7` (also PCH). None includes Platform.hpp directly except Debug.hpp and Core.hpp. To meet "every user includes it", add `#include "Core/Platform.hpp"` to Engine.cpp and Scripting.cpp (before line 16). TestProject uses none.
- Macros with `ORC_DEBUG_ASSERTS`: `include/Orc/Core/Platform.hpp:18`, root `CODING_STANDARDS.md:110`, `agents/docs/core.md:42`. `ORC_RELEASE`: `Platform.hpp:31`, `CMakeLists.txt:145`, `agents/docs/core.md:42`, `agents/docs/build.md:26`. (`.claude/worktrees/` holds a copy; ignore.)
- `scripts/lint.py:16` lists Platform.hpp as namespace-free: unaffected.
- `logImpl` is called only by the `log` template (`Logger.hpp:33`), so private works. `flush` is called only by `deinit` (`Logger.cpp:79`); `Renderer::flush` is unrelated.
- `flush_on(info)` with level info (`Logger.cpp:66-67`) flushes every accepted message; `deinit`'s `logger.reset()` closes the sinks. Nothing relies on `flush`.
- spdlog 1.17.0 (`build/windows-debug/vcpkg_installed/x64-windows/include/spdlog/logger-inl.h:171-197`): with no custom handler, prints `[*** LOG ERROR #n ***] [time] [ENGINE] msg` to stderr, at most once a second, no throw. Sink `log`/`flush` exceptions reach it (`:135-153`). Unknown non-std exceptions are rethrown (`logger.h:40-42`).
- fmt formatting happens in `logImpl` (`vformat`) before spdlog, so the handler never sees argument errors.
- `StringViewHash`: one `operator()(std::string_view) const` serves all (`const char*`, `std::string` convert; `is_transparent` stays). No lookup today passes `const char*` to a transparent overload; `operator[](name)` and `at(std::string)` build/use `std::string`. `<string>` in the header can go: all three map owners include `<string>`.
- `Core.hpp` includes all 10 headers of `Core/` (Clock, Debug, Logger, Memory, Platform, Random, Rect, StringViewHash, Types, Version). `Orc.hpp` can drop its Clock, Debug, Logger, Random, StringViewHash, Rect lines and misses none. `Version.hpp` reaches consumers only through `Core.hpp`.

## Code map
| path:line | symbol | does / signature | callers, notes |
|---|---|---|---|
| `include/Orc/Core/Random.hpp:4,8-29` | `Random` | static `setSeed(uint32_t)`, `uint32_t getSeed()`, `int32_t nextInt()`/`(int32_t,int32_t)`, `float nextFloat()`/`(float,float)`, `double nextDouble()`/`(double,double)`; private `m_seed`, `m_engine`, 3 distributions | no callers, no tests |
| `source/Orc/Core/Random.cpp:9-59` | state, definitions | seed from `random_device`; no-arg forms: full int range, [0,1) | |
| `include/Orc/Core/Platform.hpp:3-33` | platform/build macros | detection guarded by `!defined(ORC_PLATFORM_*)`; `<intrin.h>` for MSVC, `<signal.h>` Linux Debug; `ORC_DEBUGBREAK()` | `Debug.hpp:12` |
| `CMakeLists.txt:140-147` | PUBLIC definitions | `ORC_DEBUG`, `ORC_RELEASE`, `ORC_PLATFORM_*`, `FMT_USE_OPTIMIZE_PRAGMA=0` (stays) | comment `:140-141` mentions these macros |
| `include/Orc/Core/Logger.hpp:25,27` | `Logger` | `static void flush();` `static void logImpl(Level, std::source_location, fmt::string_view, fmt::format_args);` public | template at `:30-34` |
| `source/Orc/Core/Logger.cpp:69,77-90` | handler, `deinit`, `flush` | `set_error_handler` lambda; `deinit` = flush, reset, `spdlog::shutdown` | `deinit` from `Engine.cpp:105`; `Debug.hpp` include still needed for `ORC_FATAL` in `init` |
| `include/Orc/Core/StringViewHash.hpp:11-27` | `StringViewHash` | 3 `std::size_t operator()` | maps: `GameLayerManager.hpp:30`, `ResourceHolder.hpp:30`, `Animator.hpp:47` |
| `source/Orc/Engine/GameLayerManager.cpp:16,25,38` | lookups | `contains(string_view)`, `try_emplace(std::string)`, `at(std::string)` | |
| `source/Orc/Engine/ResourceHolder.cpp:18,57,95,129` (and animations) | lookups | `find(string_view)`; `operator[](const char*)` makes a `std::string` | |
| `source/Orc/Graphics/Animator.cpp:15,20,31` | lookups | `insert_or_assign(std::string)`, `find(string_view)` | |
| `include/Orc/Orc.hpp:5,7,8,14,15,17,27` | includes | Clock, Core, Debug, Logger, Random, StringViewHash, Rect (keep Core) | TestProject includes `<Orc/Orc.hpp>` in 5 files |

## Docs that become untrue or need a line
- `CODING_STANDARDS.md:110`: names `ORC_DEBUG_ASSERTS`. `:128` ("new public headers in Orc.hpp"): Core ones now go in `Core.hpp` only. New alias rule (here or core card).
- `agents/docs/core.md:34`: static-init seeding and "do not call from a static initializer". `:42`: `ORC_RELEASE`, `ORC_DEBUG_ASSERTS`. `:43`: "goes into Orc.hpp, a Core one also into Core.hpp".
- `agents/docs/build.md:26`: `ORC_RELEASE`, `ORC_PLATFORM_*` as CMake PUBLIC definitions.
- `agents/docs/engine.md:41`: `shadersPath` unused (changes with the Config decision, outside Core).
- `GLOSSARY.md:40` stays true. No card mentions the error handler, `flush` of Logger or the hash overloads.

## Unsure
- Nothing was built; Linux (GCC/Clang) behaviour of the single hash overload and includes is by reading only.
