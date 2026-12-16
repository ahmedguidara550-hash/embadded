#include "spi.h"
#include "gpio.h"
#include "stm32f4xx.h"
 
#define CS_PORT GPIOE
#define CS_PIN  3U
 
void spi1_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOEEN;
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
 
    for (uint8_t pin = 5U; pin <= 7U; pin++)               /* SCK, MISO, MOSI */
    {
        gpio_config(GPIOA, pin, GPIO_MODE_AF, GPIO_PULL_NONE);
        gpio_set_af(GPIOA, pin, 5U);                       /* AF5 = SPI1 */
    }
    gpio_config(CS_PORT, CS_PIN, GPIO_MODE_OUTPUT, GPIO_PULL_NONE);
    gpio_write(CS_PORT, CS_PIN, true);                     /* idle = high */
 
    /* Master, software slave management (SSM, SSI), baud rate fPCLK/64, SPI on. */
    SPI1->CR1 = SPI_CR1_MSTR | SPI_CR1_SSM | SPI_CR1_SSI | (5U << SPI_CR1_BR_Pos);
    SPI1->CR1 |= SPI_CR1_SPE;
}
 
void spi1_select(void)
{
    gpio_write(CS_PORT, CS_PIN, false);
}
 
void spi1_deselect(void)
{
    gpio_write(CS_PORT, CS_PIN, true);
}
 
uint8_t spi1_transfer(uint8_t tx)
{
    while ((SPI1->SR & SPI_SR_TXE) == 0U)                  /* wait until we may write */
    {
    }
    SPI1->DR = tx;
    while ((SPI1->SR & SPI_SR_RXNE) == 0U)                 /* a byte comes back for every byte sent */
    {
    }
    return (uint8_t)SPI1->DR;
}
