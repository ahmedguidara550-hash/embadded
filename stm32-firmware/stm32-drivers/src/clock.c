#include "clock.h"
#include "stm32f4xx.h"

#define WAIT_LIMIT 100000U

static bool wait_until_set(volatile uint32_t *reg , uint32_t mask){
    uint32_t timeout = WAIT_LIMIT;
    while (((*reg & mask) == 0U ) && (timeout > 0U)){
        timeout --;
    }
    return (*reg & mask) != 0U;
}

bool clock_init_168mhz(void){
    /* 1. Start the 8 MHz crystal (HSE) and wait until it is stable*/
    RCC->CR |= RCC_CR_HSEON;
    if (!wait_until_set(&RCC->CR,RCC_CR_HSERDY)){
        RCC->CR &= ~RCC_CR_HSEON;
        return false;
    }

    /* 2. Flash is slower than the CPU: add 5 wait states for 168MHz at 3.3V,
    and switch on the instruction cache, data cache and prefetch .*/
    FLASH->ACR = FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_PRFTEN | FLASH_ACR_LATENCY_5WS;

    /* 3. Bus prescalers: AHB /1 = 168MHz, APB1 / 4 = 42MHz , APB2 / 2 = 84MHz*/
    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_HPRE | RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2))
               | RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV4 | RCC_CFGR_PPRE2_DIV2 ;

    /* 4. PLL: 8MHz /M(8) = 1MHz; x N(336) = 336MHz ; /P(2) = 168MHz ; /Q(7) = 48MHz for USB.*/
    RCC->PLLCFGR = (8U << RCC_PLLCFGR_PLLM_Pos)
                 | (336U << RCC_PLLCFGR_PLLN_Pos)
                 | (0U << RCC_PLLCFGR_PLLP_Pos)  /* 00 means divide by 2*/
                 | RCC_PLLCFGR_PLLSRC_HSE
                 | (7U << RCC_PLLCFGR_PLLQ_Pos);
    RCC->CR |= RCC_CR_PLLON;
    if (!wait_until_set(&RCC->CR,RCC_CR_PLLRDY)){
        RCC->CR &= ~RCC_CR_PLLON;
        return false;
    }
    /* 5. Select the PLL as system clock and wait until the hardware confirms it (5WS)*/
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW) | RCC_CFGR_SW_PLL ;
    uint32_t timeout = WAIT_LIMIT;
    while (((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) && (timeout > 0U)){
        timeout --;
    }
    return (RCC->CFGR & RCC_CFGR_SWS) == RCC_CFGR_SWS_PLL;
}