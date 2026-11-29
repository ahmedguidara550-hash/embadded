#ifndef BUTTON_H
#define BUTTON_H
 
#include <stdint.h>
 
#define BUTTON_DEBOUNCE_MS 50U
 
/* User button B1 on PA0 (external pull-down on the board, pressed = high).
 * A rising edge raises an EXTI0 interrupt. */
void button_init(void);
 
/* Number of accepted presses since start. Bounces closer than 50 ms are ignored. */
uint32_t button_count(void);
 
#endif /* BUTTON_H */
