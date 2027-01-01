/**
 * @file
 * Clock and peripheral setup helpers for the generic STM32G431CBU board.
 *
 * SPDX-FileCopyrightText: NONE
 * SPDX-License-Identifier: CC0-1.0
 */
#ifndef BOARDS_GENERIC_STM32G431CBU_SETUP_H_
#define BOARDS_GENERIC_STM32G431CBU_SETUP_H_

#include "board.h"
#include "pwr/pwr.h"
#include "timer/systick.h"
#include "process/pendrunnable.h"
#include "rcc/rcc.h"
#include "exti/exti.h"
#include LLBASE_LL_HEADER(rcc)
#include LLBASE_LL_HEADER(bus)
#include LLBASE_LL_HEADER(crs)
#include "common/llassert.h"
#include <cstdint>

namespace setup
{

/**
 * @brief System clock configuration (libopencm3 style).
 *
 * The predefined profiles below cover the common cases; a project-specific
 * clock is an own constexpr ClockConfig constant passed as template argument
 * to clock<cfg>(). Fields:
 *   hz      resulting SYSCLK in Hz
 *   pllm    PLL M divider (1..16); 0 selects HSI directly without PLL
 *   plln    PLL N multiplier (8..127)
 *   pllr    PLL R divider (2, 4, 6, 8) for SYSCLK
 *   latency flash wait states (FLASH_ACR.LATENCY)
 *   boost   regulator range 1 boost mode (required above 150 MHz)
 *   range   regulator voltage range (1 or 2)
 *   apb1    APB1 prescaler (1, 2, 4, 8, 16)
 *   apb2    APB2 prescaler (1, 2, 4, 8, 16)
 */
struct ClockConfig
{
    std::uint32_t hz;
    std::uint32_t pllm;
    std::uint32_t plln;
    std::uint32_t pllr;
    std::uint32_t latency;
    bool boost;
    std::uint8_t range;
    std::uint32_t apb1;
    std::uint32_t apb2;
};

/// HSI 16 MHz without PLL (low power, regulator range 2).
inline constexpr ClockConfig clock_hsi16{16000000U, 0U, 0U, 0U, 0U, false, 2U, 1U, 1U};
/// HSI + PLL 80 MHz (HSI/4 * 40 / 2, range 1, 2 wait states, no boost).
inline constexpr ClockConfig clock_pll80{80000000U, 4U, 40U, 2U, 2U, false, 1U, 1U, 1U};
/// HSI + PLL 170 MHz (HSI/4 * 85 / 2, range 1 boost, 4 wait states).
inline constexpr ClockConfig clock_pll170{170000000U, 4U, 85U, 2U, 4U, true, 1U, 1U, 1U};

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
    raw.boost = cfg.boost;
    raw.range = cfg.range;
    raw.apb1 = cfg.apb1;
    raw.apb2 = cfg.apb2;

    if (llbase::rcc::clock_apply_raw(raw))
    {
        llbase::systick.init();
    }
    llbase::PendRunnable::init();
}

/// Last profile set with clock() - restored by clock_resume(). Points to the
/// profile constant in flash, so only the pointer lives in RAM.
inline const ClockConfig *clock_normal = &clock_pll170;

/// Enable the port clock of the given pin (GPIOA..GPIOG on STM32G4).
inline void port_clock_enable(const llbase::gpio::Base &pin)
{
    switch (pin.base())
    {
    case GPIOA_BASE: llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioA); break;
    case GPIOB_BASE: llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioB); break;
    case GPIOC_BASE: llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioC); break;
    case GPIOD_BASE: llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioD); break;
    case GPIOE_BASE: llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioE); break;
    case GPIOF_BASE: llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioF); break;
    // rcc::Peripheral has no gpioG yet
    case GPIOG_BASE: LL_AHB2_GRP1_EnableClock(LL_AHB2_GRP1_PERIPH_GPIOG); break;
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
 * @tparam Cfg Clock profile (default: maximum clock, clock_pll170).
 */
