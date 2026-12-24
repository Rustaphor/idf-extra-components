# ESP-IDF Kconfig Template for AI Agents

> Syntax reference for generating and editing `Kconfig` / `Kconfig.projbuild` files.
> Covers all structural patterns observed across 27+ ESP-IDF extra components.

---

## 1. File Types

| File | Location | Purpose |
| ---- | -------- | ------- |
| `Kconfig` | `<component>/Kconfig` | Component options; auto-discovered by ESP-IDF build system |
| `Kconfig.projbuild` | `<example>/main/Kconfig.projbuild` | Project-level options for a specific example/test app |

Both files use **identical** syntax. The naming difference controls where options appear in `menuconfig`.

---

## 2. Structural Blocks

### 2.1 `menu` / `endmenu`

Every file is wrapped in a top-level `menu`. The title is the submenu label in `menuconfig`.

```kconfig
menu "<component-name>"

    # ... all config options, choices, sub-menus ...

endmenu
```

**With dependency** — the entire menu is hidden unless the condition is true:

```kconfig
menu "<component-name>"
    depends on SOME_CONDITION

endmenu
```

### 2.2 Nested Sub-Menus

```kconfig
menu "Parent"

    menu "Child Group A"
        config OPTION_X
            int "Option X"
            default 16
    endmenu

    menu "Child Group B"
        config OPTION_Y
            int "Option Y"
            default 32
    endmenu

endmenu
```

### 2.3 `if` / `endif` — Conditional Blocks

Groups options under a shared condition. Cleaner than repeating `depends on` on every config:

```kconfig
if SOME_FEATURE_ENABLED

    config SUB_OPTION_A
        int "Sub-option A"
        default 100

    config SUB_OPTION_B
        int "Sub-option B"
        default 200

endif  # SOME_FEATURE_ENABLED
```

---

## 3. `config` — Single Option

### 3.1 Full Form

```kconfig
config SYMBOL_NAME
    <type> "Prompt text"
    default <value>
    range <min> <max>          # int/hex only
    depends on <condition>
    select <other_symbol>      # auto-enables another symbol
    help
        Help text. Describes what the option does and when to change it.
        Multiple paragraphs supported — keep indentation consistent.
```

### 3.2 Types

| Type | Declaration | Notes |
| ---- | ----------- | ----- |
| `bool` | `bool "Prompt"` | On/Off toggle |
| `int` | `int "Prompt"` | Integer, usually with `range` |
| `string` | `string "Prompt"` | Free-form text |
| `hex` | `hex "Prompt"` | Hexadecimal, with `range` |

Type can be inline (`bool "Prompt"`) or on a separate line with `prompt "..."` on the next line. Inline is preferred.

### 3.3 Hidden Configs (no prompt)

Configs without a `prompt` are invisible in `menuconfig`. They serve as derived/mapped values:

```kconfig
# Map choice selections to an integer for C-preprocessor use
config ALGORITHM_ID
    int
    default 0 if ALGORITHM_SPEED
    default 1 if ALGORITHM_BALANCED
    default 2 if ALGORITHM_MEMORY

# Map choice to a string
config COLOR_TYPE
    string
    default "R5G6B5" if FORMAT_RGB565
    default "R8G8B8" if FORMAT_RGB888
```

---

## 4. `choice` / `endchoice` — Radio-Button Group

User picks exactly one option.

### 4.1 Basic

```kconfig
choice CHOICE_NAME
    prompt "Selection prompt"
    default DEFAULT_OPTION
    help
        Description of what this choice controls.

    config OPTION_A
        bool "Label A"

    config OPTION_B
        bool "Label B"

endchoice
```

### 4.2 With Dependencies & Selects on Items

```kconfig
choice
    prompt "Transport"
    default TRANSPORT_BLE

    config TRANSPORT_BLE
        bool "BLE"
        depends on !IDF_TARGET_ESP32S2
        select BT_ENABLED

    config TRANSPORT_SOFTAP
        bool "SoftAP"
        select LWIP_IPV4

endchoice
```

### 4.3 Conditional Defaults

Defaults are evaluated in order — the *first* satisfied condition wins:

```kconfig
choice
    prompt "Backend"
    default BACKEND_RMT if SOC_RMT_SUPPORTED
    default BACKEND_UART

    config BACKEND_RMT
        bool "RMT"
        depends on SOC_RMT_SUPPORTED

    config BACKEND_UART
        bool "UART"

endchoice
```

### 4.4 Inline `bool` Prompt (Short Form)

```kconfig
choice CHOICE_NAME
    bool "Selection prompt"       # "bool" + inline prompt
    default OPTION_A

    config OPTION_A
        bool "Option A"           # children always use "bool"

    config OPTION_B
        bool "Option B"

endchoice
```

---

## 5. Attributes

### 5.1 `default`

| Form | Example |
|------|---------|
| Literal | `default 1000` |
| Boolean | `default y` / `default n` |
| String | `default "https://example.com"` |
| Conditional | `default y if SPIRAM` |
| Symbol reference | `default MBEDTLS_SSL_IN_CONTENT_LEN` |
| Target-specific cascade | `default 15 if IDF_TARGET_ESP32` then `default 4` (fallback) |

**Multiple defaults:** first satisfied condition wins, last default is the unconditional fallback.

### 5.2 `range`

For `int` and `hex` only. Inclusive `[min, max]`:

```kconfig
range 1 8192
range 0 63
range 1000 1073741823
```

### 5.3 `depends on`

