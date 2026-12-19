#ifndef __ADC_H_
#define __ADC_H_
#include "stdint.h"

#define ADC_CLK 12000000

extern uint16_t adc_value;
extern uint8_t flag_adc_adjust;

extern void ADC_INIT(uint8_t adc_channel);
extern void get_temp(void);

#endif
