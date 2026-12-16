#ifndef UART_H
#define UART_H

#include <stdbool.h>
#include <stdint.h>
#include "stm32f4xx.h"
 
/* Initialise USART2 on PA2 (TX) and PA3 (RX): 8 data bits, no parity, 1 stop bit.
 * pclk1_hz is the APB1 clock in Hz (42000000 after clock_init_168mhz). */
void uart2_init(uint32_t pclk1_hz, uint32_t baud);
 
/* Polled transmit: waits until the transmit register is empty, then writes. */
void uart_putc(USART_TypeDef *uart, char c);
void uart_puts(USART_TypeDef *uart, const char *text);
void uart_put_u32(USART_TypeDef *uart, uint32_t value);   /* decimal */
void uart_put_hex32(USART_TypeDef *uart,uint32_t value);

/*----interrupt-driven receive on USART2 (call after uart_init)----*/
void uart2_rx_irq_enable(void);

/*take one received byte out of the receive queue.returns false if it's empty*/
bool uart2_read_byte(uint8_t *byte);

/*number of bytes lost because the receive queue was full.*/
uint32_t uart2_rx_overflows(void);
 
#endif /* UART_H */
