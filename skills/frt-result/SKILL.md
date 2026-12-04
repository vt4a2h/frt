---
name: frt-result
description: Best practices for using result types (frt::either, frt::expected, frt::optional) from the frt C++ library. Use when writing, refactoring, or reviewing C++ code that uses frt result types.
---

# Using `frt` Result Types

The `frt` library provides three result types: `frt::either<L, R>`, `frt::expected<T, E>`, and `frt::optional<T>`.

## Core Rules

- Use result types as function return types.
- Prefer result types over other error-handling techniques (error codes, exceptions, output reference parameters, etc.).
- Consider using result types for more convenient function chaining even when a function cannot fail.
- Choose the result type that matches the semantics:
    - `frt::either<L, R>` — when neither the left nor the right alternative carries a special meaning (such as success
      or
      failure).
    - `frt::expected<T, E>` — when an operation can fail and the failure reason matters (`T` and `E` must be distinct
      types; `T` may be `void`).
    - `frt::optional<T>` — when an operation can fail (or yield no value) and the reason does not matter.
- Prefer monadic operations over plain `if-else` branching.

## API Design & Type Aliases

- Do not mix different error-handling techniques within a single function. For example, a function whose return type is
  a result type should not explicitly throw exceptions.
- Keep APIs consistent. For example, methods of a class should not mix different error-handling techniques.
- Define type aliases for result types to make code more readable. Prefer a dedicated error type so it never collides
  with `T` in `frt::expected<T, E>`:

  ```cpp
  namespace mylib
  {
  struct Error
  {
    /* ... */
  };

  template <class T = void>
  using Result = frt::expected<T, Error>;
  } // namespace mylib
  ```

## Construction, Ownership & Value Categories

- Prefer in-place construction when creating objects of any result type to avoid unnecessary temporaries:
    - `frt::expected<T, E>`: `frt::in_place_expected`, `frt::in_place_unexpected`
    - `frt::either<L, R>`: `frt::in_place_left`, `frt::in_place_right`
    - `frt::optional<T>`: `frt::in_place_opt`

  ```cpp
  return frt::expected<T, E>{frt::in_place_expected, arg1, arg2};
  return frt::expected<T, E>{frt::in_place_unexpected, errorArg};
  ```

- Chain on rvalues when returning result objects (use `std::move` for local variables) so contained values are moved
  rather than copied:

  ```cpp
  return firstOperation().and_then(&secondOperation).and_then(&thirdOperation);

  // Or with a local variable:
  auto result = firstOperation();
  // ... other actions ...
  return std::move(result).and_then(&secondOperation).and_then(&thirdOperation);
  ```

- Prefer accepting rvalue references and moving values in callbacks when consuming rvalue results:

  ```cpp
  return firstOperation()
      .and_then([](MyObject &&obj) { return doSomething(std::move(obj)); });
  ```

- Use `std::reference_wrapper` to avoid extra copies when the referenced object's lifetime is guaranteed (raw reference
  types are not allowed as alternatives):

  ```cpp
  using Ref = std::reference_wrapper<Obj>;
  using Result = frt::expected<Ref, Err>;
  ```

- Use smart pointers inside result objects when the contained objects are already dynamically allocated.
- Use `std::pair` or `std::tuple` with result types to pass multiple intermediate objects through a chain:

  ```cpp
  using Result = frt::expected<std::tuple<Obj1, Obj2, Obj3>, Err>;
  Result someIntermediateFunction();
  ```

## Callables & Inline Partial Application

- Keep inline lambdas inside monadic operations short — ideally one line, and at most around three lines.
- Prefer free functions (or member functions) over long lambdas whenever possible.
- Always prefix free function names with `&` (matching pointer-to-member syntax `&Class::method`):

  ```cpp
  return firstOperation().and_then(&secondOperation);
  ```

- If a long lambda is unavoidable, assign it to a named local variable in the function body instead of inlining it in
  the chain:

  ```cpp
  const auto secondOperation = [&captureSomethingImportant](int i) {
    // Many lines of code
    return Result{frt::in_place_expected, i};
  };

  return firstOperation().and_then(secondOperation);
  ```

- Do not use `std::bind_front` or `std::bind_back`. Use `frt`'s inline partial application instead to avoid intermediate
  wrapper objects and eager argument capture.
- When passing additional arguments to a callable, use inline partial application syntax. By default, the contained
  value is passed as the first argument:

  ```cpp
  return firstOperation().and_then(&secondOperation, arg1, arg2, arg3);
  ```

- Use inline partial application with `frt::unwrapped` to place the contained value at a different argument position,
  including when invoking member functions:

  ```cpp
  // The contained value is passed to `secondOperation` after `arg2`
  return firstOperation().and_then(&secondOperation, arg1, arg2, frt::unwrapped, arg3);

  // Invokes `manager.process(arg1, unwrappedValue)`
  return firstOperation().and_then(&Manager::process, manager, arg1, frt::unwrapped);
  ```

    - Constraints: pass at most one `frt::unwrapped` per call, never pass it as the sole extra argument, and do not use
      it
      when the active alternative is `void` (or in `optional::or_else`).

## Pattern Matching & Member vs. Free Functions

- Prefer the built-in `.match()` member function over monadic operations when:
    - inspecting or modifying the contained value in place;
    - returning a type outside the result type family (lifting monadic return-type restrictions);
    - handling both alternatives together when pattern matching is a better fit.
- Prefer built-in member functions (monadic operations and `.match()`) over the corresponding free functions
  (`frt::algorithm::*`) and pipe (`|`) syntax. Reserve `frt::algorithm::*` and pipe (`|`) syntax for generic code or
  external types adapted via `frt::meta_either` (note that pipe syntax eagerly captures arguments by value into an
  intermediate closure).