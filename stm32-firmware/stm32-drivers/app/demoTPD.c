#include "stm32f4xx.h"
#include "clock.h"
#include "dma.h"
#include "gpio.h"
#include "systick.h"
#include "timer.h"
#include "uart.h"
 
static uint32_t source[8]      = {10U, 20U, 30U, 40U, 50U, 60U, 70U, 80U};
static uint32_t destination[8] = {0U};
 
int main(void)
{
    bool clock_ok = clock_init_168mhz();
    systick_init_1ms(clock_ok ? HCLK_HZ : 16000000U);
    uart2_init(clock_ok ? PCLK1_HZ : 16000000U, 115200U);
    uart_puts(USART2, " timers, PWM, DMA\r\n");
 
    /* --- DMA: copy 8 words without the CPU --- */
    bool dma_ok = dma2_copy_words(source, destination, 8U);
    uart_puts(USART2, dma_ok ? "dma: transfer complete, dst[7] = " : "dma: FAILED, dst[7] = ");
    uart_put_u32(USART2, destination[7]);
    uart_puts(USART2, "\r\n");
 
    /* --- TIM2: a 1 kHz tick, independent of SysTick --- */
    tim2_init_1khz(TIMCLK1_HZ);
    delay_ms(100U);
    uart_puts(USART2, "tim2 ticks after 100 ms of SysTick: ");
    uart_put_u32(USART2, tim2_ticks());
    uart_puts(USART2, "\r\n");
 
    /* --- PWM: the LED slowly brightens, then dims --- */
    pwm_led_init(TIMCLK1_HZ);
    uint16_t duty = 0U;
    int16_t step = 10;
    uint32_t last = millis();
    for (;;)
    {
        if ((millis() - last) >= 2U)
        {
            last = millis();
            int32_t next = (int32_t)duty + step;
            if ((next >= 1000) || (next <= 0))
            {
                step = (int16_t)(-step);
            }
            duty = (uint16_t)((int32_t)duty + step);
            pwm_led_set_permille(duty);
        }
    }
}
