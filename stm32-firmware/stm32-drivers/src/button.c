#include <stdbool.h>
#include "button.h"
#include "gpio.h"
#include "systick.h"
 
static volatile uint32_t s_count = 0U;
static volatile uint32_t s_last_ms = 0U;
static volatile bool     s_seen_first = false;
 
void button_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;                 /* SYSCFG routes pins to EXTI lines */
    gpio_config(GPIOA, 0U, GPIO_MODE_INPUT, GPIO_PULL_NONE);
 
    SYSCFG->EXTICR[0] = (SYSCFG->EXTICR[0] & ~SYSCFG_EXTICR1_EXTI0) | SYSCFG_EXTICR1_EXTI0_PA;
    EXTI->RTSR |= EXTI_RTSR_TR0;                          /* trigger on the rising edge */
    EXTI->IMR  |= EXTI_IMR_MR0;                           /* unmask line 0 */
 
    NVIC_SetPriority(EXTI0_IRQn, 5U);
    NVIC_EnableIRQ(EXTI0_IRQn);
}
 
uint32_t button_count(void)
{
    return s_count;
}
 
/* Interrupt handler for EXTI line 0. Keep it SHORT. */
void EXTI0_IRQHandler(void)
{
    if ((EXTI->PR & EXTI_PR_PR0) != 0U)
    {
        EXTI->PR = EXTI_PR_PR0;                           /* clear the pending flag by writing 1 */
 
        uint32_t now = millis();
        if ((!s_seen_first) || ((now - s_last_ms) >= BUTTON_DEBOUNCE_MS))
        {
            s_seen_first = true;
            s_last_ms = now;
            s_count++;
        }
    }
}
