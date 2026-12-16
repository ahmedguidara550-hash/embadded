#include <stddef.h>
#include "i2c.h"
#include "gpio.h"
#include "stm32f4xx.h"
 
#define I2C_WAIT_LIMIT 200000U
 
/* Wait until (reg & mask) != 0. Returns false on timeout. */
static bool wait_flag(volatile uint32_t *reg, uint32_t mask)
{
    uint32_t timeout = I2C_WAIT_LIMIT;
    while (((*reg & mask) == 0U) && (timeout > 0U))
    {
        timeout--;
    }
    return (*reg & mask) != 0U;
}
 
static void clear_addr_flag(void)
{
    /* ADDR is cleared by READING SR1 and then SR2. */
    (void)I2C1->SR1;
    (void)I2C1->SR2;
}
 
void i2c1_init(uint32_t pclk1_hz)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
 
    /* I2C pins: alternate function 4, open-drain, with the internal pull-up as backup. */
    gpio_config(GPIOB, 6U, GPIO_MODE_AF, GPIO_PULL_UP);
    gpio_config(GPIOB, 9U, GPIO_MODE_AF, GPIO_PULL_UP);
    gpio_set_af(GPIOB, 6U, 4U);
    gpio_set_af(GPIOB, 9U, 4U);
    GPIOB->OTYPER |= (1U << 6) | (1U << 9);
 
    I2C1->CR1 = I2C_CR1_SWRST;                       /* reset the peripheral... */
    I2C1->CR1 = 0U;                                  /* ...and release the reset */
 
    I2C1->CR2  = pclk1_hz / 1000000U;                /* APB1 frequency in MHz */
    I2C1->CCR  = pclk1_hz / (2U * 100000U);          /* standard mode 100 kHz: CCR = fPCLK1 / (2 x 100 kHz) */
    I2C1->TRISE = (pclk1_hz / 1000000U) + 1U;        /* max rise time 1000 ns -> (MHz + 1) */
    I2C1->CR1  = I2C_CR1_PE;                         /* switch the peripheral on */
}
 
bool i2c1_write_reg(uint8_t addr7, uint8_t reg, uint8_t value)
{
    bool ok = false;
 
    I2C1->CR1 |= I2C_CR1_START;                                  /* START condition */
    if (wait_flag(&I2C1->SR1, I2C_SR1_SB))
    {
        I2C1->DR = (uint32_t)(addr7 << 1);                       /* address + write bit (0) */
        if (wait_flag(&I2C1->SR1, I2C_SR1_ADDR))
        {
            clear_addr_flag();
            I2C1->DR = reg;                                      /* which register */
            if (wait_flag(&I2C1->SR1, I2C_SR1_TXE))
            {
                I2C1->DR = value;                                /* the new value */
                ok = wait_flag(&I2C1->SR1, I2C_SR1_BTF);         /* byte transfer finished */
            }
        }
    }
    I2C1->CR1 |= I2C_CR1_STOP;                                   /* STOP condition, also after an error */
    return ok;
}
 
bool i2c1_read_reg(uint8_t addr7, uint8_t reg, uint8_t *value)
{
    if (value == NULL)
    {
        return false;
    }
    bool ok = false;
 
    /* Part 1: write the register number we want to read. */
    I2C1->CR1 |= I2C_CR1_START;
    if (wait_flag(&I2C1->SR1, I2C_SR1_SB))
    {
        I2C1->DR = (uint32_t)(addr7 << 1);
        if (wait_flag(&I2C1->SR1, I2C_SR1_ADDR))
        {
            clear_addr_flag();
            I2C1->DR = reg;
            if (wait_flag(&I2C1->SR1, I2C_SR1_BTF))
            {
                /* Part 2: REPEATED START, then address + read bit (1). */
                I2C1->CR1 |= I2C_CR1_START;
                if (wait_flag(&I2C1->SR1, I2C_SR1_SB))
                {
                    I2C1->DR = (uint32_t)((addr7 << 1) | 1U);
                    if (wait_flag(&I2C1->SR1, I2C_SR1_ADDR))
                    {
                        /* Single-byte read: NACK the byte and STOP after clearing ADDR. */
                        I2C1->CR1 &= ~I2C_CR1_ACK;
                        clear_addr_flag();
                        I2C1->CR1 |= I2C_CR1_STOP;
                        if (wait_flag(&I2C1->SR1, I2C_SR1_RXNE))
                        {
                            *value = (uint8_t)I2C1->DR;
                            ok = true;
                        }
                    }
                }
            }
        }
    }
    if (!ok)
    {
        I2C1->CR1 |= I2C_CR1_STOP;
    }
    I2C1->CR1 |= I2C_CR1_ACK;                                    /* re-arm ACK for the next transfer */
    return ok;
}
