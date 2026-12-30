cmake_minimum_required(VERSION 3.22)
project(my_app LANGUAGES C CXX ASM)

# Board to build: a directory name below boards/ of llbase-boards or of this
# project (<project>/boards/<name>/). Override with -DMY_APP_BOARD=<name>.
set(MY_APP_BOARD "generic_stm32g431cbu" CACHE STRING "Board name (see llbase-boards/boards)")

# Optional SVD download for the debugger: device name such as STM32G431.
# Empty (default) = no download; use an SVD from the STM32Cube installation
# instead (see README).
set(MY_APP_SVD "" CACHE STRING "Device name for the optional SVD download (empty = off)")

# Locations of the two libraries (third-party checkout by default).
set(LLBASE_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/third-party/llbase" CACHE PATH "llbase checkout")
set(LLBASE_BOARDS_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/third-party/llbase-boards" CACHE PATH "llbase-boards checkout")

add_subdirectory("${LLBASE_SOURCE}" llbase)

# llbase-boards has no CMake target - only its helper file is included.
include("${LLBASE_SOURCE}/cmake/llbase_stm32.cmake")
include("${LLBASE_BOARDS_SOURCE}/cmake/llbase_boards.cmake")

# Optional SVD download (opt-in via MY_APP_SVD -> LLBASE_SVD).
if(NOT MY_APP_SVD STREQUAL "")
    set(LLBASE_SVD "${MY_APP_SVD}")
endif()

# Project-local boards: prepend <project>/boards to the board search path.
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/boards")
    list(INSERT LLBASE_BOARDS_DIR 0 "${CMAKE_CURRENT_SOURCE_DIR}/boards")
endif()

llbase_add_board_target(my_app
    BOARD "${MY_APP_BOARD}"
    SOURCES src/main.cpp
    INCLUDE_DIRS src
)
