#ifndef SPI_H
#define SPI_H

#include <stdint.h>

/*SPI1 as master: PA5 = SCK, PA6 = MISO, PA7 = MOSI, chip select = PE3 (software).
 *Mode 0 (CPOL 0, CPHA 0), 8 bits,MSB first,about 1.3 Mhz (APB2/64)*/
void spi1_init(void);

void spi1_select(void); /*chip select low*/
void spi1_deselect(void); /*chip select high*/

/*send one byte and return the byte received at the same time.*/
uint8_t spi1_transfer(uint8_t tx);

#endif /*SPI_H*/