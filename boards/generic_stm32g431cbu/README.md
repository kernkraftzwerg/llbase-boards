# generic_stm32g431cbu

Generic reference board for STM32G431CBU (Cortex-M4F, 128 KB flash, 32 KB RAM).

- `board.h`: all GPIO pins, ADC1/ADC2 channels, DAC1 channels, TIM1/2/16, USART1/2,
  SPI1/2/3, I2C1/2/3, FDCAN1 (PB8 RX / PB9 TX), flash layout, calibration addresses and
  reference aliases.
- `setup.h`: reference setup with clock profiles (`clock_hsi16`, `clock_pll80`, `clock_pll170`;
  `clock()`/`clock_low()`/`clock_resume()`), `setup::led()`, `setup::tickless_timer()`
  (TIM16), `setup::usart1()` PA9/PA10, `setup::exti(pin, ...)`, `setup::adc()`, `setup::usb()`
  PA11/PA12.
