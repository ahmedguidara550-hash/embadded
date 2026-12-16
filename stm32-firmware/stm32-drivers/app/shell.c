#include <string.h>
#include "stm32f4xx.h"
#include "clock.h"
#include "gpio.h"
#include "i2c.h"
#include "sensors.h"
#include "shell.h"
#include "spi.h"
#include "systick.h"
#include "uart.h"
 
#define LINE_MAX 48U
 
static void print_temp(const char *label, int32_t x10)
{
    uint32_t magnitude = (uint32_t)((x10 < 0) ? -x10 : x10);
    uart_puts(USART2, label);
    if (x10 < 0)
    {
        uart_putc(USART2, '-');
    }
    uart_put_u32(USART2, magnitude / 10U);
    uart_putc(USART2, '.');
    uart_put_u32(USART2, magnitude % 10U);
    uart_puts(USART2, " C\r\n");
}
 
static void run_command(char *line)
{
    char  *argv[SHELL_MAX_ARGS];
    size_t argc = shell_tokenize(line, argv, SHELL_MAX_ARGS);
 
    if (argc == 0U)
    {
        return;
    }
    if (strcmp(argv[0], "help") == 0)
    {
        uart_puts(USART2, "commands: help | led on|off | uptime | id | temp | spi | fault\r\n");
    }
    else if ((strcmp(argv[0], "led") == 0) && (argc == 2U))
    {
        gpio_write(GPIOD, 12U, strcmp(argv[1], "on") == 0);
        uart_puts(USART2, "ok\r\n");
    }
    else if (strcmp(argv[0], "uptime") == 0)
    {
        uart_put_u32(USART2, millis());
        uart_puts(USART2, " ms\r\n");
    }
    else if (strcmp(argv[0], "id") == 0)
    {
        uint8_t id = 0U;
        if (bmp180_read_id(&id))
        {
            uart_puts(USART2, "BMP180 chip id = ");
            uart_put_hex32(USART2, id);
            uart_puts(USART2, "\r\n");
        }
        else
        {
            uart_puts(USART2, "i2c error\r\n");
        }
    }
    else if (strcmp(argv[0], "temp") == 0)
    {
        int32_t t = 0;
        if (bmp180_read_temperature_x10(&t))
        {
            print_temp("BMP180: ", t);
        }
        else
        {
            uart_puts(USART2, "i2c error\r\n");
        }
    }
    else if (strcmp(argv[0], "spi") == 0)
    {
        print_temp("LM74: ", lm74_read_temperature_x10());
    }
    else if (strcmp(argv[0], "fault") == 0)
    {
        /* Jump to an address whose lowest bit is 0. Cortex-M can only run Thumb code,
         * which needs that bit to be 1, so the CPU raises a UsageFault (INVSTATE);
         * we did not enable UsageFault, so it escalates to a HardFault. */
        uart_puts(USART2, "jumping to a bad address...\r\n");
        void (*bad_function)(void) = (void (*)(void))0x08000100U;
        bad_function();
    }
    else
    {
        uart_puts(USART2, "unknown command, type help\r\n");
    }
}
 
int main(void)
{
    bool ok = clock_init_168mhz();
    systick_init_1ms(ok ? HCLK_HZ : 16000000U);
    uart2_init(ok ? PCLK1_HZ : 16000000U, 115200U);
 
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    gpio_config(GPIOD, 12U, GPIO_MODE_OUTPUT, GPIO_PULL_NONE);
    i2c1_init(ok ? PCLK1_HZ : 16000000U);
    spi1_init();
    uart2_rx_irq_enable();
 
    uart_puts(USART2, "\r\nstm32 shell ready. type help\r\n> ");
 
    char   line[LINE_MAX];
    size_t length = 0U;
 
    for (;;)
    {
        uint8_t c = 0U;
        if (!uart2_read_byte(&c))
        {
            __WFI();                                        /* nothing to do: sleep until an interrupt */
            continue;
        }
 
        if ((c == '\r') || (c == '\n'))
        {
            uart_puts(USART2, "\r\n");
            line[length] = '\0';
            run_command(line);
            length = 0U;
            uart_puts(USART2, "> ");
        }
        else if ((c == 0x08U) || (c == 0x7FU))              /* backspace or delete */
        {
            if (length > 0U)
            {
                length--;
                uart_puts(USART2, "\b \b");
            }
        }
        else if (length < (LINE_MAX - 1U))
        {
            line[length] = (char)c;
            length++;
            uart_putc(USART2, (char)c);                     /* echo */
        }
    }
}
