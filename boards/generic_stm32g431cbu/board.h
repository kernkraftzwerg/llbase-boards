/**
 * @file
 * Generic reference board for STM32G431CBU (all device resources).
 *
 * SPDX-FileCopyrightText: NONE
 * SPDX-License-Identifier: CC0-1.0
 */
#ifndef BOARDS_GENERIC_STM32G431CBU_BOARD_H_
#define BOARDS_GENERIC_STM32G431CBU_BOARD_H_

#include "gpio/gpio.h"
#include "analog/adc.h"
#include "analog/dac.h"
#include "dma/dma.h"
#include "timer/timer.h"
#include "comm/uart.h"
#include "spi/spi.h"
#include "i2c/i2c.h"
#include "can/can.h"
#include LLBASE_DEVICE_HEADER
#include LLBASE_LL_HEADER(gpio)
#include LLBASE_LL_HEADER(adc)
#include LLBASE_LL_HEADER(dac)
#include LLBASE_LL_HEADER(dmamux)
#include <cstddef>

namespace board
{
using namespace llbase;

// =============================================================================
// Port A
// =============================================================================
inline constexpr GPIO gpio_a0 (GPIOA_BASE, LL_GPIO_PIN_0);
inline constexpr adc::Channel adc1_in1 (gpio_a0, LL_ADC_CHANNEL_1);

inline constexpr GPIO gpio_a1 (GPIOA_BASE, LL_GPIO_PIN_1);
inline constexpr adc::Channel adc1_in2 (gpio_a1, LL_ADC_CHANNEL_2);

inline constexpr GPIO gpio_a2 (GPIOA_BASE, LL_GPIO_PIN_2);
inline constexpr adc::Channel adc1_in3 (gpio_a2, LL_ADC_CHANNEL_3);

inline constexpr GPIO gpio_a3 (GPIOA_BASE, LL_GPIO_PIN_3);
inline constexpr adc::Channel adc1_in4 (gpio_a3, LL_ADC_CHANNEL_4);

inline constexpr GPIO gpio_a4 (GPIOA_BASE, LL_GPIO_PIN_4);
inline constexpr adc::Channel adc2_in17(gpio_a4, LL_ADC_CHANNEL_17);
inline constexpr dac::Channel dac1_ch1  (gpio_a4, LL_DAC_CHANNEL_1);

inline constexpr GPIO gpio_a5 (GPIOA_BASE, LL_GPIO_PIN_5);
inline constexpr adc::Channel adc2_in13(gpio_a5, LL_ADC_CHANNEL_13);
inline constexpr dac::Channel dac1_ch2  (gpio_a5, LL_DAC_CHANNEL_2);

inline constexpr GPIO gpio_a6 (GPIOA_BASE, LL_GPIO_PIN_6);
inline constexpr adc::Channel adc2_in3 (gpio_a6, LL_ADC_CHANNEL_3);

inline constexpr GPIO gpio_a7 (GPIOA_BASE, LL_GPIO_PIN_7);
inline constexpr adc::Channel adc2_in4 (gpio_a7, LL_ADC_CHANNEL_4);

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
inline constexpr adc::Channel adc1_in15(gpio_b0, LL_ADC_CHANNEL_15);

inline constexpr GPIO gpio_b1 (GPIOB_BASE, LL_GPIO_PIN_1);
inline constexpr adc::Channel adc1_in12(gpio_b1, LL_ADC_CHANNEL_12);

inline constexpr GPIO gpio_b2 (GPIOB_BASE, LL_GPIO_PIN_2);
inline constexpr adc::Channel adc2_in12(gpio_b2, LL_ADC_CHANNEL_12);

inline constexpr GPIO gpio_b3 (GPIOB_BASE, LL_GPIO_PIN_3);
inline constexpr GPIO gpio_b4 (GPIOB_BASE, LL_GPIO_PIN_4);
inline constexpr GPIO gpio_b5 (GPIOB_BASE, LL_GPIO_PIN_5);
inline constexpr GPIO gpio_b6 (GPIOB_BASE, LL_GPIO_PIN_6);
inline constexpr GPIO gpio_b7 (GPIOB_BASE, LL_GPIO_PIN_7);
inline constexpr GPIO gpio_b8 (GPIOB_BASE, LL_GPIO_PIN_8);
inline constexpr GPIO gpio_b9 (GPIOB_BASE, LL_GPIO_PIN_9);
inline constexpr GPIO gpio_b10(GPIOB_BASE, LL_GPIO_PIN_10);

inline constexpr GPIO gpio_b11(GPIOB_BASE, LL_GPIO_PIN_11);
inline constexpr adc::Channel adc1_in14(gpio_b11, LL_ADC_CHANNEL_14);
inline constexpr adc::Channel adc2_in14(gpio_b11, LL_ADC_CHANNEL_14);

inline constexpr GPIO gpio_b12(GPIOB_BASE, LL_GPIO_PIN_12);
inline constexpr adc::Channel adc1_in11(gpio_b12, LL_ADC_CHANNEL_11);

inline constexpr GPIO gpio_b13(GPIOB_BASE, LL_GPIO_PIN_13);

inline constexpr GPIO gpio_b14(GPIOB_BASE, LL_GPIO_PIN_14);
inline constexpr adc::Channel adc1_in5 (gpio_b14, LL_ADC_CHANNEL_5);

inline constexpr GPIO gpio_b15(GPIOB_BASE, LL_GPIO_PIN_15);
inline constexpr adc::Channel adc2_in15(gpio_b15, LL_ADC_CHANNEL_15);

// =============================================================================
// Port C
// =============================================================================
inline constexpr GPIO gpio_c4 (GPIOC_BASE, LL_GPIO_PIN_4);
inline constexpr adc::Channel adc2_in5 (gpio_c4, LL_ADC_CHANNEL_5);

inline constexpr GPIO gpio_c6 (GPIOC_BASE, LL_GPIO_PIN_6);
inline constexpr GPIO gpio_c10(GPIOC_BASE, LL_GPIO_PIN_10);
inline constexpr GPIO gpio_c11(GPIOC_BASE, LL_GPIO_PIN_11);
inline constexpr GPIO gpio_c13(GPIOC_BASE, LL_GPIO_PIN_13);
inline constexpr GPIO gpio_c14(GPIOC_BASE, LL_GPIO_PIN_14);
inline constexpr GPIO gpio_c15(GPIOC_BASE, LL_GPIO_PIN_15);

// =============================================================================
// Port F & G
// =============================================================================
inline constexpr GPIO gpio_f0 (GPIOF_BASE, LL_GPIO_PIN_0);
inline constexpr adc::Channel adc1_in10(gpio_f0, LL_ADC_CHANNEL_10);

inline constexpr GPIO gpio_f1 (GPIOF_BASE, LL_GPIO_PIN_1);
inline constexpr adc::Channel adc2_in10(gpio_f1, LL_ADC_CHANNEL_10);

inline constexpr GPIO gpio_g10(GPIOG_BASE, LL_GPIO_PIN_10);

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
    static_cast<std::uintptr_t>(RCC_BASE) + offsetof(RCC_TypeDef, APB1RSTR1),
    RCC_APB1RSTR1_TIM2RST_Msk);
