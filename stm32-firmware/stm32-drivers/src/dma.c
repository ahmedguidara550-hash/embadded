#include <stddef.h>
#include "dma.h"
#include "stm32f4xx.h"

#define DMA_WAIT_LIMIT 1000000U

bool dma2_copy_words(const uint32_t *src,uint32_t *dst,uint16_t count){
    if ((src == NULL) || (dst == NULL) || (count == 0U)){
        return false;
    }
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN; /*CLOCK FOR DMA2*/
    DMA2_Stream0->CR &= ~DMA_SxCR_EN;  /*a stream must be disabled to be configured*/
    uint32_t timeout = DMA_WAIT_LIMIT;
    while (((DMA2_Stream0->CR & DMA_SxCR_EN) != 0U ) && (timeout > 0U)){
        timeout--;
    }
    /* Clear every flag of stream 0 (they live in LIFCR;writing 1 clears).*/
    DMA2->LIFCR = DMA_LIFCR_CFEIF0 | DMA_LIFCR_CDMEIF0 | DMA_LIFCR_CTEIF0
                | DMA_LIFCR_CHTIF0 | DMA_LIFCR_CTCIF0;
    
    DMA2_Stream0->PAR = (uint32_t)src; /*in memory-to-memory mode PAR is the SOURCE*/
    DMA2_Stream0->M0AR = (uint32_t)dst; /*and M0AR IS THE DESTINATION*/
    DMA2_Stream0->NDTR = count; /*number of items*/
    DMA2_Stream0->FCR = DMA_SxFCR_DMDIS | DMA_SxFCR_FTH; /*FIFO is mandatory for memory-to memory*/
    DMA2_Stream0->CR = (2U << DMA_SxCR_DIR_Pos) /*10 = MEMORY TO MEMORY */
                     | DMA_SxCR_PINC | DMA_SxCR_MINC /*increment both addresses*/
                     | (2U << DMA_SxCR_PSIZE_Pos) /*32-BIT items*/
                     | (2U << DMA_SxCR_MSIZE_Pos);
    
    DMA2_Stream0->CR |= DMA_SxCR_EN; /*GO!*/
    timeout = DMA_WAIT_LIMIT;
    while (((DMA2->LISR & DMA_LISR_TCIF0) == 0U) && (timeout > 0U))
    {
        timeout--;
    }
    bool done = (DMA2->LISR & DMA_LISR_TCIF0) != 0U;
    DMA2->LIFCR = DMA_LIFCR_CTCIF0;
    return done;
}

