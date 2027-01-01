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
#include "rcc/rcc.h"
#include "timer/systick.h"
#include <cstdint>

namespace setup
{

/// System clock of the board (adapt; STM32F1 needs ClockSource::pll_hse above 64 MHz).
inline constexpr std::uint32_t clock_hz = 170000000U;

/**
 * @brief Configure the system clock (HSE/HSI + PLL, flash latency, prescalers).
 *
 * rcc::clock_apply_hz() derives the PLL factors, flash latency, voltage scaling
 * and prescalers from the target frequency (with a constant argument the whole
 * search is evaluated at compile time); rcc::clock_apply_raw() programs a
 * caller-provided rcc::ClockConfig instead, e.g. a constant resolved with
 * rcc::clock_resolve() at compile time. Both update SystemCoreClock. SysTick
 * and PendSV have to be re-initialised for the new frequency: SysTick keeps its
 * reload, so millis()/micros() are only correct again after systick.init().
 */
inline void clock()
{
    if (llbase::rcc::clock_apply_hz(clock_hz))
    {
        llbase::systick.init();
    }
    llbase::PendRunnable::init();
}

/**
 * @brief Restore the system clock after Stop mode.
 *
 * The controller resumes on HSI; call this after pwr::enter() returned.
 */
inline void clock_resume()
{
    if (llbase::rcc::clock_apply_hz(clock_hz))
    {
        llbase::systick.init();
    }
}

/// Reduce the system clock for low-power operation (HSI, PLL off, lowest voltage range).
inline void clock_low()
{
    if (llbase::rcc::clock_low())
    {
        llbase::systick.init();
    }
}

// Further helpers: copy what the board needs from a generic_* board - led(pin),
// tickless_timer() (needs board::tickless_timer/_ch), exti(pin, trigger, pull),
// usart1() (PA9/PA10, needs board::gpio_a9/a10), adc() (board::gpio_a0) and, on
// G4/F1, usb(). There is no board-wide setup::gpio(): every helper switches the
// clock gate of its peripheral itself with llbase::rcc::enable_clock().
//
// The LED setup of the generic_* boards (setup::led(pin)) without the helper:
//   llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioA);
//   board::gpio_led_builtin.set_output_options(llbase::gpio::Output::pushpull,
//                                              llbase::gpio::Speed::low);
//   board::gpio_led_builtin.mode_setup(llbase::gpio::Mode::output,
//                                      llbase::gpio::Resistor::none);
//   board::gpio_led_builtin.set(); // active low LED stays dark

} // namespace setup

#endif // BOARDS_OWN_BOARD_SETUP_H_
