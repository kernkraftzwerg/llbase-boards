/**
 * @file
 * Board setup template: system clock and board peripheral initialization.
 *
 * Copy the own_board template into the project or into llbase-boards/boards/ and
 * adapt the clock tree and pin multiplexing to the board.
 *
 * SPDX-FileCopyrightText: NONE
 * SPDX-License-Identifier: CC0-1.0
 */
#ifndef BOARDS_OWN_BOARD_SETUP_H_
#define BOARDS_OWN_BOARD_SETUP_H_

#include "board.h"
#include "process/pendrunnable.h"
#include "timer/systick.h"

namespace setup
{

/**
 * @brief Configure the system clock (HSE/HSI + PLL, flash latency, prescalers).
 *
 * The framework provides the clock tree: rcc::clock_apply_hz() derives the PLL
 * factors, flash latency, voltage scaling and prescalers from a target
 * frequency, rcc::clock_apply_raw() programs a caller-provided rcc::ClockConfig;
 * both update SystemCoreClock. The generic_* boards wrap that in clock profiles
 * with clock(cfg)/clock_low()/clock_resume(); copy that pattern. The clock
 * function must still re-initialise SysTick (and PendSV) for the new frequency.
 */
inline void clock()
{
    llbase::systick.init();
    llbase::PendRunnable::init();
}

// There is no board-wide setup::gpio(): the generic_* boards provide
// setup::led(gpio_led_builtin) and setup::tickless_timer() instead; copy the
// helpers you need.

} // namespace setup

#endif // BOARDS_OWN_BOARD_SETUP_H_
