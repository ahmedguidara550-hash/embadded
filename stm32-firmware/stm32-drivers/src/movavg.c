#include "movavg.h"
 
bool movavg_init(movavg_t *m, size_t window)
{
    if ((m == NULL) || (window == 0U) || (window > MOVAVG_MAX_WINDOW))
    {
        return false;
    }
    m->window = window;
    m->next   = 0U;
    m->filled = 0U;
    m->sum    = 0U;
    for (size_t i = 0U; i < MOVAVG_MAX_WINDOW; i++)
    {
        m->samples[i] = 0U;
    }
    return true;
}
 
uint16_t movavg_add(movavg_t *m, uint16_t sample)
{
    if (m == NULL)
    {
        return 0U;
    }
    if (m->filled == m->window)
    {
        m->sum -= m->samples[m->next];             /* the oldest sample leaves the window */
    }
    else
    {
        m->filled++;
    }
    m->samples[m->next] = sample;
    m->sum += sample;
    m->next = (m->next + 1U) % m->window;          /* wrap around, exactly like the ring buffer */
    return (uint16_t)(m->sum / m->filled);
}
