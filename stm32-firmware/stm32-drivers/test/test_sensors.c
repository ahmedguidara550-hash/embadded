#include "unity.h"
#include "sensors.h"
#include "i2c.h"
#include "spi.h"
#include "systick.h"
 
/* ---- STUBS: fake versions of the hardware functions, so sensors.c links on the PC ---- */
void    i2c1_init(uint32_t pclk1_hz) { (void)pclk1_hz; }
bool    i2c1_read_reg(uint8_t a, uint8_t r, uint8_t *v) { (void)a; (void)r; (void)v; return false; }
bool    i2c1_write_reg(uint8_t a, uint8_t r, uint8_t v) { (void)a; (void)r; (void)v; return false; }
void    spi1_init(void) {}
void    spi1_select(void) {}
void    spi1_deselect(void) {}
uint8_t spi1_transfer(uint8_t tx) { (void)tx; return 0U; }
void    delay_ms(uint32_t ms) { (void)ms; }
 
void setUp(void)
{
}
 
void tearDown(void)
{
}
 
void test_lm74_zero_is_zero_degrees(void)
{
    TEST_ASSERT_EQUAL_INT32(0, lm74_raw_to_temp_x10(0x0000U));
}
 
void test_lm74_25_degrees(void)
{
    /* 25.0 C = 400 steps of 0.0625 C; the 13-bit value sits in bits 15..3: 400 << 3 = 0x0C80 */
    TEST_ASSERT_EQUAL_INT32(250, lm74_raw_to_temp_x10(0x0C80U));
}
 
void test_lm74_sixteen_steps_are_exactly_one_degree(void)
{
    TEST_ASSERT_EQUAL_INT32(10, lm74_raw_to_temp_x10(0x0080U));   /* 16 steps x 0.0625 C = 1.0 C */
}
 
void test_lm74_negative_temperature(void)
{
    /* -10.25 C = -164 steps; (-164 << 3) as 16 bits = 0xFAE0; result is cut toward zero: -10.2 C */
    TEST_ASSERT_EQUAL_INT32(-102, lm74_raw_to_temp_x10(0xFAE0U));
}
 
void test_lm74_maximum_and_minimum(void)
{
    TEST_ASSERT_EQUAL_INT32(1500, lm74_raw_to_temp_x10(0x4B00U));       /* +150 C */
    TEST_ASSERT_EQUAL_INT32(-550, lm74_raw_to_temp_x10(0xE480U));       /* -55 C = -880 steps */
}
 
void test_bmp180_functions_fail_cleanly_when_the_bus_fails(void)
{
    uint8_t id = 0U;
    int32_t t = 0;
    TEST_ASSERT_FALSE(bmp180_read_id(&id));
    TEST_ASSERT_FALSE(bmp180_read_temperature_x10(&t));
    TEST_ASSERT_FALSE(bmp180_read_temperature_x10(NULL));
}
 
int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_lm74_zero_is_zero_degrees);
    RUN_TEST(test_lm74_25_degrees);
    RUN_TEST(test_lm74_sixteen_steps_are_exactly_one_degree);
    RUN_TEST(test_lm74_negative_temperature);
    RUN_TEST(test_lm74_maximum_and_minimum);
    RUN_TEST(test_bmp180_functions_fail_cleanly_when_the_bus_fails);
    return UNITY_END();
}
