#ifndef __PT100_TEMP_H__
#define __PT100_TEMP_H__

#include "stdint.h"

#define PT100_LOW_LIMITE 	(-1500)//-150摄氏度  
#define PT100_UP_LIMITE 	(1500)//150摄氏度
#define PT100_MIN_TEMP    (-1200)//-120摄氏度
#define PT100_MAX_TEMP		(1000)//100摄氏度

extern int16_t Get_PT100temp(uint16_t RVal); // 返回温度精度为0.1℃  RVal为PT100阻值
extern int16_t PT100_Temp_Calculate(uint16_t RVal); // 带滑动平均，返回 0.1℃


#endif
