# llbase-boards

Board support definitions for [`llbase`](https://github.com/kernkraftzwerg/llbase)
applications (STM32G0, STM32G4, STM32F1).
This is a separate, optional project: applications either use a board from here or ship
their own small board header. The `llbase` framework itself contains no board definitions.

## Layout

- `boards/<board>/board.h` – resource aliases (`namespace board`) of the used hardware
- `boards/<board>/setup.h` – clock and peripheral setup helpers (`namespace setup`)
- `boards/<board>/board.cmake` – `BOARD_MCU`, `BOARD_DEVICE`, `BOARD_FLASH`, `BOARD_RAM`,
  `BOARD_SOURCES` (paths relative to the board directory)
- `cmake/llbase_boards.cmake` – `llbase_find_board()`, `llbase_add_board()`,
  `llbase_add_board_target()`
- `templates/own_board/` – skeleton for a project-specific board

Included boards:

| Board | MCU | Device | Flash / RAM |
| --- | --- | --- | --- |
| `generic_stm32g030` | g0 | `STM32G030xx` | 64K / 8K |
| `generic_stm32g431cbu` | g4 | `STM32G431xx` | 128K / 32K |
| `generic_stm32f103xb` | f1 | `STM32F103xB` | 128K / 20K |

The `generic_*` boards expose all pins and channels the device offers (GPIO pins,
ADC/DAC channels, peripheral instances) plus a generic setup (`setup.h`). They define
**no board-specific wiring aliases** (LED, button, …), because the wiring is not fixed.
Only the names the setup helpers rely on are predefined: `board::tickless_timer` /
`board::tickless_timer_ch` (reserved for `setup::tickless_timer()`), the UART objects
`board::uart1..`, the reference pins `board::gpio_a0` and PA9/PA10 (`setup::adc()`,
`setup::usart1()`) and - on G4/F1 - `board::can` / `board::can_irq`. Real boards
(Nucleo, BluePill, custom) should only alias the hardware they actually use, e.g.
`board::gpio_led_builtin` for the on-board LED.

## Usage

```cmake
add_subdirectory(third_party/llbase)   # llbase is a CMake project (INTERFACE targets)
include(${CMAKE_CURRENT_SOURCE_DIR}/third_party/llbase/cmake/llbase_stm32.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/third_party/llbase-boards/cmake/llbase_boards.cmake)

llbase_add_board_target(my_app
    BOARD generic_stm32g431cbu
    SOURCES src/main.cpp
    INCLUDE_DIRS src)
```

llbase-boards itself has no `CMakeLists.txt` (no CMake target); only the helper file
`cmake/llbase_boards.cmake` is included, and that must happen at the scope where
`llbase_add_board_target()` is called (functions defined in a subdirectory are not visible
to the parent scope).

`llbase_boards.cmake` requires the llbase CMake helper (`llbase_stm32.cmake`) to be
included first. The application includes `"board.h"` and (if needed) `"setup.h"`; exactly
one board should be selected per target. Strong peripheral handlers are provided by the
application/project header `llbase_isr.h` (template: `llbase/platform/irq/llbase_isr_example.h`,
copy: `templates/own_project/src/llbase_isr.h`).

### `llbase_add_board_target()` parameters

| Parameter | Meaning |
| --- | --- |
| `BOARD <name>` | required; board directory name below the board search path |
| `SOURCES <...>` | required; application sources |
| `INCLUDE_DIRS <...>` | additional include directories (e.g. `src` for `llbase_isr.h`) |
| `DEFINITIONS <...>` | additional compile definitions (e.g. `LLBASE_ISR_OWN_USART1`) |
| `COMPILE_OPTIONS <...>` | additional compile options |
| `FREESTANDING <bool>` | 1 = llbase startup + generated vector table + `-nodefaultlibs`; 0 = vendor `startup_*.s` + default libraries. Default: CMake variable `LLBASE_FREESTANDING`, else OFF |
| `USB_CDC <n>` | 0/1/2 USB-CDC ports (`LLBASE_USE_USB_CDC=<n>`) |
| `FLASH_ORIGIN <addr>`, `RAM_ORIGIN <addr>` | memory origins for the linker script (default `0x08000000` / `0x20000000`) |

`llbase_add_board_target()` is a wrapper around `llbase_add_stm32_target()`: MCU, device
and memory layout come from the board's `board.cmake` (`BOARD_MCU`, `BOARD_DEVICE`,
`BOARD_FLASH`, `BOARD_RAM`, optional `BOARD_SOURCES`, paths relative to the board
directory); the parameter meaning is documented in `llbase/cmake/llbase_stm32.cmake`.
`llbase_add_board(<target> BOARD <name>)` adds a board to an existing target and fails with
`FATAL_ERROR` if the board's MCU/device do not match the target. `llbase_find_board(<name>)`
loads a board and sets `LLBASE_BOARD_NAME/DIR/MCU/DEVICE/FLASH/RAM/SOURCES`.
`project(... LANGUAGES C CXX ASM)` is required for the non-freestanding build
(`FREESTANDING` = 0); otherwise CMake silently drops the vendor `startup_*.s`. With
`FREESTANDING ON` the ASM language is not needed.

