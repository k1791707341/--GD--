#ifndef __PT100_H__
#define __PT100_H__

#include "gd32f30x.h"

typedef struct
{
	int32_t PT1_1;
	int32_t PT1_2;
	int32_t PT1_3;
	int32_t PT1_4;
	int32_t PT2_1;
	int32_t PT2_2;
	int32_t PT3_1;
	int32_t PT3_2;

	uint16_t PT_RES_1;
	uint16_t PT_RES_2;
	uint16_t PT_RES_3;

	int16_t PT100_temp_1;
	int16_t PT100_temp_2;
	int16_t PT100_temp_3;
} PT100_DATE;


extern PT100_DATE PT100;

void cm1310_read_channel_stable(void);

#endif
