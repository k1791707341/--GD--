#ifndef __NTC_H_
#define __NTC_H_
#include "stdint.h"

//#define NTC_LOW_LIMITE 	(-4000)//-40.00
//#define NTC_UP_LIMITE 	(12000)//120.00
#define NTC_LOW_LIMITE 	(-3500)//-35
#define NTC_UP_LIMITE 	(11000)//110.00

int16_t Get_NTCtemp(uint16_t ADVal);	 
int16_t Temp_Calculate(uint16_t adc_val);

#endif
