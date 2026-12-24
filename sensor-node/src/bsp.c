#include "bsp.h"
#include "stm32f4xx.h"
#include "clock.h"
#include "gpio.h"
#include "i2c.h"
#include "systick.h"
#include "uart.h"

#define HSI_HZ 16000000U

/* Real clock speeds: they stay at 16 MHz if the crystal or PLL fails. */
static uint32_t s_hclk_hz  = HSI_HZ;
static uint32_t s_pclk1_hz = HSI_HZ;

status_t bsp_init(void)
{
    const bool fast = clock_init_168mhz();
    if (fast)
    {
        s_hclk_hz  = HCLK_HZ;
        s_pclk1_hz = PCLK1_HZ;
    }
    systick_init_1ms(s_hclk_hz);

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    for (uint8_t pin = (uint8_t)BSP_LED_GREEN; pin <= (uint8_t)BSP_LED_BLUE; pin++)
    {
        gpio_config(GPIOD, pin, GPIO_MODE_OUTPUT, GPIO_PULL_NONE);
    }
    return fast ? OK : ERR_TIMEOUT;
}

void bsp_console_init(uint32_t baud)
{
    uart2_init(s_pclk1_hz, baud);
    uart2_rx_irq_enable();
}

void bsp_console_write(const char *text)
{
    uart_puts(USART2, text);
}

void bsp_i2c1_init(void)
{
    i2c1_init(s_pclk1_hz);
}

void bsp_led_set(bsp_led_t led, bool on)
{
    gpio_write(GPIOD, (uint8_t)led, on);
}

void bsp_led_toggle(bsp_led_t led)
{
    gpio_toggle(GPIOD, (uint8_t)led);
}