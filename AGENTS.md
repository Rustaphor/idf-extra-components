# AGENTS.md

## Project Overview

This repository hosts a collection of third-party C/C++ component libraries for **ESP-IDF** (Espressif IoT Development Framework), targeting Espressif ESP32 microcontrollers. Each component lives in its own top-level directory and is consumable via the **IDF Component Manager** from any ESP-IDF project.

**Tech stack:** C++17, CMake (ESP-IDF build system), FreeRTOS, YAML (component manifests).

**Architecture:** Each component contains: README documentation, code samples, and images

### Key technologies and frameworks

- Python 3.12 or higher, for ESP-IDF Toolchain
- ESP-IDF Toolckain, for build and run examples, test-apps
- Tooling: `idf.py`

## Setup Commands

### Prerequisites

- Python 3.12 or higher
- **Docker** (optional but recommended, required for Option A) — verify with `docker --version`. If absent, do not install automatically; suggest the user install it as the preferred option for a zero-setup build environment.
- **ESP-IDF Toolchain** (required for Option B) — verify with `idf.py --version`. If absent, do not install automatically; ask the user to install it manually following the [ESP-IDF Getting Started guide](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/index.html). **Stop further work** until the toolchain is available (or switch to Option A).

### Devcontainer

This project includes a devcontainer configuration (`.devcontainer/devcontainer.json`) preloaded with the `espressif/idf` Docker image and the official ESP-IDF VS Code extension. Open the repo in VS Code and choose "Reopen in Container" to get going immediately.

### Initial Setup

**Clone repository:**

```bash
git clone https://github.com/Rustaphor/idf-extra-components.git
cd idf-extra-components
```

**Docker image download**

```bash
# Pull the official ESP-IDF image
docker pull espressif/idf
```

## Development Workflow

- Headers lives under `<component-folder>/`, `<component-folder>/include`
- Source code lives under `<component-folder>/`, `<component-folder>/src`; tests under `<component-folder>/test-apps/<any-folder>/main`, `<component-folder>/test-app/main`.
- Primary CLIs (installed via entry points): `idf.py` (via Docker or local ESP-IDF), `cmake`, `ninja`

**Common building and running a test-app or example for both options:**

```bash
# Navigate to the test-app or example directory
cd <component>/test-apps/<name>   # or: cd <component>/examples/<name>

# (First time only) Full clean
idf.py fullclean

# (First time only) Set the target chip for 'linux' (Linux)
idf.py --preview set-target linux
# or Real ESP32 hardware, QEMU emulation as a real chip like 'esp32', 'esp32s3', 'esp32c3', etc.
idf.py set-target esp32

# Default build command
idf.py build

# Full clean rebuild
idf.py fullclean build

# Configure the project (optional)
idf.py menuconfig

# Run the built application (linux target — runs locally)
idf.py monitor
# or run for QEMU emulation
idf.py qemu monitor
# Press Ctrl+] to exit the monitor.

# For real hardware — flash and monitor
idf.py -p <PORT> flash monitor
# Example: idf.py -p /dev/ttyUSB0 flash monitor     (Linux)
# Example: idf.py -p COM3 flash monitor             (Windows)
```

### Option A: Docker (recommended)

**Using Docker CLI directly:**

```bash
# Run container with workspace mounted
docker run --rm -it -v ${PWD}:/home/mycomponents -w /home/mycomponents/<component-name>/test-apps/<mytest-app> -e HOME=/tmp espressif/idf
```

**Using Dev Container CLI:**

```bash
# At the start of each new terminal run script
source /opt/esp/idf/export.sh
```

### Option B: ESP-IDF locally

If you have the ESP-IDF toolchain installed natively, you can build and run test-apps directly on your machine.

**Prerequisites:**

- ESP-IDF installed and `idf.py` available in PATH. Verify: `idf.py --version`.
- Python 3.12+ with ESP-IDF virtual environment activated (usually `export.sh` / `export.fish` from your IDF installation).

### Working on a component

1. Navigate to the component directory (e.g., `console2/`, `webui/`, etc).
2. Edit the C/C++ source files and CMakeLists.txt.
3. Test your changes by building a consuming ESP-IDF project that pulls the component from your local clone (use `path:` in the dependency's `idf_component.yml` to point at your local checkout).

### Component structure

Each component follows the standard **ESP-IDF component layout**:

```
<component>/
├── README.md               # Component documentation
├── CMakeLists.txt          # idf_component_register(...)
├── idf_component.yml       # Version, description, dependencies
├── include/                # Public headers
├── *.cpp or *.c            # Implementation files
├── *.h                     # Private headers (default)
├── examples/
│   └── <example-name>/     # (optional)
└── test-apps/
    └── <test-name>/
        ├── main/
        └── CMakeLists.txt  # (optional)
```
<!-- Организация файлов не является строгой, допускается отличия от стандарта **ESP-IDF component layout** -->

### Code style

- **Language:** C++17.
- **Naming:** PascalCase for classes (`AConsole2`, `CUartConsole2`), camelCase for methods (`registerCommand`, `initialize`), UPPER_SNAKE_CASE for constants and enums (`CONSOLE_STATUS_NOT_INITIALIZED`).
- **Headers:** Use `#pragma once`.
- **Comments:** Doc-comments on public APIs use Doxygen-style `@brief` / `@param` / `@return` blocks. Implementation comments and README files are in Russian.
- **Formatting:** No auto-formatter is enforced. Match the style of the surrounding code when contributing.
- **File organization:** Public headers in `include/`, implementation in `.cpp` or `.c` files and private headers at the component root.

### Build system

- Each component registers itself with `idf_component_register()` in its `CMakeLists.txt`.
- `REQUIRES` lists public dependencies; `PRIV_REQUIRES` lists private ones that consuming projects don't need to know about.
- Component version and metadata live in `idf_component.yml`.

## Testing Instructions

- **Unit / integration testing:** There is currently no automated test suite. Testing is done manually by building a consuming ESP-IDF project and exercising the component on target hardware (or in QEMU via the devcontainer).
- **Test app:** The `<component-folder>/test-app/` or `<component-folder>/test-apps/<test-name>` directory holds a minimal unit testing harness for component.

Before submitting changes, verify:

```bash
# From any test-app(s) directory
idf.py fullclean build monitor
```

## Build and Deployment

This repository uses Markdown for documentation:

- README.md files in each component folder
- Main README.md at repository root
- Each component has its own version in its `idf_component.yml`.
- Components are **not published** to the ESP Component Registry — they are consumed directly from this GitHub repository via the IDF Component Manager's Git support.
- No local build of this repository is needed — components are meant to be consumed **from within an ESP-IDF project**.
- Version tags on this repo control which revision consumers pick up. Follow [Semantic Versioning](https://semver.org) when tagging releases.

## Additional Notes

- **Language mix:** README files and code comments are written in Russian. AGENTS.md is in English for tooling compatibility. Public API doc-comments use a mix of Russian descriptions and standard Doxygen tags.
- **RTK:** The project maintainer uses [RTK](https://github.com/Rustaphor/rtk) (Rust Token Killer) as a CLI proxy for token-optimized shell output. If you see `rtk` prefixed commands, they are automatically rewritten shell commands — the `rtk` prefix is transparent.
- **License:** Each component directory inherits the same license as the repository root (see `LICENSE` file). Individual components may include their own `LICENSE` file with identical terms.
