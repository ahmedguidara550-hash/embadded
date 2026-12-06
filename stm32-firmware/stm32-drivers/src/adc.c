#include <stddef.h>
#include "adc.h"
#include "stm32f4xx.h"
 
#define ADC_WAIT_LIMIT 100000U
 
static volatile bool s_first_half  = false;
static volatile bool s_second_half = false;
 
void adc1_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
 
    /* Common settings: ADC clock = PCLK2 / 4 (= 21 MHz, maximum is 36 MHz);
     * connect the temperature sensor and VREFINT to ADC1. */
    ADC->CCR = (ADC->CCR & ~ADC_CCR_ADCPRE) | ADC_CCR_ADCPRE_0 | ADC_CCR_TSVREFE;
 
    ADC1->CR1   = 0U;                              /* 12-bit resolution, no scan, no interrupts */
    ADC1->CR2   = 0U;                              /* single conversion, right-aligned data */
    ADC1->SMPR1 = ADC_SMPR1_SMP16;                 /* channel 16: 480 cycles (22 us); the sensor needs at least 10 us */
    ADC1->SQR1  = 0U;                              /* sequence length = 1 conversion */
    ADC1->CR2  |= ADC_CR2_ADON;                    /* power on the converter */
 
    for (volatile uint32_t i = 0U; i < 1000U; i++) /* wait a few microseconds for it to stabilise */
    {
    }
}
 
bool adc1_read(uint8_t channel, uint16_t *raw)
{
    if ((raw == NULL) || (channel > 18U))
    {
        return false;
    }
    ADC1->SQR3 = channel;                          /* first (and only) conversion in the sequence */
    ADC1->SR   = 0U;                               /* clear old flags */
    ADC1->CR2 |= ADC_CR2_SWSTART;                  /* start by software */
 
    uint32_t timeout = ADC_WAIT_LIMIT;
    while (((ADC1->SR & ADC_SR_EOC) == 0U) && (timeout > 0U))   /* EOC = end of conversion */
    {
        timeout--;
    }
    if ((ADC1->SR & ADC_SR_EOC) == 0U)
    {
        return false;
    }
    *raw = (uint16_t)ADC1->DR;                     /* reading DR clears EOC */
    return true;
}
 
void adc1_dma_start(uint16_t *buffer, uint16_t length)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;
 
    DMA2_Stream0->CR &= ~DMA_SxCR_EN;
    while ((DMA2_Stream0->CR & DMA_SxCR_EN) != 0U)
    {
    }
    DMA2->LIFCR = DMA_LIFCR_CFEIF0 | DMA_LIFCR_CDMEIF0 | DMA_LIFCR_CTEIF0
                | DMA_LIFCR_CHTIF0 | DMA_LIFCR_CTCIF0;
 
    DMA2_Stream0->PAR  = (uint32_t)&ADC1->DR;      /* from: the ADC data register */
    DMA2_Stream0->M0AR = (uint32_t)buffer;         /* to: our buffer in RAM */
    DMA2_Stream0->NDTR = length;
    DMA2_Stream0->FCR  = 0U;                       /* direct mode, no FIFO */
    DMA2_Stream0->CR   = (0U << DMA_SxCR_CHSEL_Pos)   /* channel 0 of stream 0 = ADC1 */
                       | DMA_SxCR_MINC                /* move to the next buffer slot after each sample */
                       | DMA_SxCR_CIRC                /* when full, start again at the beginning */
                       | (1U << DMA_SxCR_PSIZE_Pos)   /* 16-bit peripheral data */
                       | (1U << DMA_SxCR_MSIZE_Pos)   /* 16-bit memory data */
                       | DMA_SxCR_HTIE | DMA_SxCR_TCIE;   /* interrupts: half transfer, transfer complete */
 
    NVIC_SetPriority(DMA2_Stream0_IRQn, 6U);
    NVIC_EnableIRQ(DMA2_Stream0_IRQn);
    DMA2_Stream0->CR |= DMA_SxCR_EN;
 
    /* Continuous conversion + "send a DMA request after every conversion". */
    ADC1->SQR3  = ADC_CHANNEL_TEMP_SENSOR;
    ADC1->CR2  |= ADC_CR2_CONT | ADC_CR2_DMA | ADC_CR2_DDS;
    ADC1->CR2  |= ADC_CR2_SWSTART;
}
 
void DMA2_Stream0_IRQHandler(void)
{
    uint32_t flags = DMA2->LISR;
    if ((flags & DMA_LISR_HTIF0) != 0U)
    {
        DMA2->LIFCR = DMA_LIFCR_CHTIF0;
        s_first_half = true;                       /* the first half of the buffer is complete */
    }
    if ((flags & DMA_LISR_TCIF0) != 0U)
    {
        DMA2->LIFCR = DMA_LIFCR_CTCIF0;
        s_second_half = true;                      /* the second half is complete; DMA wraps to the start */
    }
}
 
bool adc1_dma_first_half_ready(void)
{
    bool ready = s_first_half;
    s_first_half = false;
    return ready;
}
 
bool adc1_dma_second_half_ready(void)
{
    bool ready = s_second_half;
    s_second_half = false;
    return ready;
}
