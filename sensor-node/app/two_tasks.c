/* two tasks, two ways of waiting. Both want a 100 ms period and both "work" 7 ms per round.
 * vTaskDelay(100) waits 100 ms AFTER the work: the period drifts to 107 ms.
 * vTaskDelayUntil keeps the period at exactly 100 ms. Read the counters in GDB after 10 seconds. */
#include "FreeRTOS.h"
#include "task.h"
#include "bsp.h"
 
volatile uint32_t g_rounds_delay;          /* expect about  93 after 10 s */
volatile uint32_t g_rounds_until;          /* expect about 100 after 10 s */
 
static void burn_ms(uint32_t ms)           /* "work": busy for ms ticks (a higher task can still preempt it) */
{
    const TickType_t t0 = xTaskGetTickCount();
    while ((TickType_t)(xTaskGetTickCount() - t0) < pdMS_TO_TICKS(ms))
    {
    }
}
 
static void task_delay(void *arg)
{
    (void)arg;
    for (;;)
    {
        burn_ms(7U);
        g_rounds_delay++;
        bsp_led_toggle(BSP_LED_GREEN);
        vTaskDelay(pdMS_TO_TICKS(100U));                  /* 7 ms of work + 100 ms of sleep = 107 ms */
    }
}
 
static void task_until(void *arg)
{
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();
    for (;;)
    {
        burn_ms(7U);
        g_rounds_until++;
        bsp_led_toggle(BSP_LED_ORANGE);
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(100U)); /* wake at last_wake + 100 ms, whatever the work took */
    }
}
 
int main(void)
{
    (void)bsp_init();
    (void)xTaskCreate(task_delay, "delay", 128U, NULL, 2U, NULL);
    (void)xTaskCreate(task_until, "until", 128U, NULL, 2U, NULL);
    vTaskStartScheduler();
    for (;;)
    {
    }
}
