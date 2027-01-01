/**
 * @file
 * Clock and peripheral setup helpers for the generic STM32G030 board.
 *
 * SPDX-FileCopyrightText: NONE
 * SPDX-License-Identifier: CC0-1.0
 */
#ifndef BOARDS_GENERIC_STM32G030_SETUP_H_
#define BOARDS_GENERIC_STM32G030_SETUP_H_

#include "board.h"
#include "pwr/pwr.h"
#include "timer/systick.h"
#include "process/pendrunnable.h"
#include "rcc/rcc.h"
#include "exti/exti.h"
#include "common/llassert.h"
#include <cstdint>

namespace setup
{

/**
 * @brief System clock configuration (libopencm3 style).
 *
 * Fields: hz (SYSCLK), pllm (1..8; 0 = HSI direct), plln (multiplier),
 * pllr (2, 4, 6, 8), latency (flash wait states), range (regulator 1 or 2),
 * apb1 (APB1 prescaler 1, 2, 4, 8, 16). STM32G0 has no range 1 boost mode.
 */
struct ClockConfig
{
    std::uint32_t hz;
    std::uint32_t pllm;
    std::uint32_t plln;
    std::uint32_t pllr;
    std::uint32_t latency;
    std::uint8_t range;
    std::uint32_t apb1;
};

/// HSI 16 MHz without PLL (low power, regulator range 2).
inline constexpr ClockConfig clock_hsi16{16000000U, 0U, 0U, 0U, 0U, 2U, 1U};
/// HSI + PLL 64 MHz (HSI/2 * 16 / 2, range 1, 2 wait states).
inline constexpr ClockConfig clock_pll64{64000000U, 2U, 16U, 2U, 2U, 1U, 1U};

namespace detail
{

/**
 * @brief Apply a clock configuration - the only place that changes SYSCLK.
 *
 * Translates the board profile into a register-level rcc::ClockConfig and
 * applies it with rcc::clock_apply_raw(); the profile already carries the PLL
 * factors, flash latency, voltage scaling and prescalers, so nothing is
 * derived here. On success SystemCoreClock is updated by the framework and
 * SysTick is re-initialised for the new frequency, so millis()/micros() match
 * the clock without any action by the caller.
 */
inline void clock_apply(const ClockConfig &cfg)
{
    llbase::rcc::ClockConfig raw{};
    raw.hz = cfg.hz;
    raw.source = (cfg.pllm != 0U) ? llbase::rcc::ClockSource::pll_hsi
                                  : llbase::rcc::ClockSource::hsi;
    raw.pllm = (cfg.pllm != 0U) ? cfg.pllm : 1U;
    raw.plln = cfg.plln;
    raw.pllr = (cfg.pllr != 0U) ? cfg.pllr : 1U;
    raw.latency = cfg.latency;
    raw.range = cfg.range;
    raw.apb1 = cfg.apb1;

    if (llbase::rcc::clock_apply_raw(raw))
    {
        llbase::systick.init();
    }
    llbase::PendRunnable::init();
}

/// Last profile set with clock() - restored by clock_resume(). Points to the
/// profile constant in flash, so only the pointer lives in RAM.
inline const ClockConfig *clock_normal = &clock_pll64;

/// Enable the port clock of the given pin (GPIOA..GPIOD, GPIOF on STM32G0).
inline void port_clock_enable(const llbase::gpio::Base &pin)
{
    switch (pin.base())
    {
    case GPIOA_BASE: llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioA); break;
    case GPIOB_BASE: llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioB); break;
    case GPIOC_BASE: llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioC); break;
    case GPIOD_BASE: llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioD); break;
    case GPIOF_BASE: llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioF); break;
    default: break;
    }
}

} // namespace detail

/**
 * @brief Set the system clock and remember the profile for clock_resume().
 *
 * The profile is a reference template argument, so it has to be a constant
 * with static storage duration (all clock_* profiles are) and stays in flash;
 * only the pointer in detail::clock_normal is kept in RAM.
 *
 * @tparam Cfg Clock profile (default: maximum clock, clock_pll64).
 */
template <const ClockConfig &Cfg = clock_pll64>
inline void clock()
{
    detail::clock_apply(Cfg);
    detail::clock_normal = &Cfg;
}

/// Reduce the system clock for low-power operation (HSI 16 MHz, range 2).
inline void clock_low()
{
    detail::clock_apply(clock_hsi16);
}

/**
 * @brief Restore the system clock after clock_low() or a Stop mode.
 *
 * After Stop mode the controller resumes on HSI; call this after pwr::enter()
 * returns. Re-applies the profile last set with clock().
 */
inline void clock_resume()
{
    detail::clock_apply(*detail::clock_normal);
}

/**
 * @brief Configure a LED pin as push-pull output (assumed active low).
 *
 * Switches the port clock on and drives the pin high. Boards with a fixed LED
 * alias the pin as board::gpio_led_builtin (Arduino's LED_BUILTIN) and call
 * setup::led(board::gpio_led_builtin).
 */
template <class Gpio>
inline void led(const Gpio &pin)
{
    detail::port_clock_enable(pin);
    pin.set_output_options(llbase::gpio::Output::pushpull, llbase::gpio::Speed::low);
    pin.mode_setup(llbase::gpio::Mode::output, llbase::gpio::Resistor::none);
    pin.set();
}

