---
name: building
description: Configure and build the frt C++ library, tests, and benchmarks using CMake presets. Use when configuring CMake, compiling targets, or troubleshooting build issues in this repository.
metadata:
  internal: true
---

# Building Guidelines for `frt`

Follow these conventions whenever configuring or building any target in this repository.

## 1. Build System & Requirements

- Use CMake as the build system generator.
- The minimum required CMake version is defined in the root `CMakeLists.txt`.
- The library targets C++23 and is header-only (`frt::frt`); building the project compiles enabled test and/or benchmark
  targets.
- Presets use `Ninja` as the generator and place build artifacts in `build/<preset>`.

## 2. Configuration Options

- Project configuration options (prefixed with `FRT_`) are defined in the root `CMakeLists.txt` and documented in
  `README.md`.
- All presets inherit from `base` in `CMakePresets.json`, which enables `FRT_ENABLE_TESTING=ON` and `FRT_DEV_MODE=ON`
  (strict compiler warnings treated as errors) by default.
- Override options during configuration with `-D<OPTION>=<VALUE>` (for example, `-DFRT_ENABLE_BENCHMARKING=ON` or
  `-DCMAKE_BUILD_TYPE=Release`).
- When building benchmarks (`FRT_ENABLE_BENCHMARKING=ON`), configure with `-DCMAKE_BUILD_TYPE=Release` so benchmark
  measurements are not distorted by unoptimized builds.

## 3. Dependencies

- By default (`FRT_DEPENDENCIES_FROM_CPM=OFF`), third-party dependencies (such as Catch2) must be provided externally,
  for example via system packages or `vcpkg` (manifest in `vcpkg.json`).
- When using `vcpkg`, pass the path to its CMake toolchain file during configuration:
  ```bash
  cmake --preset host-clang -DCMAKE_TOOLCHAIN_FILE=<vcpkg-root>/scripts/buildsystems/vcpkg.cmake
  ```
- Alternatively, configure with `-DFRT_DEPENDENCIES_FROM_CPM=ON` to fetch third-party dependencies automatically via
  CPM:
  ```bash
  cmake --preset host-clang -DFRT_DEPENDENCIES_FROM_CPM=ON
  ```
- If `build/<preset>/CMakeCache.txt` already exists (for example, pre-configured with a local `vcpkg` toolchain),
  re-running `cmake --preset <preset>` preserves cached settings unless they are explicitly overridden.

## 4. Presets

- Configure, build, and test presets are defined in `CMakePresets.json`.
- List available configure presets for the current platform:
  ```bash
  cmake --list-presets
  ```
- Prefer the `host-clang` preset (Clang with `libc++`).
- If `host-clang` is unavailable or fails, fall back to the `host` preset (default system compiler).

## 5. Configuring & Building

- Configure with `host-clang`:
  ```bash
  cmake --preset host-clang
  ```
- Build all targets (with verbose output):
  ```bash
  cmake --build --preset host-clang --target all -- -v
  ```
- Build a single target when iterating on a specific test or benchmark:
  ```bash
  cmake --build --preset host-clang --target <target-name>
  ```
