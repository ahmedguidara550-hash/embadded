#include <stddef.h>
#include "uart.h"
#include "gpio.h"
 
void uart2_init(uint32_t pclk1_hz, uint32_t baud)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;           /* clock for port A (PA2, PA3) */
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;          /* clock for USART2 */
 
    gpio_config(GPIOA, 2U, GPIO_MODE_AF, GPIO_PULL_NONE);
    gpio_config(GPIOA, 3U, GPIO_MODE_AF, GPIO_PULL_UP);
    gpio_set_af(GPIOA, 2U, 7U);                    /* AF7 = USART1..3 on these pins */
    gpio_set_af(GPIOA, 3U, 7U);
 
    /* With 16x oversampling, USARTDIV = fclk / (16 x baud) and BRR holds it with
     * 4 fractional bits, so BRR = fclk / baud. Add baud/2 to round to the nearest. */
    USART2->BRR = (pclk1_hz + (baud / 2U)) / baud;
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;   /* transmitter, receiver, enable */
}
 
void uart_putc(USART_TypeDef *uart, char c)
{
    while ((uart->SR & USART_SR_TXE) == 0U)        /* wait for "transmit data register empty" */
    {
    }
    uart->DR = (uint32_t)(uint8_t)c;
}
 
void uart_puts(USART_TypeDef *uart, const char *text)
{
    if ((uart == NULL) || (text == NULL))
    {
        return;
    }
    while (*text != '\0')
    {
        uart_putc(uart, *text);
        text++;
    }
}
 
void uart_put_u32(USART_TypeDef *uart, uint32_t value)
{
    char digits[10];
    uint32_t count = 0U;
 
    do
    {
        digits[count] = (char)('0' + (value % 10U));
        value /= 10U;
        count++;
    } while (value != 0U);
 
    while (count > 0U)
    {
        count--;
        uart_putc(uart, digits[count]);
    }
}
