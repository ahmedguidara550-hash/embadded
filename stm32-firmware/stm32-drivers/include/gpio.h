#ifndef GPIO_H
#define GPIO_H

#include <stdbool.h>
#include <stdint.h>
#include "stm32f4xx.h"

typedef enum {
    GPIO_MODE_INPUT = 0U,
    GPIO_MODE_OUTPUT = 1U,
    GPIO_MODE_AF = 2U,
    GPIO_MODE_ANALOG = 3U
}gpio_mode_t;

typedef enum{
    GPIO_PULL_NONE = 0U,
    GPIO_PULL_UP = 1U,
    GPIO_PULL_DOWN = 2U
}gpio_pull_t;

/*All functions ignore a pin number above 15. the clock of the port must be
enabled by the caller (RCC->AHB1ENR) before using the port.*/

void gpio_config(GPIO_TypeDef *port,uint8_t pin,gpio_mode_t mode,gpio_pull_t pull);
void gpio_set_af(GPIO_TypeDef *port,uint8_t pin,uint8_t af);
void gpio_write(GPIO_TypeDef *port,uint8_t pin,bool high);
void gpio_toggle(GPIO_TypeDef *port,uint8_t pin);
bool gpio_read(const GPIO_TypeDef *port,uint8_t pin);

#endif /* GPIO_H*/