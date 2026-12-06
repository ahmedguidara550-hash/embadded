#include <stdbool.h>
#include "timer.h"
#include "gpio.h"
#include "stm32f4xx.h"

#define PWM_PERIOD_TICKS 1000U  /*1000 ticks of 1 us = 1KHz*/

static volatile uint32_t s_tim2_ticks = 0U;

/*--------------TIM2: 1ms tick-----------------*/
void tim2_init_1khz(uint32_t timclk_hz){
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    TIM2->PSC = (uint16_t)((timclk_hz / 1000000U) - 1U); /*counter runs at 1MHz:1 tick = 1us*/
    TIM2->ARR = 1000U - 1U;  /*count 0..999, then overfolw: every 1 ms*/
    TIM2->EGR = TIM_EGR_UG;  /*load PSC and ARR into the working registers*/
    TIM2->SR = 0U;  /*clear the flag created by the update above.*/
    TIM2->DIER |= TIM_DIER_UIE;   /*interrupt on update(overflow)*/

    NVIC_SetPriority(TIM2_IRQn, 4U);
    NVIC_EnableIRQ(TIM2_IRQn);
    TIM2->CR1 |= TIM_CR1_CEN;   /*START COUNTING*/
}

uint32_t tim2_ticks(void){
    return s_tim2_ticks;
}

void TIM2_IRQHandler(void){
    if ((TIM2->SR & TIM_SR_UIF) != 0U){
        TIM2->SR = ~TIM_SR_UIF;    /*CLEAR the flag: write 0 to this bit only*/
        s_tim2_ticks++; 
    }
}

/*-----------TIM4 CH1 on PD12:PWM-------------*/
void pwm_led_init(uint32_t timclk_hz){
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;

    gpio_config(GPIOD,12U,GPIO_MODE_AF,GPIO_PULL_NONE);
    gpio_set_af(GPIOD,12U,2U);  /*AF2 = TIM3....TIM5*/

    TIM4->PSC = (uint16_t)((timclk_hz / 1000000U) - 1U); /*1MHz counter*/
    TIM4->ARR = PWM_PERIOD_TICKS - 1U ; /*PERIOD 1000 us*/
    TIM4->CCR1 = 0U ; /*START WITH THE LED OFF*/

    /*channel 1: PWM mode 1 (output high while counter < CCR1), preload on.*/
    TIM4->CCMR1 = (TIM4->CCMR1 & ~(TIM_CCMR1_OC1M | TIM_CCMR1_CC1S))
                |(6U << TIM_CCMR1_OC1M_Pos)   /*110 = PWM mode 1*/
                | TIM_CCMR1_OC1PE;
    TIM4->CCER |= TIM_CCER_CC1E;    /*CONNECT channel 1 to the pin*/
    TIM4->CR1 |= TIM_CR1_ARPE;      /*ARR is also preloaded*/
    TIM4->EGR = TIM_EGR_UG;
    TIM4->CR1 |= TIM_CR1_CEN;
}

void pwm_led_set_permille(uint16_t permille){
    if (permille > 1000U){
        permille = 1000U;
    }
    TIM4->CCR1 = ((uint32_t)permille * PWM_PERIOD_TICKS) / 1000U;
}