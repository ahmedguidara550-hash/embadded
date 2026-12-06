#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

/*TIM2 : a 1khz "heartbeat". Its update interrupt fires every millisecond.
 timclk-hz is the timer input clock (84000000 on this board after clock_init_168mhz).*/

void tim2_init_1khz(uint32_t timclk_hz);
uint32_t tim2_ticks(void);

/*TIM4 channel 1 drives pin PD12 (the green LED) with PWM at 1KHz.*/
void pwm_led_init(uint32_t timclk_hz);
void pwm_led_set_permille(uint16_t permille); /*0 = always off ..... 1000 = always on*/

#endif /*TIMER_H*/