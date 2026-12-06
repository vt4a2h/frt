---
name: frt-traverse-sequence
description: Best practices and use cases for the frt::algorithm::traverse, frt::algorithm::traverse_into, frt::algorithm::sequence, and frt::algorithm::sequence_into algorithms from the frt C++ library. Use when converting a range of result objects into a single result object containing a collection of unwrapped (and optionally transformed) values.
---

# Using `frt::algorithm::traverse` and `frt::algorithm::sequence`

These algorithms convert a range of result objects into a single result object holding a container of unwrapped values:

- **`traverse` / `traverse_into`**: converts `Range<InResult>` into `OutResult<OutRange<U>, ...>` by applying a callable
  `f(elem) -> OutResult<U, ...>` to each result element in `Range`.
- **`sequence` / `sequence_into`**: converts `Range<Result<T, ...>>` into `Result<OutRange<T>, ...>` with no extra
  transformation (equivalent to `traverse` with `std::identity{}`).

Where:

- `InResult`, `OutResult`, and `Result` are `frt::either`, `frt::expected`, `frt::optional`, `std::expected`,
  `std::optional`, or a custom result type (see [Customization](#customization)).
- `T` / `U` is the contained value type (right alternative): `right_t` for `frt::either`, `value_type` for
  `frt::expected`, `std::expected`, `frt::optional`, and `std::optional`.
    - The output right alternative (`T` for `sequence`, `U` for `traverse`) must not be `void`, and the output result
      type
      must be move-constructible.
    - For `traverse`, input elements **may** have a `void` right alternative (e.g., `frt::expected<void, Error>`) as
      long
      as `f` returns a result type with a non-`void` right alternative.
- `Range` is any `std::ranges::input_range` (a container or a view) of result objects.
- `OutRange` is the output container, defaulting to `std::vector`.

Both algorithms are eager and short-circuiting: they evaluate the input range immediately and stop at the first failure
(left alternative), returning that failure without processing remaining elements. If all elements succeed, they return
a result object holding the collected values in order.

## Choosing Between `sequence` and `traverse`

- Use **`sequence`** when elements are already result objects (or transformed by a preceding `std::views` pipeline) and
  need no further per-element transformation.
- Use **`traverse`** when transforming each result element with a callable `f` — including mapping `void` result
  elements (e.g., `frt::expected<void, Error>`) or changing the result type or value type.

## Core Rules

- **Headers**: Include `<frt/algorithm/traverse.hpp>` or `<frt/algorithm/sequence.hpp>` (or `<frt/algorithm/all.hpp>`).
  Also include the `meta_either` specialization for the result types you use:
    - `frt::either`: included automatically by `<frt/either.hpp>`.
    - `frt::expected` / `frt::optional`: `<frt/meta/meta_either_expected.hpp>` / `<frt/meta/meta_either_optional.hpp>`.
    - `std::expected` / `std::optional`: `<frt/meta/std/meta_either_std_expected.hpp>` /
      `<frt/meta/std/meta_either_std_optional.hpp>` (or `<frt/meta/std/all.hpp>`).
    - Or include `<frt/meta/all.hpp>` (or `<frt/all.hpp>`) to pull in all built-in specializations.
- **Callable `f` in `traverse`**: `f` receives the **result object** itself (e.g.,
  `const frt::expected<Component, E>&`),
  not the unwrapped value, and must return a result type. Prefix free function names with `&` (e.g., `&toWidget`).
- **Prefer regular call syntax** over pipe (`|`) syntax for standalone calls:

  ```cpp
  frt::expected<std::vector<Component>, Error> all = frt::algorithm::sequence(results);
  frt::expected<std::vector<Widget>, Error> widgets = frt::algorithm::traverse(components, &toWidget);
  ```

- **Pipelines (`std::views`)**: Pipe syntax is appropriate at the end of a `std::views` pipeline, and `sequence` /
  `traverse` must be the final step (since they are eager and return a result object rather than a view):
    - Pipe `sequence` and `sequence_into<Container>` **without parentheses** (they are
      `std::ranges::range_adaptor_closure`
      objects taking no extra arguments).
    - Pipe `traverse(f)` and `traverse_into<Container>(f)` **with the callable `f`**.

  ```cpp
  frt::either<Error, std::vector<Window>> windows = paths
      | std::views::transform(&loadWindow)
      | frt::algorithm::sequence;

  frt::expected<std::vector<Widget>, Error> widgets = components
      | std::views::take(10)
      | frt::algorithm::traverse(&toWidget);
  ```

- **Traversing `void` results**: `traverse` can map a range of `frt::expected<void, Error>` into a non-`void`
  collection:

  ```cpp
  frt::expected<std::vector<Widget>, Error> widgets = frt::algorithm::traverse(
      statuses, [](const frt::expected<void, Error> &s) { return s.transform([] { return Widget{}; }); });
  ```

- **Custom output containers**: Use `frt::algorithm::sequence_into<Container>` or
  `frt::algorithm::traverse_into<Container>` to collect into a container other than `std::vector` (e.g., `std::list`,
  `std::set`, `std::map`):

  ```cpp
  frt::optional<std::list<Widget>> list = frt::algorithm::sequence_into<std::list>(optWidgets);
  frt::expected<std::set<Widget>, Error> set = frt::algorithm::traverse_into<std::set>(components, &toWidget);
  ```

- **Associative key-value containers** (`std::map`, `std::unordered_map`): The unwrapped output value type must be
  pair-like (`std::pair<Key, Value>`) providing `first_type` and `second_type`:

  ```cpp
  frt::expected<std::map<std::string, Widget>, Error> map =
      frt::algorithm::traverse_into<std::map>(components, &toNamedWidget);
  ```

## Customization

- **Custom result types**: To support other result types representable as an `either`, specialize
  `frt::is_result_type<R>` to `true` and specialize `frt::meta_either<R>` (`frt::either`, `frt::expected`,
  `frt::optional`, `std::expected`, and `std::optional` are supported out of the box). Neither `left_t` nor `right_t` of
  the output result type may be `void` (use `frt::void_t` for an empty left alternative).
- **Custom output containers**: To collect into a custom container that does not provide `emplace_back`, `push_back`,
  `emplace`, or `insert`, specialize `frt::meta_container<C>` (providing `add_element` and optionally `reserve`).
  Containers offering any of those methods are supported automatically.
