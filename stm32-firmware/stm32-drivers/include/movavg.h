#ifndef MOVAVG_H
#define MOVAVG_H
 
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
 
#define MOVAVG_MAX_WINDOW 16U
 
/* A moving average over the last "window" samples: a small circular buffer
 * (like your ring buffer) that remembers the sum so every update is O(1). */
typedef struct
{
    uint16_t samples[MOVAVG_MAX_WINDOW];
    size_t   window;     /* how many samples to average (1..16) */
    size_t   next;       /* where the next sample is stored */
    size_t   filled;     /* how many slots hold real samples so far */
    uint32_t sum;        /* sum of the filled slots */
} movavg_t;
 
bool     movavg_init(movavg_t *m, size_t window);
uint16_t movavg_add(movavg_t *m, uint16_t sample);   /* returns the new average */
 
#endif /* MOVAVG_H */
