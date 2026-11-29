
#include "stm32f4xx.h"

static void delay(volatile uint32_t count){
    while (count > 0U){
        count--;
    }
}

/* ---- NEW ---- */
static void uart_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    GPIOA->MODER &= ~(3U << (2 * 2));
    GPIOA->MODER |=  (2U << (2 * 2));
    GPIOA->AFR[0] &= ~(0xFU << (2 * 4));
    GPIOA->AFR[0] |=  (7U << (2 * 4));

    USART2->BRR = 139;
    USART2->CR1 = USART_CR1_UE | USART_CR1_TE;
}

static void uart_putc(char c)
{
    while (!(USART2->SR & USART_SR_TXE)) { }
    USART2->DR = c;
}

static void uart_puts(const char *s)
{
    while (*s) uart_putc(*s++);
}
/* ---- END NEW ---- */

int main(void){
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;       /* clock for port D */
    GPIOD->MODER &= ~GPIO_MODER_MODER12;       /* clear the mode bits of pin 12 */
    GPIOD->MODER |= GPIO_MODER_MODER12_0;      /* 01 = output */

    uart_init();                               /* NEW */
    uart_puts("Program started\n");            /* NEW */

    for(;;){
        GPIOD->BSRR = GPIO_BSRR_BS12;          /* LED on */
        uart_puts("LED on\n");                 /* NEW */
        delay(400000U);
        GPIOD->BSRR = GPIO_BSRR_BR12;          /* LED off */
        uart_puts("LED off\n");                /* NEW */
        delay(400000U);
    }
}