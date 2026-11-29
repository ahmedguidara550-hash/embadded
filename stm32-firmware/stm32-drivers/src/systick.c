#include "systick.h"
#include "stm32f4xx.h"
 
static volatile uint32_t s_ticks = 0U;
 
/* Interrupt handler: its name comes from the vector table in startup_stm32f407.c. */
void SysTick_Handler(void)
{
    s_ticks++;
}
 
void systick_init_1ms(uint32_t hclk_hz)
{
    s_ticks = 0U;
    (void)SysTick_Config(hclk_hz / 1000U);   /* reload value, clock = CPU, interrupt on, start */
}
 
uint32_t millis(void)
{
    return s_ticks;
}
 
void delay_ms(uint32_t ms)
{
    uint32_t start = s_ticks;
    while ((s_ticks - start) < ms)           /* unsigned subtraction survives the wrap-around */
    {
        __WFI();                             /* sleep until the next interrupt */
    }
}
