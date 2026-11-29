# stm32-drivers

Bare-metal drivers for the STM32F407 (Cortex-M4), written step by step. Runs in the Renode simulator, no board needed. Also runs on the STM32F4-Discovery.

## Build and run

```
./scripts/fetch_third_party.sh   # once: official ST/Arm headers
make APP=blink_cmsis             # build app/blink_cmsis.c
make APP=blink_cmsis run         # run it in the Renode simulator
make test                        # unit tests on the PC, no board needed
make APP=week6_demo run          # clock, SysTick, UART and button demo in Renode
```

## Requirements

- arm-none-eabi-gcc (xPack 15.2.1), GNU make, git
- Renode 1.17.0 for the simulator
- The PC's own gcc, for `make test`

## Status

Step 1: startup file (98 vectors), linker script, GPIO blink with raw addresses and with the CMSIS headers. Stretches: four-LED walk with BSRR, comparison with ST's Reset_Handler, and a CubeMX/HAL blink compared with register code (42 lines against 3).

Step 2: GPIO driver, clock tree (8 MHz crystal to 168 MHz with the PLL, 5 Flash wait states), 1 ms SysTick, UART2 (polled TX), EXTI button with 50 ms debounce. `demo` runs in Renode. 10 GPIO unit tests run on the PC (`make test`).