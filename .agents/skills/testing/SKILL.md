---
name: testing
description: Generate, refactor, or extend Catch2 unit and constexpr tests for the frt C++ library. Use when the user asks to generate, create, write, refactor, update, or extend tests.
metadata:
  internal: true
---

# Testing Guidelines for `frt`

Follow these conventions whenever generating, refactoring, or extending tests in this repository.

## 1. Documentation & Coverage

- Read the in-code documentation in `include/frt/` for the target feature or class before writing or modifying tests.
- Cover all preferred usage scenarios described in the in-code documentation.
- Cover both positive and negative scenarios.

## 2. Directory Structure & File Naming

- Place all tests under the `test/` directory.
- Place tests for each large feature in its respective subdirectory (e.g., `test/either/`, `test/expected/`,
  `test/optional/`, `test/algorithm/`).
- Place tests for auxiliary classes in the same subdirectory as the main class (e.g., tests for `frt::unexpected` belong
  in `test/expected/`).
- Name test files using the pattern `tst_<feature_name>_<functionality>.cpp`:
    - `tst_` is the required prefix.
    - `<feature_name>` is the feature (e.g., `either`).
    - `<functionality>` is the tested operation or aspect (e.g., `create`).
    - Example: `tst_either_create.cpp`.
- Every test must exist in both runtime (non-constexpr) and `constexpr` versions:
    - Non-constexpr: `tst_<feature_name>_<functionality>.cpp` (e.g., `tst_either_create.cpp`)
    - Constexpr: `tst_<feature_name>_<functionality>_constexpr.cpp` (e.g., `tst_either_create_constexpr.cpp`)

## 3. CMake Registration

- Register new test files in the feature's `CMakeLists.txt` using the `frt_add_test` function without the `tst_` prefix
  or `.cpp` extension:
  ```cmake
  frt_add_test(either_create)
  frt_add_test(either_create_constexpr)
  ```

## 4. Catch2 Test Structure

- Use the `Catch2` framework (`#include <catch2/catch_all.hpp>`).
- Pass two arguments to `TEST_CASE`: the test name and the tag(s).
    - Non-constexpr tests use `[<feature_name>]`:
      ```cpp
      TEST_CASE("Create", "[either]")
      ```
    - Constexpr tests append the `[constexpr]` tag:
      ```cpp
      TEST_CASE("Create constexpr", "[either][constexpr]")
      ```
- Each `TEST_CASE` must contain either:
    - A single `REQUIRE`-like assertion directly, OR
    - Zero or more `SECTION` blocks, where each `SECTION` contains a **single** `REQUIRE`-like assertion.
- **Never** place two or more `REQUIRE`-like assertions in a single `SECTION`. Split multiple assertions into separate
  `SECTION`s instead:
  ```cpp
  SECTION("in_place_left (Args...) (is_left)")
  {
    const Either either{frt::in_place_left, expectedLeftValue};

    REQUIRE(either.is_left());
  }

  SECTION("in_place_left (Args...) (value)")
  {
    const Either either{frt::in_place_left, expectedLeftValue};

    REQUIRE(either.left() == expectedLeftValue);
  }
  ```
- If the number of `SECTION`s in a `TEST_CASE` exceeds 5, make each `SECTION` a separate `TEST_CASE` within the scope
  of the same file.
- Visually separate the test phases ("initialize", "action", "check") with empty lines:
  ```cpp
  const Expected val{expectedValue};

  const auto res = val.and_then(transform);

  REQUIRE(res.value() == expectedTransformedValue);
  ```

## 5. Constexpr Test Requirements

- Write constexpr tests using an immediately invoked lambda assigned to `constexpr auto valid` followed by
  `STATIC_REQUIRE(valid);` (also separating initialize, action, and check/return phases with empty lines when
  applicable):
  ```cpp
  SECTION("in_place_left (Args...) (is_left)")
  {
    constexpr auto valid = [] {
      const Either either{frt::in_place_left, makeExpectedLeftValue()};

      return either.is_left();
    }();

    STATIC_REQUIRE(valid);
  }
  ```
