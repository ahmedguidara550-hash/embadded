#include <stdint.h>
#include "stm32f4xx.h"
#include "uart.h"
 
/* The CPU pushed 8 registers on the stack before entering the handler:
 * frame[0]=R0 frame[1]=R1 frame[2]=R2 frame[3]=R3 frame[4]=R12
 * frame[5]=LR frame[6]=PC (the instruction that failed) frame[7]=xPSR */
void hardfault_report(const uint32_t *frame)
{
    uart_puts(USART2, "\r\n*** HARDFAULT ***\r\n");
    uart_puts(USART2, "PC   = "); uart_put_hex32(USART2, frame[6]); uart_puts(USART2, "\r\n");
    uart_puts(USART2, "LR   = "); uart_put_hex32(USART2, frame[5]); uart_puts(USART2, "\r\n");
    uart_puts(USART2, "xPSR = "); uart_put_hex32(USART2, frame[7]); uart_puts(USART2, "\r\n");
    uart_puts(USART2, "CFSR = "); uart_put_hex32(USART2, SCB->CFSR); uart_puts(USART2, "\r\n");
    uart_puts(USART2, "HFSR = "); uart_put_hex32(USART2, SCB->HFSR); uart_puts(USART2, "\r\n");
    for (;;)
    {
    }
}
 
/* Which stack was in use when the fault happened? Bit 2 of LR tells us:
 * 0 = main stack (MSP), 1 = process stack (PSP). Then jump to the C function
 * with a pointer to the stacked registers in R0. "naked" = no prologue. */
__attribute__((naked)) void HardFault_Handler(void)
{
    __asm volatile (
        "tst   lr, #4          \n"
        "ite   eq              \n"
        "mrseq r0, msp         \n"
        "mrsne r0, psp         \n"
        "b     hardfault_report\n"
    );
}
