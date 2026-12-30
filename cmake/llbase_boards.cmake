# Board support helpers for llbase applications.
#
# SPDX-FileCopyrightText: NONE
# SPDX-License-Identifier: CC0-1.0
#
# Include after llbase/cmake/llbase_stm32.cmake:
#
#     include(.../llbase/cmake/llbase_stm32.cmake)
#     include(.../llbase-boards/cmake/llbase_boards.cmake)
#     llbase_add_board_target(my_app BOARD generic_stm32g431cbu
#         SOURCES src/main.cpp INCLUDE_DIRS src)
#
# A board is a directory boards/<name>/ with:
#   board.h       namespace board resource aliases of the used hardware
#   setup.h       optional clock/peripheral setup helpers (namespace setup)
#   board.cmake   BOARD_MCU, BOARD_DEVICE, BOARD_FLASH, BOARD_RAM, BOARD_SOURCES
#
# Exactly one board should be selected per target: the board directory is added
# to the include path, so "#include \"board.h\"" and "#include \"setup.h\""
# resolve to the selected board.

include_guard(GLOBAL)

# Default board search path: the boards/ directory of llbase-boards. Defined here so
# that an application can prepend its own directory with list(INSERT ...):
#   list(INSERT LLBASE_BOARDS_DIR 0 "${CMAKE_CURRENT_SOURCE_DIR}/boards")
# Setting the variable completely (set(), -D in the preset) replaces the default.
if(NOT DEFINED LLBASE_BOARDS_DIR)
    set(LLBASE_BOARDS_DIR "${CMAKE_CURRENT_LIST_DIR}/../boards")
endif()

# llbase_find_board(<name>)
#
# Loads <dir>/<name>/board.cmake for the first <dir> in LLBASE_BOARDS_DIR that
# contains the board and sets in the caller scope:
#   LLBASE_BOARD_NAME, LLBASE_BOARD_DIR, LLBASE_BOARD_MCU, LLBASE_BOARD_DEVICE,
#   LLBASE_BOARD_FLASH, LLBASE_BOARD_RAM, LLBASE_BOARD_SOURCES (absolute paths).
#
# LLBASE_BOARDS_DIR is a list of board directories (like CMAKE_MODULE_PATH);
# the first match wins. Unset -> the boards/ directory of llbase-boards is
# searched. An application prepends its own directory, e.g.
#   list(INSERT LLBASE_BOARDS_DIR 0 "${CMAKE_CURRENT_SOURCE_DIR}/boards")
# or sets it completely, e.g. -DLLBASE_BOARDS_DIR=<dir>. Relative entries are
# resolved against CMAKE_CURRENT_SOURCE_DIR.
function(llbase_find_board name)
    if(DEFINED LLBASE_BOARDS_DIR AND NOT LLBASE_BOARDS_DIR STREQUAL "")
        set(search_dirs ${LLBASE_BOARDS_DIR})
    else()
        set(search_dirs "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../boards")
    endif()

    set(board_dir "")
    set(searched_dirs "")
    foreach(dir IN LISTS search_dirs)
        if(NOT IS_ABSOLUTE "${dir}")
            get_filename_component(dir "${dir}" ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
        endif()
        list(APPEND searched_dirs "${dir}")
        if(EXISTS "${dir}/${name}/board.cmake")
            set(board_dir "${dir}/${name}")
            break()
        endif()
    endforeach()

    if(board_dir STREQUAL "")
        message(FATAL_ERROR
            "llbase_find_board: board '${name}' not found (searched: ${searched_dirs})")
    endif()

    set(BOARD_MCU "")
    set(BOARD_DEVICE "")
    set(BOARD_FLASH "")
    set(BOARD_RAM "")
    set(BOARD_SOURCES "")
    include("${board_dir}/board.cmake")

    foreach(var BOARD_MCU BOARD_DEVICE BOARD_FLASH BOARD_RAM)
        if("${${var}}" STREQUAL "")
            message(FATAL_ERROR "llbase_find_board(${name}): ${var} is not set in '${board_dir}/board.cmake'")
        endif()
    endforeach()

    set(board_sources_abs)
    foreach(src IN LISTS BOARD_SOURCES)
        if(IS_ABSOLUTE "${src}")
            list(APPEND board_sources_abs "${src}")
        else()
            list(APPEND board_sources_abs "${board_dir}/${src}")
        endif()
    endforeach()

    set(LLBASE_BOARD_NAME "${name}" PARENT_SCOPE)
    set(LLBASE_BOARD_DIR "${board_dir}" PARENT_SCOPE)
    set(LLBASE_BOARD_MCU "${BOARD_MCU}" PARENT_SCOPE)
    set(LLBASE_BOARD_DEVICE "${BOARD_DEVICE}" PARENT_SCOPE)
    set(LLBASE_BOARD_FLASH "${BOARD_FLASH}" PARENT_SCOPE)
    set(LLBASE_BOARD_RAM "${BOARD_RAM}" PARENT_SCOPE)
    set(LLBASE_BOARD_SOURCES "${board_sources_abs}" PARENT_SCOPE)
endfunction()

# llbase_add_board(<target> BOARD <name>)
#
# Adds the board include directory and optional board sources to an existing
# target created by llbase_add_stm32_target(). Verifies that the board matches
# the MCU/device of the target.
function(llbase_add_board target)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "" "BOARD" "")

    if(NOT ARG_BOARD)
        message(FATAL_ERROR "llbase_add_board(${target}): BOARD <name> is required")
    endif()
    if(NOT TARGET ${target})
        message(FATAL_ERROR "llbase_add_board(${target}): target '${target}' does not exist; create it with llbase_add_stm32_target() first")
    endif()

    llbase_find_board("${ARG_BOARD}")

    get_target_property(target_mcu ${target} LLBASE_STM32_MCU)
    get_target_property(target_device ${target} LLBASE_STM32_DEVICE)
    if(target_mcu AND NOT target_mcu STREQUAL LLBASE_BOARD_MCU)
        message(FATAL_ERROR "llbase_add_board(${target}): board '${ARG_BOARD}' is for MCU '${LLBASE_BOARD_MCU}' but the target uses '${target_mcu}'")
    endif()
    if(target_device AND NOT target_device STREQUAL LLBASE_BOARD_DEVICE)
        message(FATAL_ERROR "llbase_add_board(${target}): board '${ARG_BOARD}' is for device '${LLBASE_BOARD_DEVICE}' but the target uses '${target_device}'")
    endif()

    target_include_directories(${target} PRIVATE "${LLBASE_BOARD_DIR}")
    if(LLBASE_BOARD_SOURCES)
        target_sources(${target} PRIVATE ${LLBASE_BOARD_SOURCES})
    endif()