- Reference existing `*_constexpr.cpp` files in `test/` for concrete patterns.
- Constexpr tests **must** cover all the same scenarios as their non-constexpr counterparts:
    - The number of `TEST_CASE` blocks must match.
    - The number of `SECTION` blocks must match.
    - Only deviate when a scenario is technically impossible in `constexpr` due to C++ language limitations.
- Use non-trivial types such as `std::vector` and `std::string` in `constexpr` tests when supported. However, when
  non-constexpr-friendly types (e.g., `std::string`, `std::vector`, `std::map`, etc.) cannot be used in a `constexpr`
  context (such as returning non-transient allocations from `constexpr` lambdas or using non-constexpr containers like
  `std::map`), you may replace them with their `constexpr`-friendly analogs (e.g., `std::string_view`, `std::array`,
  `std::array<std::pair<...>>`, etc.).

## 6. Code Style, Data, & Hygiene in Tests

- **Sharing Helpers & Placement**:
    - Whenever possible, share helpers (structs, functions, data) between `constexpr` and non-`constexpr` versions of a
      test, as well as across tests as a whole (e.g., in `test/helpers/include/test/helpers/` such as
      `<test/helpers/types.hpp>` and `<test/helpers/data.hpp>`, or in a shared header). Mark shared helper functions and
      types `constexpr` so both runtime and `constexpr` tests can reuse them directly.
    - For file-local helpers used by more than one `TEST_CASE` within a single file, place them above the first
      `TEST_CASE` in that file.
    - Place local default values, expected values, and test fixtures that are specific to a single test or section as
      close as possible to where they are used.
    - Avoid duplicating default values, expected values, helper types, or functions.
- **Test Data**:
    - Do not use magic numbers or magic string literals; define named constants or expected-value variables/helpers (or
      reuse those in `<test/helpers/data.hpp>`).
    - Use long strings (exceeding small-string optimization buffers) for string test data, for example:
      `"Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua"`
- **C++ Best Practices**:
    - Ensure strict `const`-correctness: mark all local variables that are not modified as `const`.
    - Rely on CTAD (Class Template Argument Deduction) when a type can be deduced instead of spelling out template
      arguments explicitly (e.g., `const std::vector expectedLeftValue{0, 1, 2};`).
- **Cleanliness**:
    - Double-check and remove any unused statements (e.g., unused `using namespace`), unused variables, and unused
      `#include` headers.
    - Follow the `formatting` skill to format modified or created test files using `clang-format`.

## 7. Building & Running Tests

- Follow the `building` skill for configuring and building targets (prefer the `host-clang` preset, falling back to
  `host` if unavailable).
- Before finishing, always build and run **all** tests:
  ```bash
  cmake --build --preset host-clang --target all -- -v
  ctest --preset host-clang
  ```
- During iteration, you can build a single test target (matching the executable name `test-<name-with-hyphens>` created
  by `frt_add_test` from `tst_<name>.cpp`):
  ```bash
  cmake --build --preset host-clang --target test-expected-and-then
  ```
- To run specific tests, prefer invoking the test executable directly over CTest:
    - Test executables are located at `build/<preset>/test/<feature>/test-<name-with-hyphens>` (for example,
      `tst_expected_and_then.cpp` produces `build/host-clang/test/expected/test-expected-and-then`).
    - Run all test cases in an executable:
      ```bash
      build/host-clang/test/expected/test-expected-and-then -r json -d yes --order lex
      ```
    - Run a specific `TEST_CASE` by passing its name as an argument:
      ```bash
      build/host-clang/test/expected/test-expected-and-then -r json -d yes --order lex "and_then (void value)"
      ```
    - Useful Catch2 flags shown above: `-r json` formats output as JSON (there is no fixed schema, but it includes
      details on failed test cases and assertions), `-d yes` prints test durations, and `--order lex` runs test cases in
      deterministic lexicographical order.
- Alternatively, run matching tests via CTest using `-R <regex>` (note that this runs **all** tests matching the regular
  expression):
  ```bash
  ctest --preset host-clang -R "and_then" --output-on-failure
  ```
