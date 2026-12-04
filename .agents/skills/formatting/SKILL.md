---
name: formatting
description: Format C++ source and header files in the frt repository using clang-format. Use after creating or modifying C++ files, or when checking and fixing code formatting.
metadata:
  internal: true
---

# Formatting Guidelines for `frt`

Follow these conventions whenever formatting, creating, or modifying C++ files in this repository.

## 1. Tool & Configuration

- Use `clang-format` to format all C++ source (`.cpp`) and header (`.hpp`) files across `include/`, `test/`, and
  `benchmark/`.
- Formatting rules are defined in `.clang-format` at the repository root and picked up automatically when running
  `clang-format` on files inside the repository.
- Do not override the repository style with ad-hoc `--style=<preset>` options or manual formatting that diverges from
  `.clang-format`.

## 2. Formatting Files

- Always run `clang-format` on every created or modified C++ file before finishing a task.
- Format files in place using `-i`:
  ```bash
  clang-format -i <path/to/file.hpp> <path/to/file.cpp>
  ```

## 3. Checking Formatting

- Verify formatting without modifying files using `--dry-run --Werror`:
  ```bash
  clang-format --dry-run --Werror <path/to/file.hpp> <path/to/file.cpp>
  ```
- A zero exit code confirms the files conform to `.clang-format`; a non-zero exit code reports formatting violations.

## 4. Scope & Hygiene

- Only format files you created or modified unless explicitly asked to reformat other files, so diffs stay clean and
  focused.
- Never run `clang-format` on generated files or build artifacts under `build/`.
