---
name: esp-idf-component-2
description: Use when creating, editing, or reviewing ESP-IDF components in this repository — new component scaffolding, adding files to an existing component, fixing CMakeLists.txt or idf_component.yml, configuring Kconfig options, or structuring test-apps and examples. Covers both C++ (default) and C (when the user explicitly asks for C).
---

# ESP-IDF Component 2

## Overview

This skill defines the standard structure and conventions for ESP-IDF components in this repository. Every component targets **Espressif ESP32 based** microcontrollers, uses the ESP-IDF build system (CMake + `idf_component_register`), and is consumed via the IDF Component Manager.

**Default language is C++17.** Only use C when the user explicitly asks for it.

## Quick Reference

| Aspect | C++ Component (default) | C Component (explicit request) |
| -------- | -------------------------- | ------------------------------- |
| **File extensions** | `.cpp` / `.h` | `.c` / `.h` |
| **Header guard** | `#pragma once` | `#ifndef` / `#define` / `#endif` |
| **Class naming** | PascalCase (`LedController`) | N/A |
| **Method naming** | camelCase (`registerCommand`) | snake_case (`timer_init`) |
| **Constants / enums** | UPPER_SNAKE_CASE | UPPER_SNAKE_CASE |
| **Comments** | Doxygen `@brief` / `@param` / `@return` | Same Doxygen style |
| **Implementation** | FreeRTOS tasks, C++ classes | FreeRTOS tasks, C functions |
| **Component template and Directory layout** | [component_structure.md](./references/component_structure.md) | Same reference |
| **Kconfig template** | [kconfig_template.md](./references/kconfig_template.md) | Same reference |

## Component Directory Structure

Refer to [component_structure.md](./references/component_structure.md) for the full layout.

## Workflow

### Creating a New Component

When asked to create a new component, follow these steps in order:

1. **Determine the language**: C++ by default. Only use C if the user says "C language", "pure C", "C (not C++)", or similar.
2. **Create the blank component**: Use `idf.py create-component <component-name>` in the component directory instead of manually generating boilerplate.
3. **Create a manifest file:** Use `idf.py create-manifest` in the component directory. `compote manifest create` is the modern Component Manager equivalent when Compote is installed.
4. **If `create-component` or `create-manifest` fails**, create the component files manually instead. Following [component_structure.md](./references/component_structure.md), create the mandatory files (`CMakeLists.txt`, `include/<name>.h`, at least one source file) plus `idf_component.yml` from the manifest template. Keep going with the remaining steps; do not stop the workflow because a scaffold command errored.
5. **Scaffold at the repository root** — this repo keeps each component in its own top-level directory (see `webui/`, `console2/`), not under `components/`.
6. **Write CMakeLists.txt**: list source files in `SRCS`, include dirs, dependencies.
7. **Write public header(s)** in `include/`: class declaration for C++, function declarations for C.
8. **Write implementation file(s)** at component root.
9. **Write README.md**: overview, features, architecture, usage, config table.
10. **Write LICENSE**: Apache 2.0 copy.
11. **Verify**: confirm every source file is listed in CMakeLists.txt SRCS.

### Editing an Existing Component

1. **Read the existing files first** — understand the component's patterns before making changes.
2. **Determine the existing language and its standard** — identify the programming language (C++ or C) and the dialect in use (e.g. C++17, C++20, C++23, C99). Adhere to that established standard; do not introduce constructs from a newer standard unless the user explicitly asks.
3. **Match the existing style** — naming, comment language (Russian or English), formatting, architecture patterns.
4. **If adding a new source file**: always update `CMakeLists.txt` SRCS list.
5. **If adding Kconfig options**: follow existing naming conventions and the menu hierarchy.
6. **If adding dependencies**: update both `CMakeLists.txt` (REQUIRES/PRIV_REQUIRES) and `idf_component.yml`.

### Add an existing dependency to the component

- **Check whether the dependency is already present** — without regard to version (in `idf_component.yml`, `CMakeLists.txt`, or `managed_components/`). If it already exists, do nothing and skip to the next section.
- From the project root, run
  `idf.py add-dependency "<namespace>/<component-name>^<VERSION>"`; this updates `main`
  by default. If the command fails, add the dependency manually to the manifest
  file `idf_component.yml` instead.
- Keep version constraints explicit when reproducibility matters.

### Use clear structure

- Keep public headers in `include/`.
- Keep implementation and private headers outside the public include directory.
  Add a private include directory with `PRIV_INCLUDE_DIRS` when several source
  files share private headers.
- A minimal component contains `CMakeLists.txt`, `include/<name>.h`, and source
  files. Reusable packages normally add `idf_component.yml`, `README.md`,
  `LICENSE`, and at least one example or test application. See
  [component_structure.md](./references/component_structure.md) for the full layout.

### Define clean component boundaries

- Keep the public API small and stable.
- Add Doxygen documentation for all public functions and classes. If the functions or classes already contain comments, use those comments as hints.
- Avoid leaking unrelated ESP-IDF headers through public headers unless they are part of the intended API surface.
- Prefer opaque handles, explicit init/deinit functions, and `esp_err_t` return values for non-trivial components.
- Split unrelated responsibilities into separate components instead of building one large utility component.

### Use configuration files deliberately

- Use `Kconfig` for component-local options.
- Use `Kconfig.projbuild` only when the option must appear at project scope in `menuconfig`.
- Namespace configuration symbols, for example `COMPONENT-NAME_*`.
- Every new config option should include:
  - clear prompt text
  - sensible default
  - brief help text
- After changing `Kconfig` or `Kconfig.projbuild`, ask whether to run
  `idf.py reconfigure`. A normal build detects definition changes, but changed
  defaults may not override values already stored in `sdkconfig`.

## Reusable Component Checklist

Use the creation workflow above as the standard path; this checklist splits files by *requirement* — what is strictly needed to build versus what is required for publication and reuse.

- Keep the package independent of application globals, secrets, and hardcoded
  board choices.
- Add `idf_component.yml` when Component Manager metadata or dependencies are
  needed and before normal Registry publication.
- Add a `README.md` that explains purpose, configuration, dependencies, and usage.
- Add a `LICENSE` file if the component will be shared outside the project.
- Include at least one example or test app when the behavior is non-trivial.
- Add CI that at minimum builds supported targets and validates example or test apps when they exist.
- Keep `Kconfig` options and defaults minimal and documented.
- Verify the component builds cleanly for its supported targets.

## Validation and Handoff

- Build every relevant example or test application for the component's supported
  target matrix. Follow repository CI when it defines the matrix.
- Validate package creation from the component root with
  `compote component pack --name <component-name>`.

## Avoid

- Creating a new local component before asking the user
- Exposing private implementation details in public headers
- Using `REQUIRES` when `PRIV_REQUIRES` is sufficient
- Editing generated files under `build/`
- Editing `managed_components/` or `dependencies.lock` manually
- Adding broad config churn to `sdkconfig` when defaults belong in `sdkconfig.defaults*`
