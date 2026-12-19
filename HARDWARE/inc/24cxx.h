#ifndef _24CXX_H
#define _24CXX_H
#include "sys.h"

#define I2C0_SPEED              400000
#define I2C0_SLAVE_ADDRESS7     0xA0
#define I2C_PAGE_SIZE           128

#define EEP_FIRST_PAGE         512

#define I2C_OK                 0
#define I2C_FAIL               1

#define AT24C01		127
#define AT24C02		255
#define AT24C04		511
#define AT24C08		1023
#define AT24C16		2047
#define AT24C32		4095
#define AT24C64	    8191
#define AT24C128	16383
#define AT24C256	32767  
#define AT24C512	65535  
//Mini STM32开发板使用的是24c02，所以定义EE_TYPE为AT24C02
#define EE_TYPE 	AT24C512

void AT24CXX_Init(void);
void eeprom_buffer_write(uint8_t *pBuffer,uint16_t WriteAddr,uint8_t NumToWrite);	//从指定地址开始写入指定长度的数据
void eeprom_buffer_read(uint8_t *pBuffer,uint16_t ReadAddr,uint8_t NumToRead);   	//从指定地址开始读出指定长度的数据

#endif
