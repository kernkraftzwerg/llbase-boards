# own_project template

Minimal application skeleton for `llbase` + `llbase-boards`. Copy this directory to a new
project and place the two checkouts in `third-party/llbase` and `third-party/llbase-boards`
(`svn:externals`, submodule or plain checkout). Already existing checkouts are used via
`-DLLBASE_SOURCE=<dir>` and `-DLLBASE_BOARDS_SOURCE=<dir>` (e.g. `../lib/llbase`).

```
CMakeLists.txt        board selection (MY_APP_BOARD), optional SVD (MY_APP_SVD)
CMakePresets.json     presets g431 (no SVD download) and g431-svd (device.svd download)
src/main.cpp          clock, LED and a 500 ms Runnable blinker
src/llbase_isr.h      project-wide peripheral IRQ handlers (included by llbase_platform)
boards/<board>/       optional project-local boards (see templates/own_board)
```

## Build

```bash
cmake --preset g431
cmake --build build/g431
```

Board: `generic_stm32g431cbu` by default; choose another board with
`-DMY_APP_BOARD=generic_stm32g030` or in the preset. `project(my_app LANGUAGES C CXX ASM)`
is required: without the ASM language CMake silently drops the vendor `startup_*.s` of the
non-freestanding build (alternatively pass `FREESTANDING ON` to `llbase_add_board_target`).

Own board: copy `templates/own_board/` to `boards/<name>/`; the CMakeLists prepends
`<project>/boards` to `LLBASE_BOARDS_DIR`. Select it with `-DMY_APP_BOARD=<name>`.

## Debugger SVD

Both variants are supported; the CMakeLists/README of llbase-boards describe the details.

- **No download (default, preset `g431`):** point `svdFile` in your `.vscode/launch.json` at the
  SVD of your STM32Cube installation (central place, no extra files) or omit `svdFile`.
- **Download (preset `g431-svd`, `-DMY_APP_SVD=STM32G431`):** CMake runs
  `llbase_fetch_stm32(<family> WITH_SVD SVD_DEVICE <name>)` and copies `device.svd` into the
  build directory; use `"svdFile": "${command:cmake.buildDirectory}/device.svd"`. The
  download is the `modm-io/cmsis-svd-stm32` repository (large checkout, ~774 MB).

`src/llbase_isr.h` belongs to the `llbase_platform` wiring unit; do not include it from
`main.cpp` (duplicate handler definitions).