## Own board in the application

Board directories are searched in `LLBASE_BOARDS_DIR`, a list of directories (first match
wins). Including `llbase_boards.cmake` sets it to `llbase-boards/boards` if it is not
already defined, so `list(INSERT ...)` prepends to the default while `set(...)` replaces
it. Relative entries are resolved against `CMAKE_CURRENT_SOURCE_DIR`.

```cmake
# use a board from <project>/boards/ and keep the generic boards available
list(INSERT LLBASE_BOARDS_DIR 0 "${CMAKE_CURRENT_SOURCE_DIR}/boards")
llbase_add_board_target(my_app BOARD mein_board SOURCES src/main.cpp INCLUDE_DIRS src)
```

```cmake
# only project-local boards (LLBASE_BOARDS_DIR replaces the default)
set(LLBASE_BOARDS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/boards")
```

```json
{ "cacheVariables": { "LLBASE_BOARDS_DIR": "${sourceDir}/boards" } }
```

Layout of a board (copy `templates/own_board/`): `boards/<name>/board.cmake`
(`BOARD_MCU`, `BOARD_DEVICE`, `BOARD_FLASH`, `BOARD_RAM`, optional `BOARD_SOURCES`),
`board.h` and optional `setup.h`. One board directory maps to exactly one device; a second
derivative is a second board directory.

## New project

The quickest start is the `templates/own_project/` skeleton:

```
my_app/
  CMakeLists.txt          llbase + llbase-boards, board selection (MY_APP_BOARD)
  CMakePresets.json       presets incl. toolchainFile and optional SVD download
  src/main.cpp            minimal Runnable blinker (setup::clock(), setup::led())
  src/llbase_isr.h        peripheral IRQ handlers (included by llbase_platform)
  boards/<board>/         optional project-local boards
  third-party/
    llbase/               llbase checkout (svn:externals, submodule or plain checkout)
    llbase-boards/        llbase-boards checkout
```

The toolchain file lives in `llbase/cmake/starm-clang.cmake`; a preset sets it as
`toolchainFile`. Build commands:

```bash
cmake --preset g431
cmake --build build/g431
```

See `templates/own_project/README.md` for the details (own checkouts via
`-DLLBASE_SOURCE=`/`-DLLBASE_BOARDS_SOURCE=`, `LANGUAGES C CXX ASM`, own boards).

## Debugger SVD

Two ways to get the device description for cortex-debug; the download is optional.

- **Without download (recommended):** use the SVD shipped with STM32Cube (central place,
  nothing to download) or omit `svdFile`: in your `.vscode/launch.json`
  `"svdFile": "<cube-bundle>/.../STM32G431.svd"` (path of your installation, e.g.
  `$CUBE_BUNDLE_PATH`).
- **With download:** set the cache variable `LLBASE_SVD` to the device name
  (`-DLLBASE_SVD=STM32G431` or in the preset) and keep it unset when you do not want it.
  `llbase_add_board_target()` then calls `llbase_fetch_stm32(<family> WITH_SVD SVD_DEVICE
  <name>)` before creating the target and the file ends up as
  `${CMAKE_BINARY_DIR}/device.svd`; in `launch.json` use
  `"svdFile": "${command:cmake.buildDirectory}/device.svd"`.

Notes: the download fetches `modm-io/cmsis-svd-stm32` (`LLBASE_STM32_SVD_TAG`, default
`main`) - a large checkout (~774 MB); offline use `FETCHCONTENT_SOURCE_DIR_STM32_SVD`. The
manual form `llbase_fetch_stm32(<family> WITH_SVD SVD_DEVICE <name>)` must be called
*before* `llbase_add_board_target()`/`llbase_add_stm32_target()` (afterwards the family
target already exists and `llbase_fetch_stm32()` returns immediately).

## Setup helpers (`setup.h`)

The helpers live in `namespace setup` (the same convention as the llbase examples'
`setup.h`); the board headers use `namespace board` for the resource aliases. Unlike the
examples' minimal setup, these helpers are the comfortable variant for own projects
(clock profiles, `led`, `exti`, `usart1`, `adc`, `usb`, `tickless_timer`). Each helper
only touches the peripheral it belongs to: `setup::clock()` programs the clock tree, every
peripheral helper switches its own clock gates on (there is no `setup::gpio()` that
pre-configures ports).

### Clocks (`setup::clock`)

Clock profiles in libopencm3 style: a `ClockConfig` struct plus predefined constants, and
`setup::clock(cfg)` selects one (default: the maximum clock of the board).

