#ifndef ADC_MATH_H
#define ADC_MATH_H

#include <stddef.h>
#include <stdint.h>

#define ADC_FULL_SCALE 4095U  /*12-bit converter: raw values 0..4095*/

/*convert a raw 12-bit reading to millivolts. vref_mv is the reference voltage
 in millivolts (3300 on the Discovery board).*/
uint32_t adc_raw_to_mv(uint16_t raw,uint32_t vref_mv);

/*internal temperature sensor of the stm32f407 : 0.76 V at 25 °c,slope 2.5 mV per °c.
 input in millivolts,results in tenths of a degree: 250 means 25.0 °c*/
int32_t adc_internal_temp_x10(uint32_t sensor_mv);

/*Average of n samples (0 if n is 0 or the pointer is NULL)*/
uint32_t adc_average(const uint16_t *samples,size_t n);

#endif /*ADC_MATH_H*/
