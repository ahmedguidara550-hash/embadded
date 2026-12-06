#ifndef ADC_H
#define ADC_H

#include <stdbool.h>
#include <stdint.h>

#define ADC_CHANNEL_TEMP_SENSOR 16U

/*ADC1 at 12 bits, clock = APB2 / 4 = 21MHz. Switches on the internal temperature sensor.*/
void adc1_init(void);

/*one blocking conversion of the given channel (0..18). Returns false on timeout.*/
bool adc1_read(uint8_t channel,uint16_t *raw);

/*----continuous conversion of the temperature sensor into a circular buffer by DMA---
 *the DMA fills buffer[0..length-1] again ad again with no CPU work.
 *length must be even: half-transfer and full-transfer interrupts mark each half as ready.*/
void adc1_dma_start(uint16_t *buffer,uint16_t length);

/*return true once for each half that has just been filled*/
bool adc1_dma_first_half_ready(void);
bool adc1_dma_second_half_ready(void);

#endif /*ADC_H*/