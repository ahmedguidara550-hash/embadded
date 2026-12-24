/*replace src/systick.c of stm32-drivers in the RTOS build: the kernel owns Systick now
 *(Systick_Handler is FreeRTOS's xPortSystickHandler). Same API,so i2c.c,bsp.c ... do not change.*/

#include "systick.h"
#include "FreeRTOS.h"
#include "task.h"
#include "rtos_util.h"

#if configTiCK_RATE_HZ != 1000U
#error "tick_ms() assumes a 1Khz tick: one tick is one millisecond"
#endif

status_t systick_init_1ms(uint32_t core_hz){
    (void)core_hz;  /*vTaskStartScheduler() programs Systick itself, from configCPU_CLOCK_HZ*/
    return OK;
}

void systick_on_tick(void){}
uint32_t millis(void){
    return (uint32_t)xTaskGetTickCount();  /*counts from the moment the schedular starts*/
}
uint32_t elapsed_ms(uint32_t since_ms){
    return (uint32_t)(tick_ms()- since_ms); /*unsigned subtraction survives the wrap*/
}

void delay_ms(uint32_t ms){
    vTaskDelay((TickType_t)rtos_ms_to_ticks(ms,configTiCK_RATE_HZ)); /*the task sleeps: others run*/
}