---
name: frt-free-monadic
description: Best practices and use cases for frt::algorithm::and_then_left, frt::algorithm::and_then_right, frt::algorithm::transform_left, and frt::algorithm::transform_right from the frt C++ library. Use when passing extra arguments or repositioning the unwrapped value in monadic operations on std::expected or std::optional, working with custom result types lacking built-in monadic operations, or writing generic code over arbitrary result types.
---

# Using `frt::algorithm::and_then_left`, `frt::algorithm::and_then_right`, `frt::algorithm::transform_left`, and `frt::algorithm::transform_right`

These free-function monadic operations work uniformly across any `either`-representable result type
(`frt::IsResultType`), supporting both direct invocation and pipe (`|`) syntax with inline partial application.

By convention across `frt` algorithms:

- **Left** represents the first alternative of `either`, the unexpected error `E` of `expected`, or the empty state
  (`nullopt`) of `optional`.
- **Right** represents the second alternative of `either`, the expected value `T` of `expected`, or the contained value
  `T` of `optional`.

| Free function                     | Target | Callable signature  | Behavior (`expected` / `optional` equivalent)                                                                                                 |
|-----------------------------------|--------|---------------------|-----------------------------------------------------------------------------------------------------------------------------------------------|
| `frt::algorithm::and_then_left`   | Left   | `L -> Result<U, R>` | Invokes `f` only when left is active; must return the same result family (`tag_t`) with the same `R` and same or different `U` (`or_else`).   |
| `frt::algorithm::and_then_right`  | Right  | `R -> Result<L, U>` | Invokes `f` only when right is active; must return the same result family (`tag_t`) with the same `L` and same or different `U` (`and_then`). |
| `frt::algorithm::transform_left`  | Left   | `L -> U`            | Invokes `f` only when left is active and wraps the return value via `rebind_left<U>`, keeping `R` unchanged (`transform_error`).              |
| `frt::algorithm::transform_right` | Right  | `R -> U`            | Invokes `f` only when right is active and wraps the return value via `rebind_right<U>`, keeping `L` unchanged (`transform`).                  |

When the target alternative is inactive, `f` is not invoked and the existing inactive alternative is forwarded unchanged
into the return type.

## When to Use (and When Not to Use)

- **For `frt` types (`frt::either`, `frt::expected`, `frt::optional`)**: Always prefer the built-in member monadic
  operations (`.and_then()`, `.or_else()`, `.transform()`, `.transform_error()`, etc.).
- **For `std::expected` and `std::optional`**: Prefer their built-in member monadic operations unless you need inline
  partial application (passing extra arguments, invoking member functions, or repositioning the unwrapped value with
  `frt::unwrapped`).
- **Use these free functions when**:
    - Working with external or custom result types that do not provide built-in monadic operations.
    - Applying inline partial application to `std::expected` or `std::optional` instead of writing adapter lambdas or
      using `std::bind_front` / `std::bind_back`.
    - Writing generic code that operates uniformly on arbitrary `frt::IsResultType` types.

## Core Rules

- **Prefer direct call syntax** (`frt::algorithm::transform_right(result, &fn, arg1, arg2)`) for standalone calls. Extra
  arguments are forwarded directly by reference with no intermediate closure and are untouched when short-circuiting.
- **Reserve pipe (`|`) syntax** (`result | frt::algorithm::transform_right(&fn, arg1, arg2)`) for multi-step pipelines
  or reusable closures, and mind its caveats:
    - Pipe syntax eagerly decays and captures `f` and all extra arguments **by value** (`std::decay_t<T>`), even when
      the inactive branch short-circuits.
    - Every captured type `T` must satisfy `std::is_constructible_v<std::decay_t<T>, T>` and
      `std::is_move_constructible_v<std::decay_t<T>>`.
    - Wrap expensive-to-copy, non-movable, or mutated-by-reference arguments in `std::ref` or `std::cref`.
    - Stored closure value category: an rvalue closure (inline or `std::move(closure)`) forwards captured state as
      rvalues (required for move-only captures; single-use); an lvalue closure forwards as lvalues (or `const` lvalues)
      and can be reused safely.
