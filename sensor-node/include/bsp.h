#ifndef BSP_H
#define BSP_H

#include <stdbool.h>
#include <stdint.h>
#include "hal_status.h"

/* The four LEDs of the STM32F407 Discovery: pins PD12 to PD15. */
typedef enum {
    BSP_LED_GREEN  = 12,
    BSP_LED_ORANGE = 13,
    BSP_LED_RED    = 14,
    BSP_LED_BLUE   = 15
} bsp_led_t;

/* 168 MHz clock, tick and LEDs. HAL_ERR_TIMEOUT: still running at 16 MHz. */
hal_status_t bsp_init(void);

/* USART2 (PA2/PA3) with interrupt reception. Call after bsp_init(). */
void bsp_console_init(uint32_t baud);
void bsp_console_write(const char *text);

/* I2C1 on PB6 (SCL) and PB9 (SDA). Call after bsp_init(). */
void bsp_i2c1_init(void);

void bsp_led_set(bsp_led_t led, bool on);
void bsp_led_toggle(bsp_led_t led);

#endif /* BSP_H */