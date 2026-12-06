/* Needs a real board: the Renode simulator has no ADC model. */
#include "stm32f4xx.h"
#include "adc.h"
#include "adc_math.h"
#include "clock.h"
#include "movavg.h"
#include "systick.h"
#include "uart.h"
 
#define DMA_BUFFER_SIZE 16U                       /* 16 samples: two halves of 8 */
 
static uint16_t adc_buffer[DMA_BUFFER_SIZE];     /* must live in the main SRAM */
 
static void print_temperature(const char *label, uint32_t raw)
{
    uint32_t mv = adc_raw_to_mv((uint16_t)raw, 3300U);
    int32_t  t  = adc_internal_temp_x10(mv);
    uint32_t a  = (uint32_t)((t < 0) ? -t : t);
 
    uart_puts(USART2, label);
    uart_put_u32(USART2, raw);
    uart_puts(USART2, " (");
    uart_put_u32(USART2, mv);
    uart_puts(USART2, " mV) = ");
    if (t < 0)
    {
        uart_putc(USART2, '-');
    }
    uart_put_u32(USART2, a / 10U);
    uart_putc(USART2, '.');
    uart_put_u32(USART2, a % 10U);
    uart_puts(USART2, " C\r\n");
}
 
int main(void)
{
    bool ok = clock_init_168mhz();
    systick_init_1ms(ok ? HCLK_HZ : 16000000U);
    uart2_init(ok ? PCLK1_HZ : 16000000U, 115200U);
    adc1_init();
 
    /* Part 1: one blocking conversion. */
    uint16_t raw = 0U;
    if (adc1_read(ADC_CHANNEL_TEMP_SENSOR, &raw))
    {
        print_temperature("single reading: raw ", raw);
    }
    else
    {
        uart_puts(USART2, "ADC timeout\r\n");
    }
 
    /* Part 2: the DMA fills the buffer in the background; we only average each finished half. */
    movavg_t smooth;
    (void)movavg_init(&smooth, 8U);
    adc1_dma_start(adc_buffer, DMA_BUFFER_SIZE);
 
    uint32_t last_print = millis();
    uint16_t smoothed = 0U;
    for (;;)
    {
        const uint16_t *half = NULL;
        if (adc1_dma_first_half_ready())
        {
            half = &adc_buffer[0];
        }
        else if (adc1_dma_second_half_ready())
        {
            half = &adc_buffer[DMA_BUFFER_SIZE / 2U];
        }
 
        if (half != NULL)
        {
            smoothed = movavg_add(&smooth, (uint16_t)adc_average(half, DMA_BUFFER_SIZE / 2U));
        }
 
        if ((millis() - last_print) >= 500U)
        {
            last_print = millis();
            print_temperature("smoothed: raw ", smoothed);
        }
    }
}
