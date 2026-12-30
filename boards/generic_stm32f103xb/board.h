/**
 * @file
 * Generic reference board for STM32F103xB (all device resources).
 *
 * SPDX-FileCopyrightText: NONE
 * SPDX-License-Identifier: CC0-1.0
 */
#ifndef BOARDS_GENERIC_STM32F103XB_BOARD_H_
#define BOARDS_GENERIC_STM32F103XB_BOARD_H_

#include "gpio/gpio.h"
#include "analog/adc.h"
#include "dma/dma.h"
#include "timer/timer.h"
#include "comm/uart.h"
#include "spi/spi.h"
#include "i2c/i2c.h"
#include "can/can.h"
#include LLBASE_DEVICE_HEADER
#include LLBASE_LL_HEADER(gpio)
#include LLBASE_LL_HEADER(adc)
#include <cstddef>

namespace board
{
using namespace llbase;

// =============================================================================
// Port A
// =============================================================================
inline constexpr GPIO gpio_a0 (GPIOA_BASE, LL_GPIO_PIN_0);
inline constexpr adc::Channel adc1_in0(gpio_a0, LL_ADC_CHANNEL_0);
inline constexpr adc::Channel adc2_in0(gpio_a0, LL_ADC_CHANNEL_0);

inline constexpr GPIO gpio_a1 (GPIOA_BASE, LL_GPIO_PIN_1);
inline constexpr adc::Channel adc1_in1(gpio_a1, LL_ADC_CHANNEL_1);
inline constexpr adc::Channel adc2_in1(gpio_a1, LL_ADC_CHANNEL_1);

inline constexpr GPIO gpio_a2 (GPIOA_BASE, LL_GPIO_PIN_2);
inline constexpr adc::Channel adc1_in2(gpio_a2, LL_ADC_CHANNEL_2);
inline constexpr adc::Channel adc2_in2(gpio_a2, LL_ADC_CHANNEL_2);

inline constexpr GPIO gpio_a3 (GPIOA_BASE, LL_GPIO_PIN_3);
inline constexpr adc::Channel adc1_in3(gpio_a3, LL_ADC_CHANNEL_3);
inline constexpr adc::Channel adc2_in3(gpio_a3, LL_ADC_CHANNEL_3);

inline constexpr GPIO gpio_a4 (GPIOA_BASE, LL_GPIO_PIN_4);
inline constexpr adc::Channel adc1_in4(gpio_a4, LL_ADC_CHANNEL_4);
inline constexpr adc::Channel adc2_in4(gpio_a4, LL_ADC_CHANNEL_4);

inline constexpr GPIO gpio_a5 (GPIOA_BASE, LL_GPIO_PIN_5);
inline constexpr adc::Channel adc1_in5(gpio_a5, LL_ADC_CHANNEL_5);
inline constexpr adc::Channel adc2_in5(gpio_a5, LL_ADC_CHANNEL_5);

inline constexpr GPIO gpio_a6 (GPIOA_BASE, LL_GPIO_PIN_6);
inline constexpr adc::Channel adc1_in6(gpio_a6, LL_ADC_CHANNEL_6);
inline constexpr adc::Channel adc2_in6(gpio_a6, LL_ADC_CHANNEL_6);

inline constexpr GPIO gpio_a7 (GPIOA_BASE, LL_GPIO_PIN_7);
inline constexpr adc::Channel adc1_in7(gpio_a7, LL_ADC_CHANNEL_7);
inline constexpr adc::Channel adc2_in7(gpio_a7, LL_ADC_CHANNEL_7);

inline constexpr GPIO gpio_a8 (GPIOA_BASE, LL_GPIO_PIN_8);
inline constexpr GPIO gpio_a9 (GPIOA_BASE, LL_GPIO_PIN_9);
inline constexpr GPIO gpio_a10(GPIOA_BASE, LL_GPIO_PIN_10);
inline constexpr GPIO gpio_a11(GPIOA_BASE, LL_GPIO_PIN_11);
inline constexpr GPIO gpio_a12(GPIOA_BASE, LL_GPIO_PIN_12);
inline constexpr GPIO gpio_a13(GPIOA_BASE, LL_GPIO_PIN_13);
inline constexpr GPIO gpio_a14(GPIOA_BASE, LL_GPIO_PIN_14);
inline constexpr GPIO gpio_a15(GPIOA_BASE, LL_GPIO_PIN_15);

// =============================================================================
// Port B
// =============================================================================
inline constexpr GPIO gpio_b0 (GPIOB_BASE, LL_GPIO_PIN_0);
inline constexpr adc::Channel adc1_in8(gpio_b0, LL_ADC_CHANNEL_8);
inline constexpr adc::Channel adc2_in8(gpio_b0, LL_ADC_CHANNEL_8);

inline constexpr GPIO gpio_b1 (GPIOB_BASE, LL_GPIO_PIN_1);
inline constexpr adc::Channel adc1_in9(gpio_b1, LL_ADC_CHANNEL_9);
inline constexpr adc::Channel adc2_in9(gpio_b1, LL_ADC_CHANNEL_9);

inline constexpr GPIO gpio_b2 (GPIOB_BASE, LL_GPIO_PIN_2);
inline constexpr GPIO gpio_b3 (GPIOB_BASE, LL_GPIO_PIN_3);
inline constexpr GPIO gpio_b4 (GPIOB_BASE, LL_GPIO_PIN_4);
inline constexpr GPIO gpio_b5 (GPIOB_BASE, LL_GPIO_PIN_5);
inline constexpr GPIO gpio_b6 (GPIOB_BASE, LL_GPIO_PIN_6);
inline constexpr GPIO gpio_b7 (GPIOB_BASE, LL_GPIO_PIN_7);
inline constexpr GPIO gpio_b8 (GPIOB_BASE, LL_GPIO_PIN_8);
inline constexpr GPIO gpio_b9 (GPIOB_BASE, LL_GPIO_PIN_9);
inline constexpr GPIO gpio_b10(GPIOB_BASE, LL_GPIO_PIN_10);
inline constexpr GPIO gpio_b11(GPIOB_BASE, LL_GPIO_PIN_11);
inline constexpr GPIO gpio_b12(GPIOB_BASE, LL_GPIO_PIN_12);
inline constexpr GPIO gpio_b13(GPIOB_BASE, LL_GPIO_PIN_13);
inline constexpr GPIO gpio_b14(GPIOB_BASE, LL_GPIO_PIN_14);
inline constexpr GPIO gpio_b15(GPIOB_BASE, LL_GPIO_PIN_15);

// =============================================================================
// Port C
// =============================================================================
inline constexpr GPIO gpio_c13(GPIOC_BASE, LL_GPIO_PIN_13);
inline constexpr GPIO gpio_c14(GPIOC_BASE, LL_GPIO_PIN_14);
inline constexpr GPIO gpio_c15(GPIOC_BASE, LL_GPIO_PIN_15);

// =============================================================================
// Timer definitions
// =============================================================================
inline constexpr timer::Timer tim1(
    TIM1_BASE,
    static_cast<std::uintptr_t>(RCC_BASE) + offsetof(RCC_TypeDef, APB2RSTR),
    RCC_APB2RSTR_TIM1RST_Msk);
inline constexpr timer::TimerChannel tim1_ch1(tim1, timer::Channel::ch1);
inline constexpr timer::TimerChannel tim1_ch2(tim1, timer::Channel::ch2);
inline constexpr timer::TimerChannel tim1_ch3(tim1, timer::Channel::ch3);
inline constexpr timer::TimerChannel tim1_ch4(tim1, timer::Channel::ch4);

inline constexpr timer::Timer tim2(
    TIM2_BASE,
    static_cast<std::uintptr_t>(RCC_BASE) + offsetof(RCC_TypeDef, APB1RSTR),
    RCC_APB1RSTR_TIM2RST_Msk);
inline constexpr timer::TimerChannel tim2_ch1(tim2, timer::Channel::ch1);
inline constexpr timer::TimerChannel tim2_ch2(tim2, timer::Channel::ch2);
inline constexpr timer::TimerChannel tim2_ch3(tim2, timer::Channel::ch3);
inline constexpr timer::TimerChannel tim2_ch4(tim2, timer::Channel::ch4);

// -----------------------------------------------------------------------------
// Timers reserved by llbase (setup::tickless_timer): do not use them for
// application timers.
// -----------------------------------------------------------------------------
/// Timer used by setup::tickless_timer() for the tickless scheduler / alarm.
inline constexpr const timer::Timer &tickless_timer = tim2;
/// Channel of board::tickless_timer (used by Alarm / TicklessLoop).
inline constexpr const timer::TimerChannel &tickless_timer_ch = tim2_ch1;

inline constexpr timer::Timer tim3(
    TIM3_BASE,
    static_cast<std::uintptr_t>(RCC_BASE) + offsetof(RCC_TypeDef, APB1RSTR),
    RCC_APB1RSTR_TIM3RST_Msk);
inline constexpr timer::TimerChannel tim3_ch1(tim3, timer::Channel::ch1);
inline constexpr timer::TimerChannel tim3_ch2(tim3, timer::Channel::ch2);
inline constexpr timer::TimerChannel tim3_ch3(tim3, timer::Channel::ch3);
inline constexpr timer::TimerChannel tim3_ch4(tim3, timer::Channel::ch4);

inline constexpr timer::Timer tim4(
    TIM4_BASE,
    static_cast<std::uintptr_t>(RCC_BASE) + offsetof(RCC_TypeDef, APB1RSTR),
    RCC_APB1RSTR_TIM4RST_Msk);
inline constexpr timer::TimerChannel tim4_ch1(tim4, timer::Channel::ch1);
inline constexpr timer::TimerChannel tim4_ch2(tim4, timer::Channel::ch2);
inline constexpr timer::TimerChannel tim4_ch3(tim4, timer::Channel::ch3);
inline constexpr timer::TimerChannel tim4_ch4(tim4, timer::Channel::ch4);

// =============================================================================
// ADC/DMA definitions
// =============================================================================
inline constexpr adc::Channel adc1_vrefint(gpio::GPIO(0U, 0U), LL_ADC_CHANNEL_VREFINT);
inline constexpr adc::Channel adc1_tempsensor(gpio::GPIO(0U, 0U), LL_ADC_CHANNEL_TEMPSENSOR);
inline constexpr std::uintptr_t adc1_dma_base = DMA1_BASE;
inline constexpr dma::Channel adc1_dma_channel = dma::Channel::ch1;
inline constexpr std::uint32_t adc1_dma_request = 0;

// Temperature sensor characteristic (datasheet typical values, not part-calibrated).
// STM32F1 has no TS_CAL1/TS_CAL2 registers, and V25 and slope vary between parts, so
// the absolute accuracy is limited to roughly +/- 20 degC (order of magnitude / trend).
inline constexpr std::int32_t adc1_temp_v_cal_mv = 1430;
inline constexpr std::int32_t adc1_temp_cal_c = 25;
inline constexpr std::int32_t adc1_temp_slope_uv_per_c = 4300;

// =============================================================================
// UART definitions
// =============================================================================
inline UARTAsync uart1(USART1_BASE);
inline UARTAsync uart2(USART2_BASE);
inline UARTAsync uart3(USART3_BASE);

// =============================================================================
// SPI definitions
// =============================================================================
inline SPI spi1(SPI1_BASE);
inline SPI spi2(SPI2_BASE);

// =============================================================================
// I2C definitions
// =============================================================================
inline I2C i2c1(I2C1_BASE);
inline I2C i2c2(I2C2_BASE);

// =============================================================================
// Flash specifications (STM32F103xB: 128 KB flash, 1 KB page size)
// =============================================================================
inline constexpr std::size_t flash_page_size = 1024;
inline constexpr std::size_t flash_size      = 0x20000UL;
inline constexpr std::size_t flash_start     = 0x08000000UL;

// =============================================================================
// CAN definitions (CAN1 on PA11 RX / PA12 TX, no remap; the pins are shared with
// USB, so a CAN application cannot use USB at the same time); the object name
// hides the llbase::can namespace in this scope, so the module types are
// qualified in the declarations below.
// =============================================================================
inline constexpr llbase::can::Base can(CAN1_BASE);
inline constexpr IRQn_Type can_irq = USB_LP_CAN1_RX0_IRQn;

} // namespace board

#endif // BOARDS_GENERIC_STM32F103XB_BOARD_H_
