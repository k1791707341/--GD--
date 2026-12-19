#include "CRC_Check.h"

/***************CRC-16: x^16 + x^15 + x^2 + x^0 *****************/
const uint16_t CRC16_Table[]=
{
	0x0000,0xCC01,0xD801,0x1400,0xF001,0x3C00,0x2800,0xE401,
	0xA001,0x6C00,0x7800,0xB401,0x5000,0x9C01,0x8801,0x4400
};

uint16_t CRC16_Check(uint8_t *data,uint16_t DataLen)//高字节在前
{
	uint16_t crc16=0xffff;
	uint16_t i; 
	uint8_t data_temp=0;
	
	for(i=0;i<DataLen;i++)
	{
		data_temp=*data++;
		crc16=CRC16_Table[(data_temp^crc16)&15]^(crc16>>4);
		crc16=CRC16_Table[((data_temp>>4)^crc16)&15]^(crc16>>4);
	}
	return crc16;
}

uint8_t CRC8_Check(uint8_t *data,uint16_t DataLen)//高字节在前
{
	uint8_t crc8=0;
	uint16_t i; 
	uint8_t data_temp=0;
	
	for(i=0;i<DataLen;i++)
	{
		data_temp=*data++;
		crc8^=data_temp;
	}
	return crc8;
}
