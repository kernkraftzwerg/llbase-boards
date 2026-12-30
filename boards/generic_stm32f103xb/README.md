# generic_stm32f103xb

Generic reference board for STM32F103xB (Cortex-M3, 128 KB flash, 20 KB RAM).

- `board.h`: all GPIO pins, ADC1/ADC2 channels, TIM1/2/3/4, USART1/2/3, SPI1/2, I2C1/2,
  CAN1 (PA11 RX / PA12 TX, shared with USB), flash layout, temperature sensor
  characteristic and reference aliases.
- `setup.h`: reference setup with clock profiles (`clock_hsi8`, `clock_pll72`;
  `clock()`/`clock_low()`/`clock_resume()`), `setup::led()`, `setup::tickless_timer()` (TIM2),
  `setup::usart1()` PA9/PA10, `setup::exti(pin, ...)`, `setup::adc()`, `setup::usb()` PA11/PA12.
