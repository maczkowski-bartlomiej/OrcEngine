# The demo's use of `getenv` gives a compiler warning

Type: bug
Modules: test-project
Found: 2026-12-24, session deferred-layer-switch

## Problem

MSVC reports warning C4996 (`getenv` may be unsafe) when it builds the demo. Anyone who reads the build output sees it.

## Where

- `TestProject/source/DemoUtilities.cpp`: `getenv`

## Cost

A build that always shows a warning makes a new one easy to miss.

## Decide

- Replace the call with one MSVC accepts, or silence the warning for this use?
