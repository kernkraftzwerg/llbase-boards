# generic_stm32g030

Generic reference board for STM32G030x8 (Cortex-M0+, 64 KB flash, 8 KB RAM).

- `board.h`: all GPIO pins, ADC1 channels, TIM1/3/14/16/17, USART1/2, SPI1/2, I2C1/2,
  flash layout, calibration addresses and reference aliases.
- `setup.h`: reference setup with clock profiles (`clock_hsi16`, `clock_pll64`;
  `clock()`/`clock_low()`/`clock_resume()`), `setup::led()`, `setup::tickless_timer()`
  (TIM16), `setup::usart1()` PA9/PA10, `setup::exti(pin, ...)`, `setup::adc()`.
