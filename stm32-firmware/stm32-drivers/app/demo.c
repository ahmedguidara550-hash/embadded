#include "stm32f4xx.h"
#include "button.h"
#include "clock.h"
#include "gpio.h"
#include "systick.h"
#include "uart.h"
 
int main(void)
{
    bool clock_ok = clock_init_168mhz();
    uint32_t hclk = clock_ok ? HCLK_HZ : 16000000U;
    uint32_t pclk1 = clock_ok ? PCLK1_HZ : 16000000U;
 
    systick_init_1ms(hclk);
    uart2_init(pclk1, 115200U);
    uart_puts(USART2, clock_ok ? "clock: 168 MHz OK\r\n" : "clock: FAILED, running on 16 MHz\r\n");
 
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    gpio_config(GPIOD, 12U, GPIO_MODE_OUTPUT, GPIO_PULL_NONE);
    button_init();
 
    uint32_t last_blink = 0U;
    uint32_t last_count = 0U;
 
    for (;;)
    {
        uint32_t now = millis();
        if ((now - last_blink) >= 500U)
        {
            last_blink = now;
            gpio_toggle(GPIOD, 12U);
            uart_puts(USART2, "LED toggled at ");
            uart_put_u32(USART2, now);
            uart_puts(USART2, " ms\r\n");
        }
 
        uint32_t count = button_count();
        if (count != last_count)
        {
            last_count = count;
            uart_puts(USART2, "button #");
            uart_put_u32(USART2, count);
            uart_puts(USART2, " at ");
            uart_put_u32(USART2, now);
            uart_puts(USART2, " ms\r\n");
        }
    }
}
