# own_board template

Copy this directory next to the available boards (`llbase-boards/boards/`) or into your
project (e.g. `<project>/boards/`) and rename it to the board id (lowercase, underscore
separated, e.g. `nucleo_g431rb`). A project-local board is found when its parent directory
is in the board search path:

```cmake
list(INSERT LLBASE_BOARDS_DIR 0 "${CMAKE_CURRENT_SOURCE_DIR}/boards")
llbase_add_board_target(my_app BOARD nucleo_g431rb SOURCES src/main.cpp INCLUDE_DIRS src)
```

`LLBASE_BOARDS_DIR` is a list of board directories searched in order (default:
`llbase-boards/boards`); it can also be set completely, e.g. via the preset
(`-DLLBASE_BOARDS_DIR=<dir>`). One board directory maps to exactly one device
(`BOARD_DEVICE`); a second device variant is a second board directory.

1. `board.cmake`: set `BOARD_MCU` (`g0`, `g4` or `f1`), `BOARD_DEVICE` (CMSIS device
   define, e.g. `STM32G431xx`), `BOARD_FLASH`, `BOARD_RAM` and optional `BOARD_SOURCES`.
2. `board.h`: declare only the GPIO pins, ADC/DAC channels, timers and peripheral
   instances the board actually uses (`namespace board`).
3. `setup.h`: implement the board clock tree and pin/peripheral setup (`namespace setup`)
   or remove the header if the application configures the hardware itself.

Use it from CMake with `llbase_add_board_target(my_app BOARD <board_id> ...)` or
`llbase_add_board(my_app BOARD <board_id>)` after `llbase_add_stm32_target(...)`.