endfunction()

# llbase_add_board_target(<target> BOARD <name> SOURCES <...>
#     [INCLUDE_DIRS <...>] [DEFINITIONS <...>] [COMPILE_OPTIONS <...>]
#     [FREESTANDING <bool>] [USB_CDC <n>]
#     [FLASH_ORIGIN <addr>] [RAM_ORIGIN <addr>])
#
# Convenience wrapper: creates the executable via llbase_add_stm32_target()
# with the MCU, device and memory layout of the board and adds the board
# include directory/sources.
#
# Optional SVD download: set the cache variable LLBASE_SVD to the device name
# (e.g. STM32G431, default: unset = off). llbase_fetch_stm32() then runs with
# WITH_SVD before the target is created and writes device.svd into the build
# directory.
function(llbase_add_board_target target)
    cmake_parse_arguments(PARSE_ARGV 1 ARG ""
        "BOARD;FREESTANDING;USB_CDC;FLASH_ORIGIN;RAM_ORIGIN"
        "SOURCES;INCLUDE_DIRS;DEFINITIONS;COMPILE_OPTIONS")

    if(NOT ARG_BOARD OR NOT ARG_SOURCES)
        message(FATAL_ERROR "llbase_add_board_target(${target}): BOARD and SOURCES are required")
    endif()
    if(NOT COMMAND llbase_add_stm32_target)
        message(FATAL_ERROR "llbase_add_board_target(${target}): llbase_add_stm32_target() is not available; include llbase/cmake/llbase_stm32.cmake first")
    endif()

    llbase_find_board("${ARG_BOARD}")

    # Optional SVD download (opt-in): must run before llbase_add_stm32_target(),
    # which calls llbase_fetch_stm32() without WITH_SVD (early return afterwards).
    if(DEFINED LLBASE_SVD AND NOT LLBASE_SVD STREQUAL "")
        if(NOT COMMAND llbase_fetch_stm32)
            message(FATAL_ERROR "llbase_add_board_target(${target}): LLBASE_SVD requires llbase_fetch_stm32() from llbase/cmake/llbase_stm32.cmake")
        endif()
        llbase_fetch_stm32("${LLBASE_BOARD_MCU}" WITH_SVD SVD_DEVICE "${LLBASE_SVD}")
    endif()

    set(forward_args)
    if(DEFINED ARG_FREESTANDING)
        list(APPEND forward_args FREESTANDING "${ARG_FREESTANDING}")
    endif()
    if(DEFINED ARG_USB_CDC)
        list(APPEND forward_args USB_CDC "${ARG_USB_CDC}")
    endif()
    if(ARG_FLASH_ORIGIN)
        list(APPEND forward_args FLASH_ORIGIN "${ARG_FLASH_ORIGIN}")
    endif()
    if(ARG_RAM_ORIGIN)
        list(APPEND forward_args RAM_ORIGIN "${ARG_RAM_ORIGIN}")
    endif()
    if(ARG_INCLUDE_DIRS)
        list(APPEND forward_args INCLUDE_DIRS ${ARG_INCLUDE_DIRS})
    endif()
    if(ARG_DEFINITIONS)
        list(APPEND forward_args DEFINITIONS ${ARG_DEFINITIONS})
    endif()
    if(ARG_COMPILE_OPTIONS)
        list(APPEND forward_args COMPILE_OPTIONS ${ARG_COMPILE_OPTIONS})
    endif()

    llbase_add_stm32_target(${target}
        MCU "${LLBASE_BOARD_MCU}"
        DEVICE "${LLBASE_BOARD_DEVICE}"
        FLASH "${LLBASE_BOARD_FLASH}"
        RAM "${LLBASE_BOARD_RAM}"
        SOURCES ${ARG_SOURCES}
        ${forward_args}
    )
    llbase_add_board(${target} BOARD "${ARG_BOARD}")
endfunction()
