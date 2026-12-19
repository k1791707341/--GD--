#ifndef _CRC_CHECK_H_
#define _CRC_CHECK_H_

#include "stdint.h"

uint16_t CRC16_Check(uint8_t *data,uint16_t DataLen);
uint8_t CRC8_Check(uint8_t *data,uint16_t DataLen);

#endif
