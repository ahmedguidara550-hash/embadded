#include <stddef.h>
#include "sensors.h"
#include "i2c.h"
#include "spi.h"
#include "systick.h"
 
/* ---------------- BMP180 (I2C) ---------------- */
static bool read_u16(uint8_t reg, uint16_t *out)          /* big-endian 16-bit register pair */
{
    uint8_t msb = 0U;
    uint8_t lsb = 0U;
    if (!i2c1_read_reg(BMP180_ADDR, reg, &msb) || !i2c1_read_reg(BMP180_ADDR, (uint8_t)(reg + 1U), &lsb))
    {
        return false;
    }
    *out = (uint16_t)(((uint16_t)msb << 8) | lsb);
    return true;
}
 
bool bmp180_read_id(uint8_t *id)
{
    return i2c1_read_reg(BMP180_ADDR, 0xD0U, id);
}
 
bool bmp180_read_temperature_x10(int32_t *temp_x10)
{
    if (temp_x10 == NULL)
    {
        return false;
    }
 
    /* Calibration values stored in the sensor at the factory (datasheet section 3.4). */
    uint16_t ac5 = 0U;
    uint16_t ac6 = 0U;
    uint16_t mc  = 0U;
    uint16_t md  = 0U;
    if (!read_u16(0xB2U, &ac5) || !read_u16(0xB4U, &ac6) || !read_u16(0xBCU, &mc) || !read_u16(0xBEU, &md))
    {
        return false;
    }
 
    /* Start a temperature conversion (write 0x2E to register 0xF4), wait, read the raw value. */
    uint16_t ut = 0U;
    if (!i2c1_write_reg(BMP180_ADDR, 0xF4U, 0x2EU))
    {
        return false;
    }
    delay_ms(5U);                                          /* the conversion takes 4.5 ms */
    if (!read_u16(0xF6U, &ut))
    {
        return false;
    }
 
    /* Integer algorithm from the datasheet. mc and md are SIGNED 16-bit values. */
    int32_t x1 = (((int32_t)ut - (int32_t)ac6) * (int32_t)ac5) >> 15;
    int32_t x2 = ((int32_t)(int16_t)mc * 2048) / (x1 + (int32_t)(int16_t)md);
    int32_t b5 = x1 + x2;
    *temp_x10 = (b5 + 8) >> 4;
    return true;
}
 
/* ---------------- LM74 (SPI) ---------------- */
int32_t lm74_raw_to_temp_x10(uint16_t raw)
{
    /* The 16-bit answer holds a 13-bit two's complement number in bits 15..3.
     * One step = 0.0625 C = 1/16 C. Shifting an int16_t right keeps the sign. */
    int32_t steps = ((int32_t)(int16_t)raw) >> 3;
    return (steps * 10) / 16;
}
 
int32_t lm74_read_temperature_x10(void)
{
    spi1_select();
    uint8_t high = spi1_transfer(0x00U);
    uint8_t low  = spi1_transfer(0x00U);
    spi1_deselect();
    return lm74_raw_to_temp_x10((uint16_t)(((uint16_t)high << 8) | low));
}
