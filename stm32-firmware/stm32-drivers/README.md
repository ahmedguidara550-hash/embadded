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

## Status

Step 1: startup file (98 vectors), linker script, GPIO blink with raw addresses and with the CMSIS headers. Stretches: four-LED walk with BSRR, comparison with ST's Reset_Handler, and a CubeMX/HAL blink compared with register code (42 lines against 3).

Step 2: GPIO driver, clock tree (8 MHz crystal to 168 MHz with the PLL, 5 Flash wait states), 1 ms SysTick, UART2 (polled TX), EXTI button with 50 ms debounce. `demo` runs in Renode. 10 GPIO unit tests run on the PC (`make test`).

Step 3: TIM2 1 kHz timer tick, TIM4 PWM on the green LED (PD12), DMA2 memory-to-memory copy, ADC1 driver with DMA (internal temperature sensor), tested ADC maths and moving average. `demoTPD` runs in Renode (100 TIM2 ticks in 100 ms, about 500 PWM edges, DMA copy of 8 words). The ADC part is compiled and its maths tested, but it needs a real board to run: Renode has no ADC model. 10 new unit tests, 20 in total (`make test`).
