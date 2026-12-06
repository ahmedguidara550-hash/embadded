#include "adc_math.h"
 
uint32_t adc_raw_to_mv(uint16_t raw, uint32_t vref_mv)
{
    if (raw > ADC_FULL_SCALE)
    {
        raw = ADC_FULL_SCALE;                     /* a 12-bit result can never be bigger */
    }
    /* Multiply first, divide last: this keeps the precision with integers.
     * 4095 x 3300 = 13 513 500 fits easily in 32 bits. */
    return ((uint32_t)raw * vref_mv + (ADC_FULL_SCALE / 2U)) / ADC_FULL_SCALE;   /* + half = rounding */
}
 
int32_t adc_internal_temp_x10(uint32_t sensor_mv)
{
    /* T = (V - 760 mV) / 2.5 mV per C + 25 C.  In tenths of a degree:
     * 1 mV = 0.4 C = 4 tenths, so tenths = (V - 760) x 4 + 250. */
    return (((int32_t)sensor_mv - 760) * 4) + 250;
}
 
uint32_t adc_average(const uint16_t *samples, size_t n)
{
    if ((samples == NULL) || (n == 0U))
    {
        return 0U;
    }
    uint32_t sum = 0U;
    for (size_t i = 0U; i < n; i++)
    {
        sum += samples[i];
    }
    return (sum + (uint32_t)(n / 2U)) / (uint32_t)n;       /* rounded average */
}