/**
 * @brief Configure a GPIO pin as EXTI interrupt input.
 *
 * Switches the port clock on, sets the pin to input with @p pull and configures
 * the EXTI line of the pin number (exti::setup(): routes the port, clears a
 * stale pending flag, selects the edge and enables the interrupt mask; the
 * SYSCFG/AFIO clock is enabled by exti::route()).
 *
 * Still application work: NVIC_EnableIRQ(llbase::exti::irq(pin)) and a handler
 * that forwards to llbase::exti::isr() (interrupt::Handler<exti::IrqTag, ...>).
 *
 * @param pin     GPIO pin (exactly one pin; EXTI line = pin number 0..15)
 * @param trigger edge selection (default: falling)
 * @param pull    internal pull resistor (default: pull-up)
 * @return true if the EXTI line was routed and configured
 */
template <class Gpio>
inline bool exti(const Gpio &pin,
                 llbase::exti::Trigger trigger = llbase::exti::Trigger::falling,
                 llbase::gpio::Resistor pull = llbase::gpio::Resistor::pullup)
{
    detail::port_clock_enable(pin);
    pin.mode_setup(llbase::gpio::Mode::input, pull);
    return llbase::exti::setup(pin, trigger);
}

/**
 * @brief Tickless timebase: tick rate in Hz (0.1 ms per tick).
 *
 * The timer runs at this fixed rate; the prescaler is derived from
 * SystemCoreClock in tickless_timer(), so it follows every clock profile.
 */
inline constexpr std::uint32_t tickless_tick_hz = 10000U;
/// Timer ticks per millisecond (derived from tickless_tick_hz).
inline constexpr std::uint32_t tickless_ticks_per_ms = tickless_tick_hz / 1000U;
/// Backwards-compatible alias.
inline constexpr std::uint32_t timer_ticks_per_ms = tickless_ticks_per_ms;

/**
 * @brief Timer initialization: board::tickless_timer (TIM16 on this board) as
 *        free-running 16-bit timebase for the tickless scheduler / alarm.
 *
 * The prescaler is computed from SystemCoreClock (like F_CPU in libopencm3
 * projects): 64 MHz -> 6399, 16 MHz -> 1599.
 */
inline void tickless_timer()
{
    // 1. Enable the timer clock
    llbase::rcc::enable_clock(llbase::rcc::Peripheral::tim16);

    // 2. Prescaler from the current system clock (evenly divisible, 16 bit)
    LLBASE_ASSERT(SystemCoreClock % tickless_tick_hz == 0U);
    const std::uint32_t psc = (SystemCoreClock / tickless_tick_hz) - 1U;
    LLBASE_ASSERT(psc <= 0xFFFFU);

    // 3. Hardware reset via RCC
    board::tickless_timer.reset();

    // 4. Prescaler and free-running counter (full 16-bit range)
    board::tickless_timer.set_prescaler(psc);
    board::tickless_timer.set_period(0xFFFF);

    // 5. Force update event so the prescaler is applied immediately
    LL_TIM_GenerateEvent_UPDATE(board::tickless_timer.tim());

    // 6. Enable update interrupt (for the 32-bit overflow extension in Alarm)
    board::tickless_timer.enable_irq(llbase::timer::DIER::UIE);

    // 7. Enable NVIC interrupt for TIM16 (priority 2, above PendSV)
    NVIC_SetPriority(TIM16_IRQn, 2);
    NVIC_EnableIRQ(TIM16_IRQn);

    // 8. Start timer
    board::tickless_timer.start();
}

/**
 * @brief USART1 on the fixed reference wiring: PA9 (TX) and PA10 (RX), AF1.
 *
 * Only this one wiring - other pins or USART2 are configured by the
 * application (llbase::usart::Base, pin and clock setup). The baud rate is set
 * with board::uart1.setup(baud).
 */
inline void usart1()
{
    // 1. Enable the GPIOA and USART1 clocks
    llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioA);
    llbase::rcc::enable_clock(llbase::rcc::Peripheral::usart1);

    // 3. PA9 (TX) as alternate function 1, push-pull, high speed
    board::gpio_a9.set_af(1);
    board::gpio_a9.set_output_options(llbase::gpio::Output::pushpull, llbase::gpio::Speed::high);
    board::gpio_a9.mode_setup(llbase::gpio::Mode::af, llbase::gpio::Resistor::none);

    // 4. PA10 (RX) as alternate function 1, floating
    board::gpio_a10.set_af(1);
    board::gpio_a10.mode_setup(llbase::gpio::Mode::af, llbase::gpio::Resistor::none);
}

/**
 * @brief ADC and DMA initialization: clocks, analog input (default PA0) and ADC clock.
 *
 * The ADC clock is configured here as board default; applications may override it
 * via adc::Converter::set_clock().
 */
inline void adc(const llbase::gpio::GPIO &analog_in = board::gpio_a0)
{
    detail::port_clock_enable(analog_in);
    llbase::rcc::enable_clock(llbase::rcc::Peripheral::dma1);
    llbase::rcc::enable_clock(llbase::rcc::Peripheral::adc1);
    analog_in.mode_setup(llbase::gpio::Mode::analog, llbase::gpio::Resistor::none);
    LL_ADC_SetCommonClock(__LL_ADC_COMMON_INSTANCE(ADC1), LL_ADC_CLOCK_SYNC_PCLK_DIV4);
}

} // namespace setup

#endif // BOARDS_GENERIC_STM32G030_SETUP_H_