inline constexpr timer::TimerChannel tim2_ch1(tim2, timer::Channel::ch1);
inline constexpr timer::TimerChannel tim2_ch2(tim2, timer::Channel::ch2);
inline constexpr timer::TimerChannel tim2_ch3(tim2, timer::Channel::ch3);
inline constexpr timer::TimerChannel tim2_ch4(tim2, timer::Channel::ch4);

inline constexpr timer::Timer tim16(
    TIM16_BASE,
    static_cast<std::uintptr_t>(RCC_BASE) + offsetof(RCC_TypeDef, APB2RSTR),
    RCC_APB2RSTR_TIM16RST_Msk);
inline constexpr timer::TimerChannel tim16_ch1(tim16, timer::Channel::ch1);

// -----------------------------------------------------------------------------
// Timers reserved by llbase (setup::tickless_timer): do not use them for
// application timers.
// -----------------------------------------------------------------------------
/// Timer used by setup::tickless_timer() for the tickless scheduler / alarm.
inline constexpr const timer::Timer &tickless_timer = tim16;
/// Channel of board::tickless_timer (used by Alarm / TicklessLoop).
inline constexpr const timer::TimerChannel &tickless_timer_ch = tim16_ch1;

// =============================================================================
// ADC/DMA definitions
// =============================================================================
inline constexpr adc::Channel adc1_vrefint(gpio::GPIO(0U, 0U), LL_ADC_CHANNEL_VREFINT);
inline constexpr adc::Channel adc1_tempsensor(gpio::GPIO(0U, 0U), LL_ADC_CHANNEL_TEMPSENSOR_ADC1);
inline constexpr std::uintptr_t adc1_dma_base = DMA1_BASE;
inline constexpr dma::Channel adc1_dma_channel = dma::Channel::ch1;
inline constexpr std::uint32_t adc1_dma_request = LL_DMAMUX_REQ_ADC1;

// Factory VREFINT calibration in system memory (at VREF = 3.0 V).
inline constexpr std::uintptr_t adc1_vrefint_cal_addr = 0x1FFF75AAUL;
inline constexpr std::uint32_t adc1_vrefint_cal_vref_mv = 3000;

// Factory temperature calibration (TS_CAL1/TS_CAL2) in system memory.
// Calibrated at VREF = 3.0 V; TS_CAL2 is at 130 °C (datasheet DS12589,
// the LL header incorrectly states 110 °C).
inline constexpr std::uintptr_t adc1_temp_cal1_addr = 0x1FFF75A8UL;
inline constexpr std::uintptr_t adc1_temp_cal2_addr = 0x1FFF75CAUL;
inline constexpr std::int32_t adc1_temp_cal1_c = 30;
inline constexpr std::int32_t adc1_temp_cal2_c = 130;
inline constexpr std::uint32_t adc1_temp_cal_vref_mv = 3000;

// =============================================================================
// UART definitions
// =============================================================================
inline UARTAsync uart1(USART1_BASE);
inline UARTAsync uart2(USART2_BASE);

// =============================================================================
// SPI definitions
// =============================================================================
inline SPI spi1(SPI1_BASE);
inline SPI spi2(SPI2_BASE);
inline SPI spi3(SPI3_BASE);

// =============================================================================
// I2C definitions
// =============================================================================
inline I2C i2c1(I2C1_BASE);
inline I2C i2c2(I2C2_BASE);
inline I2C i2c3(I2C3_BASE);

// =============================================================================
// Flash specifications (STM32G431xB: 128 KB flash, 2 KB page size)
// =============================================================================
inline constexpr std::size_t flash_page_size = 2048;
inline constexpr std::size_t flash_size      = 0x20000UL;
inline constexpr std::size_t flash_start     = 0x08000000UL;

// =============================================================================
// CAN definitions (FDCAN1 on PB8 RX / PB9 TX, alternate function 9); the object
// name hides the llbase::can namespace in this scope, so the module types are
// qualified in the declarations below.
// =============================================================================
inline constexpr llbase::can::Base can(FDCAN1_BASE);
inline constexpr IRQn_Type can_irq = FDCAN1_IT0_IRQn;

} // namespace board

#endif // BOARDS_GENERIC_STM32G431CBU_BOARD_H_
