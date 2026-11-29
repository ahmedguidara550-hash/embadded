/* A FAKE device header, used only for tests on the PC.
 * It has the same GPIO register layout as the real CMSIS header, but it is
 * plain memory: a test can write to it and read back what the driver did. */
#ifndef FAKE_STM32F4XX_H
#define FAKE_STM32F4XX_H
 
#include <stdint.h>
 
typedef struct
{
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFR[2];
} GPIO_TypeDef;
 
#endif /* FAKE_STM32F4XX_H */
