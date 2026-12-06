#include "unity.h"
#include "adc_math.h"
#include "movavg.h"
 
void setUp(void)
{
}
 
void tearDown(void)
{
}
 
void test_raw_zero_and_full_scale(void)
{
    TEST_ASSERT_EQUAL_UINT32(0U, adc_raw_to_mv(0U, 3300U));
    TEST_ASSERT_EQUAL_UINT32(3300U, adc_raw_to_mv(4095U, 3300U));
}
 
void test_raw_half_scale_is_about_half_of_vref(void)
{
    TEST_ASSERT_EQUAL_UINT32(1650U, adc_raw_to_mv(2048U, 3300U));      /* 2048 x 3300 / 4095 = 1650.4 */
}
 
void test_raw_above_full_scale_is_limited(void)
{
    TEST_ASSERT_EQUAL_UINT32(3300U, adc_raw_to_mv(5000U, 3300U));
}
 
void test_temperature_at_760_mv_is_25_degrees(void)
{
    TEST_ASSERT_EQUAL_INT32(250, adc_internal_temp_x10(760U));
}
 
void test_temperature_slope_is_2_5_mv_per_degree(void)
{
    TEST_ASSERT_EQUAL_INT32(350, adc_internal_temp_x10(785U));         /* +25 mV = +10 C */
    TEST_ASSERT_EQUAL_INT32(150, adc_internal_temp_x10(735U));         /* -25 mV = -10 C */
}
 
void test_average_of_samples(void)
{
    uint16_t samples[] = {100U, 200U, 300U, 400U};
    TEST_ASSERT_EQUAL_UINT32(250U, adc_average(samples, 4U));
    TEST_ASSERT_EQUAL_UINT32(0U, adc_average(samples, 0U));
    TEST_ASSERT_EQUAL_UINT32(0U, adc_average(NULL, 4U));
}
 
void test_movavg_rejects_bad_window(void)
{
    movavg_t m;
    TEST_ASSERT_FALSE(movavg_init(&m, 0U));
    TEST_ASSERT_FALSE(movavg_init(&m, MOVAVG_MAX_WINDOW + 1U));
    TEST_ASSERT_FALSE(movavg_init(NULL, 4U));
    TEST_ASSERT_TRUE(movavg_init(&m, 4U));
}
 
void test_movavg_while_filling_uses_only_real_samples(void)
{
    movavg_t m;
    (void)movavg_init(&m, 4U);
    TEST_ASSERT_EQUAL_UINT16(100U, movavg_add(&m, 100U));
    TEST_ASSERT_EQUAL_UINT16(150U, movavg_add(&m, 200U));
    TEST_ASSERT_EQUAL_UINT16(200U, movavg_add(&m, 300U));
}
 
void test_movavg_forgets_the_oldest_sample_when_full(void)
{
    movavg_t m;
    (void)movavg_init(&m, 3U);
    (void)movavg_add(&m, 10U);
    (void)movavg_add(&m, 20U);
    TEST_ASSERT_EQUAL_UINT16(20U, movavg_add(&m, 30U));                /* (10+20+30)/3 */
    TEST_ASSERT_EQUAL_UINT16(30U, movavg_add(&m, 40U));                /* (20+30+40)/3: the 10 left */
    TEST_ASSERT_EQUAL_UINT16(40U, movavg_add(&m, 50U));                /* (30+40+50)/3 */
}
 
void test_movavg_smooths_a_spike(void)
{
    movavg_t m;
    (void)movavg_init(&m, 4U);
    for (int i = 0; i < 4; i++)
    {
        (void)movavg_add(&m, 1000U);
    }
    TEST_ASSERT_EQUAL_UINT16(1250U, movavg_add(&m, 2000U));            /* a spike of +1000 moves the average only +250 */
}
 
int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_raw_zero_and_full_scale);
    RUN_TEST(test_raw_half_scale_is_about_half_of_vref);
    RUN_TEST(test_raw_above_full_scale_is_limited);
    RUN_TEST(test_temperature_at_760_mv_is_25_degrees);
    RUN_TEST(test_temperature_slope_is_2_5_mv_per_degree);
    RUN_TEST(test_average_of_samples);
    RUN_TEST(test_movavg_rejects_bad_window);
    RUN_TEST(test_movavg_while_filling_uses_only_real_samples);
    RUN_TEST(test_movavg_forgets_the_oldest_sample_when_full);
    RUN_TEST(test_movavg_smooths_a_spike);
    return UNITY_END();
}