| Board | Profiles |
| --- | --- |
| `generic_stm32g431cbu` | `clock_hsi16` (16 MHz), `clock_pll80` (80 MHz), `clock_pll170` (170 MHz) |
| `generic_stm32g030` | `clock_hsi16` (16 MHz), `clock_pll64` (64 MHz) |
| `generic_stm32f103xb` | `clock_hsi8` (8 MHz HSI), `clock_pll72` (72 MHz via 8 MHz HSE) |

A project-specific clock is an own `constexpr ClockConfig` value (PLL factors, flash
latency, regulator range/boost, APB prescalers). The profile is translated into a
`llbase::rcc::ClockConfig` and programmed through `llbase::rcc::clock_apply_raw()`, so
the PLL/VCO limits (VCO input 2.66..8 MHz, VCO output 64..344 MHz on G0/G4; PLL input
4..16 MHz, PLL output 16..72 MHz on F1) stay the responsibility of the profile; a
frequency above the family maximum or an unsupported
wait state count is rejected and leaves the clock unchanged. For a target frequency
instead of explicit factors use `llbase::rcc::clock_apply_hz()`, which derives them.

```cpp
setup::clock();                   // maximum clock, remembers the profile
setup::clock(setup::clock_pll80); // explicit profile
setup::clock_low();               // HSI + low regulator range (low power)
setup::clock_resume();            // restores the last profile (also after Stop mode)
```

All four go through one `clock_apply()` helper which programs the clock via
`llbase::rcc::clock_apply_raw()` (that updates `SystemCoreClock`) and re-initialises
SysTick, so `millis()`/`micros()` match the new frequency without any action by the
application. After a Stop mode (the controller wakes up on HSI) call
`setup::clock_resume()` after `pwr::enter()` returned.

### LED (`setup::led`, `board::gpio_led_builtin`)

A generic board has no fixed LED, so `setup::gpio()` was removed. Boards with a built-in
LED alias the pin as `board::gpio_led_builtin` (like Arduino's `LED_BUILTIN`) and enable it
with `setup::led(...)`, which switches the port clock on, configures push-pull output and
drives the pin high (active-low LEDs stay dark):

```cpp
// board.h of a concrete board (Nucleo, BluePill, ...):
inline constexpr GPIO gpio_led_builtin = gpio_c13;
// application:
setup::led(board::gpio_led_builtin);
```

### Tickless timer (`setup::tickless_timer`)

The timer used by the llbase tickless scheduler / `Alarm` is an explicit alias in the board
header, so it is visible that the timer is reserved: `board::tickless_timer` and
`board::tickless_timer_ch` (TIM16/TIM16_CH1 on G0 and G4, TIM2/TIM2_CH1 on F1).
`setup::tickless_timer()` starts it with `setup::tickless_tick_hz` (10 kHz, 0.1 ms per
tick; `setup::tickless_ticks_per_ms` = 10). The prescaler is derived from
`SystemCoreClock` (libopencm3 `F_CPU` style), so it follows the profile selected with
`setup::clock()`.

### Peripheral helpers

- `setup::exti(pin, trigger, pull)` - configures a GPIO pin as EXTI interrupt input: switches
  the port clock on, sets the pin to input with the given pull resistor and configures the
  EXTI line of the pin number (`exti::setup()`: routes the port, clears a stale pending flag,
  selects the edge, enables the interrupt mask; SYSCFG/AFIO clock included). Defaults: falling
  edge, pull-up. Enabling the NVIC vector (`NVIC_EnableIRQ(llbase::exti::irq(pin))`) and the
  handler (`interrupt::Handler<exti::IrqTag, ...>` forwarding to `exti::isr()`) stay
  application work.
- `setup::usart1()` - USART1 on the fixed reference wiring: PA9 (TX) and PA10 (RX), AF7 on
  G4, AF1 on G0, default mapping on F1. Other pins or USART2/3 are application setup
  (`llbase::usart::Base`, pins, clock). The baud rate is set with `board::uart1.setup(baud)`.
- `setup::adc()` - analog input `board::gpio_a0` by default (channel differs per board);
  `setup::usb()` - USB pins and clock, available on G4 and F1 only (G0 has no USB): G4
  crystal-less via HSI48 + CRS, F1 via PLL/1.5 and therefore requiring the 72 MHz profile.

There is no 1-Wire or CAN setup in `setup.h`, and no board-wide `power()`/`debug()` wrapper:
that wiring is application specific - the application uses `llbase::systick.disable_irq()`
and `llbase::debug::set_*()` directly. The board headers keep the CAN resource aliases
(`board::can`, `board::can_irq`). All clock gates are switched with
`llbase::rcc::enable_clock(llbase::rcc::Peripheral::...)`.

## License

The board definitions and helpers are released into the public domain under
[CC0-1.0](LICENSE); files carry `SPDX-FileCopyrightText: NONE` and
`SPDX-License-Identifier: CC0-1.0`.
