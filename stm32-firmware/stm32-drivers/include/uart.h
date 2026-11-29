#ifndef UART_H
#define UART_H
 
#include <stdint.h>
#include "stm32f4xx.h"
 
/* Initialise USART2 on PA2 (TX) and PA3 (RX): 8 data bits, no parity, 1 stop bit.
 * pclk1_hz is the APB1 clock in Hz (42000000 after clock_init_168mhz). */
void uart2_init(uint32_t pclk1_hz, uint32_t baud);
 
/* Polled transmit: waits until the transmit register is empty, then writes. */
void uart_putc(USART_TypeDef *uart, char c);
void uart_puts(USART_TypeDef *uart, const char *text);
void uart_put_u32(USART_TypeDef *uart, uint32_t value);   /* decimal */
 
#endif /* UART_H */
