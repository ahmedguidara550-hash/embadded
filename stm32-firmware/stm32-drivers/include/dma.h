#ifndef DMA_H
#define DMA_H

#include <stdbool.h>
#include <stdint.h>

/*copy count 32-bit words from src to dst with DMA2 stream 0 in memory-to-memory
mode, without using the CPU. Both buffers must be in the main SRAM.
Returns false on bad arguments or if the transfer does not finish in time.*/

bool dma2_copy_words(const uint32_t *src,uint32_t *dst,uint16_t count);

#endif /*DMA_H*/
