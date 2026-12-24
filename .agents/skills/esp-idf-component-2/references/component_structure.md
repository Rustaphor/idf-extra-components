# Component Structure

Every component follows this layout. Only `CMakeLists.txt`, `include/`, and at least one source file are strictly required to build. `idf_component.yml`, `README.md`, and `LICENSE` become mandatory when the component is published or reused (see [SKILL.md](../SKILL.md)). Create the mandatory files; add the rest as needed.

```
<component-name>/
├── CMakeLists.txt              # MANDATORY: idf_component_register(...)
├── include/                    # MANDATORY: public headers
│   └── <ClassName>.h           #   or <component_name>.h for C components
├── <ClassName>.cpp             # MANDATORY: implementation file(s) at component root
├── <private_header>.h          # Optional: private headers at component root
├── Kconfig                     # Optional but recommended: menuconfig options
├── idf_component.yml           # Required for publication/reuse: version, description, dependencies
├── README.md                   # Required for publication/reuse: component documentation
├── LICENSE                     # Required for publication/reuse: Apache 2.0
├── examples/                   # Optional: usage examples
│   └── <example-name>/
│       ├── CMakeLists.txt
│       └── main/
│           ├── CMakeLists.txt
│           ├── idf_component.yml
│           └── app-main.cpp
└── test-apps/                  # Optional: test applications
    └── <test-name>/
        ├── CMakeLists.txt      # (optional)
        └── main/
            ├── CMakeLists.txt
            ├── idf_component.yml (optional)
            ├── test_main.c       # Unity test runner
            └── test_<feature>.c  # Test files
```

## Naming the component directory

Use **kebab-case** for the directory name: `led-controller`, `simple-timer`, `motor-driver`. The directory name IS the component name used in `idf_component.yml` dependencies.

## File Templates

`CMakeLists.txt` is the only required template for a build. `idf_component.yml` and `README.md` become required for publication and reuse — matching the tree above.

### 1. CMakeLists.txt

Registers the component with the ESP-IDF build system. Use `REQUIRES` for public dependencies (needed by consumers), `PRIV_REQUIRES` for private ones.

**C++ template:**
```cmake
idf_component_register(SRCS "MyClass.cpp" "AnotherClass.cpp"
                    INCLUDE_DIRS "include"
                    REQUIRES <public_deps>
                    PRIV_REQUIRES <private_deps>)
```

**C template:**
```cmake
idf_component_register(SRCS "my_component.c"
                    INCLUDE_DIRS "include"
                    REQUIRES <public_deps>
                    PRIV_REQUIRES <private_deps>)
```

Key rules:
- `SRCS` lists every `.cpp` / `.c` file in the component. When adding a new source file, always update this list.
- `INCLUDE_DIRS` is always `"include"` (the public header directory).
- `REQUIRES` — list every ESP-IDF component whose headers appear in YOUR public headers.
- `PRIV_REQUIRES` — list dependencies used only in your `.cpp` files; consumers don't need them.
- Don't use CMake variables for `SRCS` unless the component has conditional sources.

### 2. idf_component.yml

The IDF Component Manager manifest. Version uses the `~` prerelease suffix convention.

```yaml
## IDF Component Manager Manifest File
version: "0.1.0~1"
description: <one-line description of what this component does>
url: https://github.com/Rustaphor/idf-extra-components/tree/main/<component-name>
dependencies:
  idf:
    version: ">=5.1"
```

Rules:
- **`version`**: Use `"X.Y.Z~N"` format. Start at `"0.1.0~1"` for new components.
- **`description`**: One sentence, plain English. Says what the component does.
- **`url`**: Points to the component's directory on the `main` branch.
- **`idf` dependency**: Always required. Use `">=5.1"` unless the component needs a newer feature.
- **Additional dependencies**: Add under `dependencies:` using the same format. For ESP-IDF components use just the component name. For ESP Registry components use `espressif/<name>`.
- **Conditional dependencies**: Use `rules:` with `if:` for platform-specific deps (see webui/idf_component.yml for an example).

### 3. README.md

Document the component. Follow this structure:

```markdown
# <Component-Name> Component

![Open Source badge](https://img.shields.io/badge/Open%20Source-Free-darkgreen?logo=opensourceinitiative)
![ESP-IDF Required badge](https://img.shields.io/badge/ESP--IDF-required-orange?logo=espressif)

ESP-IDF Toolchain Component

## Overview
<What the component does, its purpose, key design decisions. 2-3 paragraphs.>

## Features
- <Feature 1>
- <Feature 2>

## Architecture
<Describe key classes / functions and their roles.>

## Usage Example
<Show a minimal working code snippet — how to include, initialize, and use.>

## Configuration
<Table of Kconfig options with defaults.>

## Dependencies
<List of dependencies.>

## Requirements
- ESP-IDF >= <version>
- <C++17 compatible compiler> (for C++ components)

## License
Apache License Version 2.0, January 2004

## Optional but Recommended Files

### Kconfig

Full template: [kconfig_template.md](./kconfig_template.md)
