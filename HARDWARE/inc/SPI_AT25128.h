#ifndef __SPI_AT25128_H
#define __SPI_AT25128_H
#include "sys.h"

typedef union
{
	uint32_t Word;
	uint8_t Byte[4];
}U32;

typedef union
{
	uint16_t Word;
	uint8_t Byte[2];
}U16;

#define EEPOM_CS(bit_set_val)		if(bit_set_val)	gpio_bit_set(GPIOB,GPIO_PIN_12);\
								else  gpio_bit_reset(GPIOB,GPIO_PIN_12)

extern uint16_t v_cal(unsigned int x);
extern void SpiDelay(unsigned int DelayCnt);
extern void AT25128_Init(void);
extern void spi_eeprom_read(uint8_t* pBuffer,uint16_t addr,uint8_t num);
extern void spi_eeprom_write(uint8_t* pBuffer,uint16_t addr,uint8_t num);

#endif
