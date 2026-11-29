#include <stddef.h>
#include "gpio.h"

#define PIN_COUNT 16U

void gpio_config(GPIO_TypeDef *port,uint8_t pin,gpio_mode_t mode,gpio_pull_t pull){
    if ((port == NULL) || (pin >= PIN_COUNT)){
        return;
    }
    uint32_t shift = (uint32_t)pin * 2U; /*2bits per pin*/
    port->MODER = (port->MODER & ~(3U << shift)) | ((uint32_t)mode << shift);
    port->PUPDR = (port->PUPDR & ~(3U << shift)) | ((uint32_t)pull << shift);
}

void gpio_set_af(GPIO_TypeDef *port,uint8_t pin, uint8_t af){
    if ((port == NULL) || (pin >= PIN_COUNT) || (af > 15U)){
        return;
    }
    uint32_t reg = (pin < 8U) ? 0U : 1U; /*AFR[0] = pins 0-7,AFR[1] = pins 8-15*/
    uint32_t shift = (uint32_t)(pin & 7U) * 4U; /*4 bits per pin*/
    port->AFR[reg] = (port->AFR[reg] & ~(0xFU << shift)) | ((uint32_t)af << shift);
}

void gpio_write(GPIO_TypeDef *port,uint8_t pin,bool high){
    if ((port == NULL) || (pin >= PIN_COUNT)){
        return;
    }
    /* BSRR: low half sets pins, high half resets them.One write, no read-modify-write*/
    port->BSRR = high ? (1U << pin) : (1U << (pin + 16U));
}

void gpio_toggle(GPIO_TypeDef *port,uint8_t pin){
    if ((port == NULL) || (pin >= PIN_COUNT)){
        return;
    }
    bool is_high = ((port->ODR >> pin) & 1U) !=0U;
    gpio_write(port,pin,!is_high);
}

bool gpio_read(const GPIO_TypeDef *port,uint8_t pin){
    if ((port == NULL) || (pin >= PIN_COUNT)){
        return false;
    }
    return ((port->IDR >> pin) & 1U) != 0U;
}