| Pattern | Example |
|---------|---------|
| Simple | `depends on SPIRAM` |
| Negation | `depends on !FEATURE_X` |
| AND | `depends on A && B` |
| OR | `depends on A \|\| B` |
| Grouped | `depends on (A \|\| B) && !C` |
| String comparison | `depends on IDF_INIT_VERSION >= "6.0"` |
| Multi-line | Use backslash `\` at end of line to continue |

**Common condition prefixes in ESP-IDF:**
- `IDF_TARGET_*` — chip target (`ESP32`, `ESP32S3`, `LINUX`, …)
- `SOC_*` — hardware capability (`SOC_RMT_SUPPORTED`, `SOC_HMAC_SUPPORTED`, …)
- `ESP_WIFI_ENABLED`, `BT_ENABLED`, `OPENTHREAD_ENABLED`, `SPIRAM` — framework features

### 5.4 `select`

Auto-enables another symbol. Multiple selects per config are allowed:

```kconfig
config FEATURE_X
    bool "Feature X"
    select MBEDTLS_HKDF_C
    select ESP_IPC_ENABLE
```

### 5.5 `help`

- Keyword `help` on its own line
- Body indented by at least 2 spaces from `help` (convention: 4 spaces)
- Paragraphs separated by an empty indented line

```kconfig
help
    First paragraph.

    Second paragraph.
```

---

## 6. Choice-to-Value Mapping (Derived Configs)

A hidden config maps a `choice` to a typed value for use in C/CMake:

```kconfig
choice FORMAT
    prompt "Output format"
    default FORMAT_RGB565

    config FORMAT_RGB565
        bool "RGB565"
    config FORMAT_RGB888
        bool "RGB888"

endchoice

# Hidden — not shown in menuconfig
config FORMAT_BPP
    int
    default 16 if FORMAT_RGB565
    default 24 if FORMAT_RGB888
```

---

## 7. `Kconfig.projbuild` Specifics

- Always uses `menu "Example Configuration"` (or similar scoped name)
- Symbol prefix is always `EXAMPLE_`
- Common option types: `string` (URLs, credentials), `int` (pins, baud rates), `bool` (CI flags, feature toggles)
- May use `choice` for transport/backend/security selection

```kconfig
menu "Example Configuration"

    config EXAMPLE_WIFI_SSID
        string "WiFi SSID"
        default "myssid"

    choice EXAMPLE_BACKEND
        bool "Backend"
        default EXAMPLE_BACKEND_UART

        config EXAMPLE_BACKEND_UART
            bool "UART"

        config EXAMPLE_BACKEND_RMT
            bool "RMT"
            depends on SOC_RMT_SUPPORTED

    endchoice

    config EXAMPLE_PIN_TX
        int "TX GPIO"
        default 4
        range 0 63

endmenu
```

---

## 8. Symbol Naming Rules

- **All symbols:** `UPPER_SNAKE_CASE`
- **Component prefix:** `<COMPONENT>_` (e.g., `LZ4_`, `COAP_`, `SOEM_`)
- **Example prefix:** `EXAMPLE_`
- **Boolean suffixes:** `_ENABLE`, `_SUPPORT`, `_USE_`
- **Limit suffixes:** `_MAX_*`, `_MIN_*`
- **Choice items:** `COMPONENT_DESCRIPTIVE_NAME`

---

## 9. Syntax Rules

1. **Indentation:** 4 spaces per level. Whitespace-sensitive — no tabs.
2. **Keywords:** `menu`, `endmenu`, `config`, `choice`, `endchoice`, `if`, `endif`, `bool`, `int`, `string`, `hex`, `prompt`, `default`, `range`, `depends on`, `select`, `help`, `source`, `comment`
3. **Quoting:** Double quotes for prompt text, help text, and string defaults.
4. **Comments:** `#` at start of line. Trailing comments on `endif`/`endmenu` are conventional (`endif  # CONDITION`).
5. **Line continuation:** `\` at end of line.
6. **Blank lines:** Separate config blocks. No blank line between a config and its `help`.
7. **Choice `bool`:** A `choice` block itself may use `bool "Prompt"` or a separate `prompt` line. Child items always use `bool "Label"`.
8. **Order of attributes:** Convention is `type` → `prompt` → `default` → `range` → `depends on` → `select` → `help`. Not enforced, but consistent.

---

## 10. Validation Checklist

When generating or editing a Kconfig file, verify:

- [ ] Correct filename: `Kconfig` or `Kconfig.projbuild`
- [ ] Top-level `menu "..."` / `endmenu` present and matching (required for files exposing visible options; hidden/derived configs may omit it)
- [ ] All `menu`, `choice`, `if` blocks have matching end keywords
- [ ] All symbols in `UPPER_SNAKE_CASE` with correct prefix (`COMPONENT_` or `EXAMPLE_`)
- [ ] `int`/`hex` configs with `range` have `default` inside the range
- [ ] `depends on` references real ESP-IDF symbols (verify against existing configs)
- [ ] `select` symbols exist and are appropriate (no circular dependencies)
- [ ] Hidden configs (no prompt) have a clear mapping purpose
- [ ] `help` describes *what* and *when to change* — not just the symbol name
- [ ] Indentation is consistent (4 spaces per level, no tabs)
- [ ] No orphaned symbols (every config is used in C or CMake code)

---

## 11. Quick Reference

| Keyword | Purpose |
|---------|---------|
| `menu "..."` / `endmenu` | Named submenu block |
| `config NAME` | Define a config symbol |
| `bool` / `int` / `string` / `hex` | Type declaration |
| `prompt "..."` | Display text in menuconfig |
| `default <v>` | Default value |
| `default <v> if <cond>` | Conditional default |
| `range <min> <max>` | Value bounds (int/hex) |
| `depends on <cond>` | Visibility condition |
| `select <sym>` | Auto-enable another symbol |
| `help` | Help text block (indented) |
| `choice` / `endchoice` | Radio-button group |
| `if <cond>` / `endif` | Conditional block |
| `#` | Comment |
| `\` | Line continuation |