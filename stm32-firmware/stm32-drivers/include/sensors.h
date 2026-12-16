#ifndef SENSORS_H
#define SENSORS_H

#include <stdbool.h>
#include <stdint.h>

#define BMP180_ADDR 0x77U
/*temperatures are returned in tenths of a degree celsius: 253 means 25.3 °c*/
/*BMP180 pressure/temperature sensor on I2C1*/
bool bmp180_read_id(uint8_t *id);
bool bmp180_read_temperature_x10(int32_t *temp_x10);

/*LM74 SPI temperature sensor on SPI1*/
int32_t lm74_raw_to_temp_x10(uint16_t raw); /*pure maths: easy to test on the PC*/
int32_t lm74_read_temperature_x10(void);

#endif /*SENSORS_H*/