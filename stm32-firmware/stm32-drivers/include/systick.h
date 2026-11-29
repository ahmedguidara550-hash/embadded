#ifndef SYSTICK_H
#define SYSTICK_H
 
#include <stdint.h>
 
/* Start the 1 ms tick. hclk_hz is the CPU clock in Hz (168000000 after clock_init). */
void systick_init_1ms(uint32_t hclk_hz);
 
/* Milliseconds since systick_init_1ms(). Wraps around after about 49.7 days. */
uint32_t millis(void);
 
/* Wait (sleeping between interrupts) for at least ms milliseconds. */
void delay_ms(uint32_t ms);
 
#endif /* SYSTICK_H */
