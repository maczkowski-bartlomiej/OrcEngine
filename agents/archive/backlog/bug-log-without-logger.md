# A log call before the logger starts or after it stops crashes without a message

Type: bug
Modules: core
Found: 2026-12-24, session map-project

## Problem

`Logger::logImpl` uses the global logger without checking that it exists. `ORC_LOG_INFO`, `ORC_FATAL` and the other macros therefore crash without their message in `getEngineConfig`, or after `Logger::deinit`. The overload for C# does check. Also, `Logger::init` catches only spdlog errors: when the log folder cannot be created, the "Failed to initialize Logger" message is skipped.

Found by reading the code; not reproduced yet.

## Where

- `OrcEngine/source/Orc/Core/Logger.cpp`: `Logger::logImpl`, `Logger::init`, `Logger::deinit`

## Cost

A fatal error at these moments hides its reason, which breaks the Fail-Fast Crash Contract's promise to log first.

## Decide

- Without a logger, should a message go to stderr, or be dropped except when it is fatal?
