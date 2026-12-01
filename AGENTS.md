# Agents’ configuration for the project

## Project overview

- Read `README.md` at the root of the repository.
- The project is written in C++23.

## Building

- Use cmake for building.
- Available presets are located at the root of the repository in the `CMakePresets.json` file.
- Use `host-clang` preset. Don't use other presets.
- Prefer building all targets (`--target all`).
- Add `-- -v` flag for verbose output.

## Formatting

- Use clang-format for formatting.