template <const ClockConfig &Cfg = clock_pll170>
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
 * Switches the port clock on and drives the pin high, so an active-low LED
 * (Nucleo/BluePill) stays dark. Boards with a fixed LED alias the pin as
 * board::gpio_led_builtin (Arduino's LED_BUILTIN) and call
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
 * projects), so it matches whatever clock() selected:
 *   170 MHz -> 16999, 80 MHz -> 7999, 16 MHz -> 1599.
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
    NVIC_SetPriority(TIM1_UP_TIM16_IRQn, 2);
    NVIC_EnableIRQ(TIM1_UP_TIM16_IRQn);

    // 8. Start timer
    board::tickless_timer.start();
}

/**
 * @brief USART1 on the fixed reference wiring: PA9 (TX) and PA10 (RX), AF7.
 *
 * Only this one wiring - other pins or USART2/3 are configured by the
 * application (llbase::usart::Base, pin and clock setup). The baud rate is set
 * with board::uart1.setup(baud).
 */
inline void usart1()
{
    // 1. Enable the GPIOA and USART1 clocks
    llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioA);
    llbase::rcc::enable_clock(llbase::rcc::Peripheral::usart1);

    // 3. PA9 (TX) as alternate function 7, push-pull, high speed
    board::gpio_a9.set_af(7);
    board::gpio_a9.set_output_options(llbase::gpio::Output::pushpull, llbase::gpio::Speed::high);
    board::gpio_a9.mode_setup(llbase::gpio::Mode::af, llbase::gpio::Resistor::none);

    // 4. PA10 (RX) as alternate function 7, floating
    board::gpio_a10.set_af(7);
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
    llbase::rcc::enable_clock(llbase::rcc::Peripheral::dmamux1);
    llbase::rcc::enable_clock(llbase::rcc::Peripheral::adc1);
    analog_in.mode_setup(llbase::gpio::Mode::analog, llbase::gpio::Resistor::none);
    // ADC kernel clock asynchronous to SYSCLK; /16 keeps the sample time large even at high clock rates.
    LL_RCC_SetADCClockSource(LL_RCC_ADC12_CLKSOURCE_SYSCLK);
    LL_ADC_SetCommonClock(__LL_ADC_COMMON_INSTANCE(ADC1), LL_ADC_CLOCK_ASYNC_DIV16);
}

/**
 * @brief USB clock setup for STM32G4 (48 MHz via HSI48 with CRS auto-trimming).
 */
inline void usb()
{
    // 1. USB pins PA11/PA12 are dedicated additional functions on STM32G4
    //    (USB_DM/USB_DP) and are not routed through the AF multiplexer.
    //    Analog mode (reset state) disconnects the GPIO drivers from the USB PHY.
    //    STM32G4 has no separate VDDUSB switch (PWR_CR2.USV); the
    //    USB transceiver is powered directly from VDD (3.0 to 3.6 V).
    llbase::rcc::enable_clock(llbase::rcc::Peripheral::gpioA);
    board::gpio_a11.mode_setup(llbase::gpio::Mode::analog, llbase::gpio::Resistor::none);
    board::gpio_a12.mode_setup(llbase::gpio::Mode::analog, llbase::gpio::Resistor::none);

    // 2. Enable HSI48
    LL_RCC_HSI48_Enable();
    while (!LL_RCC_HSI48_IsReady()) {}

    // 3. Set USB clock source to HSI48
    LL_RCC_SetUSBClockSource(LL_RCC_USB_CLKSOURCE_HSI48);

    // 4. CRS (Clock Recovery System) for crystal-less USB synchronization on SOF
    llbase::rcc::enable_clock(llbase::rcc::Peripheral::crs);
    LL_CRS_SetSyncDivider(LL_CRS_SYNC_DIV_1);
    LL_CRS_SetSyncSignalSource(LL_CRS_SYNC_SOURCE_USB);
    LL_CRS_SetSyncPolarity(LL_CRS_SYNC_POLARITY_RISING);
    LL_CRS_SetReloadCounter(__LL_CRS_CALC_CALCULATE_RELOADVALUE(48000000, 1000));
    LL_CRS_SetFreqErrorLimit(34);
    LL_CRS_EnableAutoTrimming();
    LL_CRS_EnableFreqErrorCounter();
}

} // namespace setup

#endif // BOARDS_GENERIC_STM32G431CBU_SETUP_H_
