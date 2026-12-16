# stm32-drivers

Bare-metal drivers for the STM32F407 (Cortex-M4), written step by step. Runs in the Renode simulator, no board needed. Also runs on the STM32F4-Discovery.

## Build and run

```
./scripts/fetch_third_party.sh   # once: official ST/Arm headers
make APP=blink_cmsis             # build app/blink_cmsis.c
make APP=blink_cmsis run         # run it in the Renode simulator
make test                        # unit tests on the PC, no board needed
make APP=demo run          # clock, SysTick, UART and button demo in Renode
make APP=demoTPD run          # TIM2, PWM and DMA demo in Renode
make APP=adc_demo          # ADC demo: build only, needs a real board
```

## Requirements

- arm-none-eabi-gcc (xPack 15.2.1), GNU make, git
- Renode 1.17.0 for the simulator
- The PC's own gcc, for `make test`

## Status: v1.0

- Startup file (98 vectors), linker script with stack check
- Drivers: GPIO, clock (168 MHz), SysTick, UART (polled TX, interrupt RX with ring buffer),
  EXTI button with debounce, TIM2 + PWM, DMA2 copy, ADC (needs a board), I2C, SPI
- Sensors: BMP180 (I2C) and LM74 (SPI); command shell; HardFault reporter
- 32 unit tests run on the PC (make test)
- Everything except the ADC runs in Renode (make APP=shell run)

