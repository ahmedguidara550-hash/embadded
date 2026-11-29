#include "unity.h"
#include "gpio.h"
 
static GPIO_TypeDef fake_port;           /* plays the role of GPIOD */
 
void setUp(void)
{
    fake_port = (GPIO_TypeDef){ 0 };
}
 
void tearDown(void)
{
}
 
void test_config_output_pin12_sets_mode_bits_25_24_to_01(void)
{
    gpio_config(&fake_port, 12U, GPIO_MODE_OUTPUT, GPIO_PULL_NONE);
    TEST_ASSERT_EQUAL_HEX32(0x01000000U, fake_port.MODER);
}
 
void test_config_keeps_other_pins_untouched(void)
{
    fake_port.MODER = 0xFFFFFFFFU;
    gpio_config(&fake_port, 0U, GPIO_MODE_INPUT, GPIO_PULL_NONE);
    TEST_ASSERT_EQUAL_HEX32(0xFFFFFFFCU, fake_port.MODER);       /* only the two bits of pin 0 became 00 */
}
 
void test_config_pull_down_on_pin3_sets_pupdr_bits_7_6_to_10(void)
{
    gpio_config(&fake_port, 3U, GPIO_MODE_INPUT, GPIO_PULL_DOWN);
    TEST_ASSERT_EQUAL_HEX32(0x00000080U, fake_port.PUPDR);
}
 
void test_alternate_function_pin2_af7_goes_to_afr0(void)
{
    gpio_set_af(&fake_port, 2U, 7U);
    TEST_ASSERT_EQUAL_HEX32(0x00000700U, fake_port.AFR[0]);
    TEST_ASSERT_EQUAL_HEX32(0U, fake_port.AFR[1]);
}
 
void test_alternate_function_pin9_af4_goes_to_afr1(void)
{
    gpio_set_af(&fake_port, 9U, 4U);
    TEST_ASSERT_EQUAL_HEX32(0U, fake_port.AFR[0]);
    TEST_ASSERT_EQUAL_HEX32(0x00000040U, fake_port.AFR[1]);
}
 
void test_write_high_uses_the_set_half_of_bsrr(void)
{
    gpio_write(&fake_port, 12U, true);
    TEST_ASSERT_EQUAL_HEX32(1U << 12, fake_port.BSRR);
}
 
void test_write_low_uses_the_reset_half_of_bsrr(void)
{
    gpio_write(&fake_port, 12U, false);
    TEST_ASSERT_EQUAL_HEX32(1U << 28, fake_port.BSRR);
}
 
void test_toggle_turns_a_high_pin_off_and_a_low_pin_on(void)
{
    fake_port.ODR = 1U << 5;
    gpio_toggle(&fake_port, 5U);
    TEST_ASSERT_EQUAL_HEX32(1U << 21, fake_port.BSRR);           /* was high -> reset */
 
    fake_port.ODR = 0U;
    gpio_toggle(&fake_port, 5U);
    TEST_ASSERT_EQUAL_HEX32(1U << 5, fake_port.BSRR);            /* was low -> set */
}
 
void test_read_returns_the_input_bit(void)
{
    fake_port.IDR = 1U << 7;
    TEST_ASSERT_TRUE(gpio_read(&fake_port, 7U));
    TEST_ASSERT_FALSE(gpio_read(&fake_port, 6U));
}
 
void test_invalid_arguments_change_nothing(void)
{
    gpio_config(&fake_port, 16U, GPIO_MODE_OUTPUT, GPIO_PULL_UP);
    gpio_set_af(&fake_port, 16U, 1U);
    gpio_set_af(&fake_port, 1U, 16U);
    gpio_write(&fake_port, 99U, true);
    TEST_ASSERT_EQUAL_HEX32(0U, fake_port.MODER);
    TEST_ASSERT_EQUAL_HEX32(0U, fake_port.PUPDR);
    TEST_ASSERT_EQUAL_HEX32(0U, fake_port.AFR[0]);
    TEST_ASSERT_EQUAL_HEX32(0U, fake_port.AFR[1]);
    TEST_ASSERT_EQUAL_HEX32(0U, fake_port.BSRR);
    gpio_write(NULL, 1U, true);              /* must not crash */
    TEST_ASSERT_FALSE(gpio_read(NULL, 1U));
}
 
int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_config_output_pin12_sets_mode_bits_25_24_to_01);
    RUN_TEST(test_config_keeps_other_pins_untouched);
    RUN_TEST(test_config_pull_down_on_pin3_sets_pupdr_bits_7_6_to_10);
    RUN_TEST(test_alternate_function_pin2_af7_goes_to_afr0);
    RUN_TEST(test_alternate_function_pin9_af4_goes_to_afr1);
    RUN_TEST(test_write_high_uses_the_set_half_of_bsrr);
    RUN_TEST(test_write_low_uses_the_reset_half_of_bsrr);
    RUN_TEST(test_toggle_turns_a_high_pin_off_and_a_low_pin_on);
    RUN_TEST(test_read_returns_the_input_bit);
    RUN_TEST(test_invalid_arguments_change_nothing);
    return UNITY_END();
}
