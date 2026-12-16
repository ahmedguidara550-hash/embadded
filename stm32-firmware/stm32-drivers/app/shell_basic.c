#include <string.h>
#include "stm32f4xx.h"
#include "clock.h"
#include "gpio.h"
#include "shell.h"
#include "systick.h"
#include "uart.h"

#define LINE_MAX 48U

static void run_command(char *line){
    char *argv[SHELL_MAX_ARGS];
    size_t argc = shell_tokenize(line,argv,SHELL_MAX_ARGS);

    if (argc == 0U){
        return;
    }
    if (strcmp(argv[0],"help") == 0){
        uart_puts(USART2,"commands: help | led on/off | uptime\r\n");
    }
    else if ((strcmp(argv[0],"led") == 0) && (argc == 2U)){
        gpio_write(GPIOD,12U,strcmp(argv[1],"on") == 0);
        uart_puts(USART2,"ok\r\n");
    }
    else if (strcmp(argv[0],"uptime") == 0){
        uart_put_u32(USART2,millis());
        uart_puts(USART2,"ms\r\n");
    }
    else{
        uart_puts(USART2,"unknown command,type help\r\n");
    }
}

int main(void){
    bool ok = clock_init_168mhz();
    systick_init_1ms(ok ? HCLK_HZ : 16000000U);
    uart2_init(ok ? PCLK1_HZ : 16000000U,115200U);

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    gpio_config(GPIOD,12U,GPIO_MODE_OUTPUT,GPIO_PULL_NONE);
    uart2_rx_irq_enable();

    uart_puts(USART2,"\r\nstm32 shell ready. type help\r\n>");

    char line [LINE_MAX];
    size_t length = 0U;

    for(;;){
        uint8_t c = 0U;
        if (!uart2_read_byte(&c)){
            __WFI(); /*nothing to do: sleep until an interrupt*/
            continue;
        }
        if ((c == '\r') || (c == '\n')){
            uart_puts(USART2,"\r\n");
            line[length] = '\0';
            run_command(line);
            length = 0U;
            uart_puts(USART2,"> ");
        }
        else if ((c == 0x08U) || (c == 0x7FU)){    /*backspace or delete*/
            if (length > 0U){
                length--;
                uart_puts(USART2,"\b \b");
            }
        }
        else if (length < (LINE_MAX - 1U)){
            line[length] = (char)c;
            length++;
            uart_putc(USART2,(char)c);       /*echo*/
        }
    }
}