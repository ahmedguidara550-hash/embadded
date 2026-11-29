#include "stm32f4xx.h"

#define DELAY_COUNT 200000UL

static void delay(volatile uint32_t n){
    while(n--){
    }
}

int main(void){
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    (void)RCC->AHB1ENR;

    /*PD12..PD15 as general-purpose outputs*/
    GPIOD->MODER &= ~(0xFFUL << 24);
    GPIOD->MODER |= (0x55UL << 24);

    /* PD12 -> PD13 -> PD14 -> PD15 */
    uint32_t pin = 12;
    for(;;){
        GPIOD->BSRR = (1UL << pin);
        delay(DELAY_COUNT);
        GPIOD->BSRR = (1UL << (pin + 16));
        delay(DELAY_COUNT);

        pin = (pin == 15) ? 12 : pin + 1;
    }
}