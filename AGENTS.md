# AGENTS.md

This repository builds a C++17 VEOS co-simulation library with CMake.

## Working Rules

- Do not change the [public C API](include/DsVeosCoSim/DsVeosCoSim.h) or the structure of
  [CMakePresets.json](CMakePresets.json) unless the user asks for that change.
- Keep changes focused and follow the existing style.
  Use English for comments and identifiers.
- Prefer standard library APIs. Put new platform helpers in [src/OsAbstraction](src/OsAbstraction).
  In shared files, use `#ifdef _WIN32` rather than separate platform source files.
- Use `DsVeosCoSim::Result` for normal API and transport outcomes and `std::runtime_error` for
  broken internal invariants. Prefer [result predicates](src/Helpers/Result.hpp) such as `IsOk` over
  direct enum comparisons.

## Build and Test

- See the [build instructions](README.md#build) for wrapper scripts and platform prerequisites.
- From the repository root, run `cmake --preset debug`, `cmake --build --preset debug`,
  then `ctest --preset debug`. If you configure without a preset,
  set `DSVEOSCOSIM_BUILD_TESTS=ON` to build tests.
- Run tests through CTest, not by starting test executables directly.
  Use `ctest --preset debug -R <pattern>` for focused checks.
  See [unit tests](tests/unit) and [shared test helpers](tests/TestSupport).

## C++ Style

- Before committing C++ changes, run `clang-format -i <file>` on edited C++ files.
  Follow [.clang-format](.clang-format), [.editorconfig](.editorconfig),
  and [.clang-tidy](.clang-tidy). Use `PascalCase` for classes and methods and `_camelCase` for
  private fields.
- Start each new source file with `// Copyright dSPACE SE & Co. KG. All rights reserved.`
- Mark functions that return `Result` or `bool` with `[[nodiscard]]`.
  Add a `format_as(EnumName)` free function for each new `enum class`.
  Put file-local implementation classes in an anonymous namespace.

## Simulation Changes

- Follow the [lifecycle guide](doc/guides/lifecycle.md).
  Use one execution mode per connection, call `FinishCommand` after each successful `PollCommand`,
  and get new signal and controller lists after reconnecting.
- Follow the [callback and buffering rules](doc/guides/callbacks-and-buffering.md) and the
  [message and container rules](doc/guides/messages-vs-containers.md).
  Do not mix callbacks and receive calls for the same data kind on one connection.
  Container callbacks take precedence over plain message callbacks.
- Callbacks run on the polling thread. Do not add internal synchronization unless the change
  requires it.

For documentation changes, start at the [documentation index](doc/documentation.md).
Link to existing guidance instead of repeating it.
Keep Markdown links relative under `doc` and check the links you change.
