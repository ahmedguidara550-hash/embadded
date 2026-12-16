#ifndef I2C_H
#define I2C_H

#include <stdbool.h>
#include <stdint.h>
/*I2C1 as a bus master at 100kHz on PB6 (SCL) and PB9 (SDA)
 *pclk1_hz is the APB1 clock (42000000 after clock_init_168mhz).*/
void i2c1_init(uint32_t pclk1_hz);

/*read / write ONE register of a device. addr7 is the 7-bit address
 *(for example 0x77 for BMP180 ). return false on error or timeout*/
bool i2c1_read_reg(uint8_t addr7,uint8_t reg,uint8_t *value);
bool i2c1_write_reg(uint8_t addr7,uint8_t reg,uint8_t value);

#endif /* I2C_H */