/**
 * @file
 * Board definition template: alias only the hardware the board actually uses.
 *
 * Copy the own_board template into the project or into llbase-boards/boards/ and
 * adjust the aliases. The board directory is added to the include path, so the
 * application includes "board.h" and "setup.h".
 *
 * SPDX-FileCopyrightText: NONE
 * SPDX-License-Identifier: CC0-1.0
 */
#ifndef BOARDS_OWN_BOARD_BOARD_H_
#define BOARDS_OWN_BOARD_BOARD_H_

#include "comm/uart.h"
#include "gpio/gpio.h"
#include "timer/timer.h"
#include LLBASE_DEVICE_HEADER
#include LLBASE_LL_HEADER(gpio)

namespace board
{
using namespace llbase;

/// Built-in LED (Arduino's LED_BUILTIN), enabled with setup::led(gpio_led_builtin).
inline constexpr GPIO gpio_led_builtin(GPIOA_BASE, LL_GPIO_PIN_5);
inline UARTAsync console_uart(USART2_BASE);

// Timers reserved by llbase (setup::tickless_timer) are aliased here, e.g.:
// inline constexpr const timer::Timer &tickless_timer = tim16;
// inline constexpr const timer::TimerChannel &tickless_timer_ch = tim16_ch1;

} // namespace board

#endif // BOARDS_OWN_BOARD_BOARD_H_
