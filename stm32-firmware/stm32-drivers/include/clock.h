#ifndef CLOCK_H
#define CLOCK_H

#include <stdbool.h>
#include <stdint.h>

#define HSE_HZ 8000000U     /* crystal on the Discovery board */
#define SYSCLK_HZ 168000000U
#define HCLK_HZ  168000000U
#define PCLK1_HZ 42000000U  /* APB1 = HCLK /4 */
#define PCLK2_HZ 84000000U  /* APB2 = HCLK /2 */
#define TIMCLK1_HZ 84000000U  /*timers on APB1 run at 2 x PCLK1 when the prescaler isn't 1 */

/* Switch the system clock from the 16 MHz internal oscillator (HSI) to
the 168MHz PLL fed by the 8MHz crystal. Returns false if the crystal or 
the PLL does not start in time; the chip then keeps running on HSI.*/

bool clock_init_168mhz(void);

#endif /* CLOCK_H*/