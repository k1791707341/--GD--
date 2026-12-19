#ifndef __SD3078_H__
#define __SD3078_H__

#include "sys.h"

/*此结构体定义了时间信息包括年、月、日、星期、时、分、秒*/
typedef	struct
{
	uint8_t	sec;
	uint8_t	minute;
	uint8_t	hour;
	uint8_t	week;
	uint8_t	day;
	uint8_t	month;
	uint8_t	year;
} Time_Def;

/*此结构体定义了时间信息包括年、月、日、星期、时、分、秒*/


typedef	struct
{
	uint8_t	sec;
	uint8_t	minute;
	uint8_t	hour;
	uint8_t	day;
} Time_Diff;
/*此结构体定义了时间相差信息包括天、星期、时、分、秒*/
#define		R              1
#define		W              0



/********************************************************/
#define		TRUE            1
#define		FALSE           0
#define		H               1
#define		L               0
#define		Chg_enable			0x82
#define		Chg_disable			0

/******************** Device Address ********************/
#define		RTC_Address     0x64 

/******************** Alarm register ********************/
#define		Alarm_SC				0x07
#define		Alarm_MN				0x08
#define		Alarm_HR				0x09
#define		Alarm_WK				0x0A
#define		Alarm_DY				0x0B
#define		Alarm_MO				0x0C
#define		Alarm_YR				0x0D
#define		Alarm_EN				0x0E

/******************** Control Register *******************/
#define		CTR1            0x0F
#define		CTR2            0x10
#define		CTR3            0x11

/***************** Timer Counter Register ****************/
#define		Timer_Counter1	0x13
#define		Timer_Counter2	0x14
#define		Timer_Counter3	0x15

#define		Bat_H8          0x1A		//电量最高位寄存器地址
#define		Bat_L8          0x1B		//电量低八位寄存器地址

/***********读写时间函数*************/
void RTC_WriteDate(Time_Def	*psRTC);
void RTC_ReadDate(Time_Def	*psRTC);
unsigned char HEX16toBCD(unsigned char data);
unsigned char BCDtoHEX16(unsigned char data);
uint8_t CaculateWeekDay(int y, int m, int d);
unsigned char get_max_data(uint16_t x_year,uint8_t x_month);

/*********I2C端口初始化函数*********/
void SD3078_Init(void);


Time_Diff day_diff(Time_Def time_start,Time_Def time_end);
#endif /* __RTC_H */
