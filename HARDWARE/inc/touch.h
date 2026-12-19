#ifndef _TOUCH_H
#define _TOUCH_H

#include "stdint.h"
#include "gd32f30x.h"

#define Touch_CS(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOA,GPIO_PIN_4);\
								else  gpio_bit_reset(GPIOA,GPIO_PIN_4)	

uint16_t TP_Read_XOY(uint8_t xy);		//带滤波的坐标读取(X/Y)
uint8_t TP_Init(void);							//初始化
void get_touch_pos(void);							
#endif

