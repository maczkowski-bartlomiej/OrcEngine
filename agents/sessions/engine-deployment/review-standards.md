# Standards review: engine-deployment

## Must fix

1. `OrcEngine/source/Orc/Core/Random.cpp:14`: `std::mt19937 engine{seed};` is a brace-initialized default member initializer. `CODING_STANDARDS.md`, section 3, "In-Class Member Initialization": "Use `=` assignment syntax for default member initializers ... rather than brace initialization". Fix: `std::mt19937 engine = std::mt19937(seed);`, the form the removed static definition used.

## Fix now

None.

## Backlog

None.
