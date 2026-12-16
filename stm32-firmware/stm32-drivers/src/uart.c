#include <stddef.h>
#include "uart.h"
#include "gpio.h"
#include "ringbuf.h"

#define RX_QUEUE_SIZE 64U

static uint8_t s_rx_storage[RX_QUEUE_SIZE];
static ringbuf_t s_rx_queue;
static volatile uint32_t s_rx_overflows = 0U;
 
void uart2_init(uint32_t pclk1_hz, uint32_t baud)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;           /* clock for port A (PA2, PA3) */
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;          /* clock for USART2 */
 
    gpio_config(GPIOA, 2U, GPIO_MODE_AF, GPIO_PULL_NONE);
    gpio_config(GPIOA, 3U, GPIO_MODE_AF, GPIO_PULL_UP);
    gpio_set_af(GPIOA, 2U, 7U);                    /* AF7 = USART1..3 on these pins */
    gpio_set_af(GPIOA, 3U, 7U);
 
    /* With 16x oversampling, USARTDIV = fclk / (16 x baud) and BRR holds it with
     * 4 fractional bits, so BRR = fclk / baud. Add baud/2 to round to the nearest. */
    USART2->BRR = (pclk1_hz + (baud / 2U)) / baud;
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;   /* transmitter, receiver, enable */
}
 
void uart_putc(USART_TypeDef *uart, char c)
{
    while ((uart->SR & USART_SR_TXE) == 0U)        /* wait for "transmit data register empty" */
    {
    }
    uart->DR = (uint32_t)(uint8_t)c;
}
 
void uart_puts(USART_TypeDef *uart, const char *text)
{
    if ((uart == NULL) || (text == NULL))
    {
        return;
    }
    while (*text != '\0')
    {
        uart_putc(uart, *text);
        text++;
    }
}
 
void uart_put_u32(USART_TypeDef *uart, uint32_t value)
{
    char digits[10];
    uint32_t count = 0U;
 
    do
    {
        digits[count] = (char)('0' + (value % 10U));
        value /= 10U;
        count++;
    } while (value != 0U);
 
    while (count > 0U)
    {
        count--;
        uart_putc(uart, digits[count]);
    }
}
void uart_put_hex32(USART_TypeDef *uart,uint32_t value){
    uart_puts(uart,"0x");
    for (int shift = 28;shift >=0;shift -=4){
        uint32_t nibble = (value >> (uint32_t)shift) & 0xFU;
        uart_putc(uart,(char)((nibble < 10U) ? ('0'+nibble) : ('A'+(nibble-10U))));
    }
}

/*----------interrupt-driven receive------------------*/
void uart2_rx_irq_enable(void){
    (void)ringbuf_init(&s_rx_queue,s_rx_storage,RX_QUEUE_SIZE);
    USART2->CR1 |= USART_CR1_RXNEIE;        /*interrupt when a byte has arrived*/

    NVIC_SetPriority(USART2_IRQn,6U);
    NVIC_EnableIRQ(USART2_IRQn);
}

void USART2_IRQHandler(void){
    uint32_t status = USART2->SR;
    if ((status & (USART_SR_RXNE | USART_SR_ORE)) != 0U){
        uint8_t byte = (uint8_t)USART2->DR; /*reading DR clears RXNE(and ORE after SR)*/
        if (!ringbuf_push(&s_rx_queue,byte)){
            s_rx_overflows++;  /*queue full: the byte is lost,but counted*/
        }
    }
}

bool uart2_read_byte(uint8_t *byte){
    /*the interrupt handler also uses the queue, so block it for the few instructions of the pop.
     * restore the previous mask, do not just enable*/
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    bool got_one = ringbuf_pop(&s_rx_queue,byte);
    __set_PRIMASK(primask);
    return got_one;
}

uint32_t uart2_rx_overflows(void){
    return s_rx_overflows;
}