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
#include <cstddef>

namespace board
{
using namespace llbase;

/// Built-in LED (Arduino's LED_BUILTIN); the application configures it (the
/// generic_* boards do that with setup::led(board::gpio_led_builtin)).
inline constexpr GPIO gpio_led_builtin{GPIOA_BASE, LL_GPIO_PIN_5};

// Reference pins of the board setup helpers - declare the ones you copy:
//   gpio_a0             analog input of setup::adc()
//   gpio_a9 / gpio_a10  USART1 TX/RX of setup::usart1() (AF7 on G4, AF1 on G0)
// inline constexpr GPIO gpio_a0 {GPIOA_BASE, LL_GPIO_PIN_0};
// inline constexpr GPIO gpio_a9 {GPIOA_BASE, LL_GPIO_PIN_9};
// inline constexpr GPIO gpio_a10{GPIOA_BASE, LL_GPIO_PIN_10};

// =============================================================================
// Timers
// =============================================================================
// A timer object needs its base address plus the RCC reset register and mask;
// the register and bit names are family specific (G4/F1: RCC_APB2RSTR, G0:
// RCC_APBRSTR2).
inline constexpr timer::Timer tim16(
    TIM16_BASE,
    static_cast<std::uintptr_t>(RCC_BASE) + offsetof(RCC_TypeDef, APB2RSTR),
    RCC_APB2RSTR_TIM16RST_Msk);
inline constexpr timer::TimerChannel tim16_ch1(tim16, timer::Channel::ch1);

// Timers reserved by llbase (setup::tickless_timer) are aliased here - Alarm /
// TicklessLoop and the setup helper use these names:
inline constexpr const timer::Timer &tickless_timer = tim16;
inline constexpr const timer::TimerChannel &tickless_timer_ch = tim16_ch1;

// =============================================================================
// Peripherals
// =============================================================================
/// UART of the ISR template (board::uart1.isr()) / console.
inline UARTAsync uart1(USART1_BASE);

} // namespace board

#endif // BOARDS_OWN_BOARD_BOARD_H_
