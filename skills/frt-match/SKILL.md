---
name: frt-match
description: Best practices for using .match() and frt::algorithm::match from the frt C++ library. Use when you need to safely inspect, modify in place, or reduce the contained value of supported result types without further chaining, or to avoid type restrictions of monadic operations such as and_then.
---

# Using `.match()` and `frt::algorithm::match`

`match` is the closest alternative to classic exhaustive pattern matching in `frt`. It handles **both** alternatives in
a single call and can either perform side effects (`void`) or unwrap the result into any common return type.

## When to Use `match`

- When you only need to inspect the contained value (e.g., for logging or tracing).
- When you need to reduce both alternatives into a single return type outside the result type family (lifting monadic
  return-type restrictions).
- When you need to modify the contained value in place.
- For general exhaustive pattern matching on supported result types.

## Core Rules

- **Prefer the member function `.match(...)`** for `frt::either`, `frt::expected`, and `frt::optional`.
- **Prefer regular call syntax** (`frt::algorithm::match(result, ...)`) for external compatible types such as
  `std::expected` and `std::optional`, or in generic code operating on arbitrary result types.
- **Pipe (`|`) syntax**: Reserve `result | frt::algorithm::match(...)` for the end of a `|` pipeline or when storing a
  reusable matcher closure. Pipe syntax eagerly captures callables **by value** (`std::decay_t<F>`, which must be
  move-constructible); wrap expensive or stateful callables in `std::ref` or `std::cref`.
- **Same return type**: Both branches must return the **exact same type** (or both return `void`).
- **Single-callable overload**: Pass a single callable (`match(f)`) when a generic lambda or overloaded visitor can
  handle both alternatives uniformly (e.g., logging or invoking a shared interface):

  ```cpp
  element.match([](auto &item) { item.resize(800, 600); });
  ```

- **Preserve value categories**: `match` forwards the exact value category and constness (`&`, `const&`, `&&`,
  `const&&`) of the result object. Call `std::move(result).match(...)` (or move into `frt::algorithm::match`) when
  moving values out:

  ```cpp
  std::string name = std::move(element).match(
      [](Widget &&w) { return std::move(w.name); },
      [](Window &&w) { return std::move(w.title); });
  ```

- **`void` and empty alternatives**: When an alternative is `void` (e.g., `frt::expected<void, Error>`,
  `frt::either<Error, void>`) or the empty state of an optional, its handler must take **no arguments** (`()`).
- **Watch callback argument order**: The two-callable member `.match(...)` and the free function
  `frt::algorithm::match(...)` use different argument orders for `expected` and `optional`:

  | Type                  | Member `.match(f1, f2)` | Free / pipe `frt::algorithm::match(..., lf, rf)` |
  |-----------------------|-------------------------|--------------------------------------------------|
  | `frt::either<L, R>`   | `(left, right)`         | `(left, right)`                                  |
  | `frt::expected<T, E>` | `(value, error)`        | `(error, value)`                                 |
  | `frt::optional<T>`    | `(value, empty ())`     | `(empty (), value)`                              |
  | `std::expected<T, E>` | —                       | `(error, value)`                                 |
  | `std::optional<T>`    | —                       | `(empty (), value)`                              |

  ```cpp
  // Member function on frt::expected: value first, error second
  std::string msg = expectedResult.match(
      [](const Widget &w) { return std::format("Widget: {}", w.name); },
      [](const Error &e) { return std::format("Error: {}", e.reason); });

  // Free function on std::expected: error (left) first, value (right) second
  std::string stdMsg = frt::algorithm::match(
      stdExpectedResult,
      [](const Error &e) { return std::format("Error: {}", e.reason); },
      [](const Widget &w) { return std::format("Widget: {}", w.name); });
  ```

## Headers & Customization

- **Headers for `frt::algorithm::match`**: Include `<frt/algorithm/match.hpp>` (or `<frt/algorithm/all.hpp>`) along with
  the `frt::meta_either` specialization for the result types you use:
    - `frt::either`: `<frt/either.hpp>` includes both `<frt/algorithm/match.hpp>` and
      `<frt/meta/meta_either_either.hpp>`
      automatically.
    - `frt::expected` / `frt::optional`: `<frt/meta/meta_either_expected.hpp>` / `<frt/meta/meta_either_optional.hpp>`.
    - `std::expected` / `std::optional`: `<frt/meta/std/meta_either_std_expected.hpp>` /
      `<frt/meta/std/meta_either_std_optional.hpp>` (or `<frt/meta/std/all.hpp>`).
    - Or include `<frt/meta/all.hpp>` (or `<frt/all.hpp>`) to pull in all built-in specializations.
- **Custom result types**: To support other `either`-representable types with `frt::algorithm::match`, specialize
  `frt::is_result_type<R>` to `true` and specialize `frt::meta_either<R>`. Only five members are required for `match`:
  `left_t`, `right_t`, `is_left`, `left`, and `right` (`rebind_*`, `make_*`, `is_right`, and `tag_t` are not needed
  unless you also use other `frt::algorithm::*` operations).