- **Inline partial application & `frt::unwrapped`**:
    - Pass extra arguments directly after the callable rather than using `std::bind_front`, `std::bind_back`, or trivial
      wrapper lambdas. Prefix free function names with `&`.
    - By default, the unwrapped value is passed as the **first** argument followed by `args...`. Use `frt::unwrapped` as
      a positional placeholder to place the unwrapped value elsewhere, including when invoking member functions:

      ```cpp
      // Direct call on std::optional: passes `path`, unwrapped `Context`, then `metaData`
      std::optional<Component> comp = frt::algorithm::transform_right(
          findActiveContext(), &buildComponent, path, frt::unwrapped, metaData);

      // Pipe syntax on std::expected with member function and reference wrappers
      std::expected<Window, Error> window = extractContext()
          | frt::algorithm::and_then_right(&createComponent, path, frt::unwrapped, metaData)
          | frt::algorithm::transform_right(
                &WindowManager::embed, std::cref(manager), std::ref(layout), frt::unwrapped);
      ```

    - Constraints on `frt::unwrapped`: pass at most **one** `frt::unwrapped` per call, never pass it as the sole extra
      argument (`sizeof...(Args) == 1`), and never use it when the active alternative is `void`.
- **Preserve value categories**: Value category and constness (`&`, `const&`, `&&`, `const&&`) of the result object are
  forwarded when unwrapping. Move local result objects (`std::move(result)`) when consuming them to avoid unnecessary
  copies.
- **`void` alternatives**:
    - When the active alternative is `void` (e.g., `std::expected<void, Error>`), no unwrapped value is passed; `f` is
      invoked solely with the supplied extra arguments (`std::invoke(f, args...)`).
    - Returning `void` from `transform_left` or `transform_right` produces a `void` alternative when supported by the
      result type's `rebind_*` (e.g., `expected<void, E>` or `either<L, void>`; not valid for `optional`, which cannot
      hold `void`).

## Headers & Customization

- **Algorithm headers**: Include `<frt/algorithm/and_then_left.hpp>`, `<frt/algorithm/and_then_right.hpp>`,
  `<frt/algorithm/transform_left.hpp>`, or `<frt/algorithm/transform_right.hpp>` (or `<frt/algorithm/all.hpp>`).
- **Built-in `frt::meta_either` headers**:
    - `std::expected` / `std::optional`: `<frt/meta/std/meta_either_std_expected.hpp>` /
      `<frt/meta/std/meta_either_std_optional.hpp>` (or `<frt/meta/std/all.hpp>`).
    - `frt::either`: `<frt/either.hpp>` includes all four free monadic headers and `<frt/meta/meta_either_either.hpp>`
      automatically.
    - `frt::expected` / `frt::optional`: `<frt/meta/meta_either_expected.hpp>` / `<frt/meta/meta_either_optional.hpp>`
      (for generic code calling free functions on these types).
    - Or include `<frt/meta/all.hpp>` (or `<frt/all.hpp>`) to pull in all built-in specializations.
- **Custom result types**: Specialize **both** `frt::is_result_type<R>` to `true` and `frt::meta_either<R>` in namespace
  `frt`:
    - Common members: `left_t`, `right_t`, `left`, `right`, plus `is_left` (for `*_left`) or `is_right` (for `*_right`).
    - `and_then_left` / `and_then_right`: additionally require `tag_t` (a unique non-template tag identifying the result
      family, matching input and output) and `make_right` (`and_then_left`) or `make_left` (`and_then_right`).
    - `transform_left` / `transform_right`: additionally require `rebind_left<U>` (`transform_left`) or
      `rebind_right<U>` (`transform_right`), plus `make_left` and `make_right`.
- **Which types to adapt**: Specialize `frt::meta_either` only for value-semantic two-alternative sum types (e.g.,
  custom `Result<T, E>`, `Either<L, R>`, or optional-like wrappers). **Do not** adapt raw or smart pointers (`T*`,
  `std::unique_ptr<T>`, `std::shared_ptr<T>`) — they break constness/value-category forwarding, cannot support
  `make_right` without dangling or hidden heap allocations, and cannot represent `void` rebinding; convert pointers to
  `frt::optional` or `frt::expected` at the boundary instead.
