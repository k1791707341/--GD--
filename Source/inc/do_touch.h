#ifndef _DO_TOUCH_h
#define _DO_TOUCH_h

#include "GUI.h"
#include "stdint.h"

typedef struct
{	
	uint16_t id;					 //索引
	uint8_t page;				 //所在页面
	uint8_t types;
	uint16_t x1,y1;				 //坐标值(左上角)
	uint16_t width,height;				 //坐标值(右下角)
	uint8_t left,top;				 //文字与左边框的距离
	int value;				 //按键值
	_Bool up;
	_Bool enable;				 //是否使能
	_Bool updata;				 //是否需要更新
	uint32_t bg_up_colour;		 //抬起时背景颜色
	uint32_t bg_down_colour;		 //按下时背景颜色
	uint32_t text_up_colour;		 //抬起时文字颜色
	uint32_t text_down_colour;	 //按下时文字颜色
	uint8_t char_size;			 //字体
	char *str;				 //显示的文字
}KBD_BTN;

typedef struct
{
	uint16_t id;						   //索引
	uint8_t page;					   //所在页面
	uint8_t types;				  //4:4位整形，3:3位整形，2:2位整形
	uint16_t x1,y1;					   //坐标值(左上角)
	uint16_t width,height;					   //坐标值(右下角)
	uint8_t left,top;					   //文字与边框的距离
	uint8_t fillx,filly;				//填充区域与边框的距离
	int value;                     //值
	_Bool visible;
	_Bool enable;					   //是否使能
	_Bool updata;					   //是否需要更新
	uint32_t bg_colour;				   //背景颜色
	uint32_t text_colour;			   //文字颜色
	uint8_t char_size;		 //字体
	char *str;				 //显示的文字
}Text_BTN;


typedef struct
{
	uint16_t id;						   //索引
	uint8_t page;					   //所在页面
	uint8_t types;					   //所在页面
	uint16_t x1,y1;					   //坐标值(左上角)
	uint16_t width,height;					   //坐标值(右下角)
	_Bool enable;					   //是否使能
	_Bool updata;					   //是否需要更新
	uint8_t member_amount;	//成员数量
	uint16_t	*wpunit;//weidth per unit  单元宽度
}TABLE_BTN;

#define KBD_ST_NUM      (1)
#define TBT_ST_NUM		(1000)
#define TABLE_ST_NUM	(2000)

#define TABLE_PROG1				(TABLE_ST_NUM+0)
#define TABLE_PROG2				(TABLE_ST_NUM+1)
#define TABLE_PROG3				(TABLE_ST_NUM+2)
#define TABLE_PROG4				(TABLE_ST_NUM+3)
#define TABLE_PROG5				(TABLE_ST_NUM+4)
#define TABLE_PROG6				(TABLE_ST_NUM+5)
#define TABLE_PROG7				(TABLE_ST_NUM+6)
#define TABLE_PROG8				(TABLE_ST_NUM+7)
#define TABLE_PROG9				(TABLE_ST_NUM+8)
#define TABLE_PROG10			(TABLE_ST_NUM+9)

#define TABLE_SELECT			(TABLE_ST_NUM+10)


#define KEY_1			(KBD_ST_NUM+0)
#define KEY_2			(KBD_ST_NUM+1)
#define KEY_3			(KBD_ST_NUM+2)
#define KEY_4			(KBD_ST_NUM+3)
#define KEY_5			(KBD_ST_NUM+4)
#define KEY_6			(KBD_ST_NUM+5)
#define KEY_7			(KBD_ST_NUM+6)
#define KEY_8			(KBD_ST_NUM+7)
#define KEY_9			(KBD_ST_NUM+8)
#define KEY_0			(KBD_ST_NUM+9)
#define KEY_CLR		(KBD_ST_NUM+10)
#define KEY_SUB		(KBD_ST_NUM+11)
#define KEY_ESC		(KBD_ST_NUM+12)
#define KEY_DOT	  (KBD_ST_NUM+13)
#define KEY_OK	  (KBD_ST_NUM+14)

#define NORMAL_START	(KBD_ST_NUM+15)//启动
#define NORMAL_OPEN	 	(KBD_ST_NUM+16)//开锁
#define NORMAL_COOL	  (KBD_ST_NUM+17)//制冷
#define NORMAL_RCF	 	(KBD_ST_NUM+18)//离心力
#define NORMAL_PROG	 	(KBD_ST_NUM+19)//程序模式切换

#define VOICE_SET			(KBD_ST_NUM+20)//按键音
#define TIME_MODE	  	(KBD_ST_NUM+21)//计时模式
#define AUTO_OPEN	 		(KBD_ST_NUM+22)//停机自动开锁
#define ENGLISH			 	(KBD_ST_NUM+23)//英语
#define VOICE_SETOFF	 	(KBD_ST_NUM+24)//关闭
#define CHINESE	 				(KBD_ST_NUM+25)//中文


#define NORMAL_STOP	 	(KBD_ST_NUM+26)//停止

#define BACK_P3	   (KBD_ST_NUM+27)
#define BACK_P4	   (KBD_ST_NUM+28)
#define BACK_P5	   (KBD_ST_NUM+29)
#define BACK_P6	   (KBD_ST_NUM+30)

#define MODE_P3    		(KBD_ST_NUM+31)
#define ROT_PART    	(KBD_ST_NUM+32)

#define ERROR_ESC	 (KBD_ST_NUM+33)//报错界面退出

#define TIME_MODE1  (KBD_ST_NUM+34)//计时模式
#define VOICE_SET1  (KBD_ST_NUM+35)//按键音

#define STATE_SPEED    	(KBD_ST_NUM+36)
#define STATE_ROTID    	(KBD_ST_NUM+37)

#define BACK_P8    	(KBD_ST_NUM+38)
#define SET_MODE_P8 (KBD_ST_NUM+39)

#define NEXT_P8	   (KBD_ST_NUM+40)
#define BACK_P9	   (KBD_ST_NUM+41)


#define COOL_ST	      (KBD_ST_NUM+42)
#define COOL_ESC	    (KBD_ST_NUM+43)
#define COOL_SP	      (KBD_ST_NUM+44)

#define KBD_1			(KBD_ST_NUM+45)
#define KBD_2			(KBD_ST_NUM+46)
#define KBD_3			(KBD_ST_NUM+47)
#define KBD_4			(KBD_ST_NUM+48)
#define KBD_5			(KBD_ST_NUM+49)
#define KBD_6			(KBD_ST_NUM+50)
#define KBD_7			(KBD_ST_NUM+51)
#define KBD_8			(KBD_ST_NUM+52)
#define KBD_9			(KBD_ST_NUM+53)
#define KBD_0			(KBD_ST_NUM+54)
#define KBD_DIV		(KBD_ST_NUM+55)

#define KBD_q			(KBD_ST_NUM+56)
#define KBD_w			(KBD_ST_NUM+57)
#define KBD_e			(KBD_ST_NUM+58)
#define KBD_r			(KBD_ST_NUM+59)
#define KBD_t			(KBD_ST_NUM+60)
#define KBD_y			(KBD_ST_NUM+61)
#define KBD_u			(KBD_ST_NUM+62)
#define KBD_i			(KBD_ST_NUM+63)
#define KBD_o			(KBD_ST_NUM+64)
#define KBD_p			(KBD_ST_NUM+65)
#define KBD_SUB			(KBD_ST_NUM+66)

#define KBD_a			(KBD_ST_NUM+67)
#define KBD_s			(KBD_ST_NUM+68)
#define KBD_d			(KBD_ST_NUM+69)
#define KBD_f			(KBD_ST_NUM+70)
#define KBD_g			(KBD_ST_NUM+71)
#define KBD_h			(KBD_ST_NUM+72)
#define KBD_j			(KBD_ST_NUM+73)
#define KBD_k			(KBD_ST_NUM+74)
#define KBD_l			(KBD_ST_NUM+75)
#define KBD_PAH			(KBD_ST_NUM+76)
#define KBD_ADD			(KBD_ST_NUM+77)

#define KBD_OCK		(KBD_ST_NUM+78)
#define KBD_z			(KBD_ST_NUM+79)
#define KBD_x			(KBD_ST_NUM+80)
#define KBD_c			(KBD_ST_NUM+81)
#define KBD_v			(KBD_ST_NUM+82)
#define KBD_b			(KBD_ST_NUM+83)
#define KBD_n			(KBD_ST_NUM+84)
#define KBD_m			(KBD_ST_NUM+85)
#define KBD_CLR		(KBD_ST_NUM+86)
#define KBD_MUL			(KBD_ST_NUM+87)

#define KBD_ESC			(KBD_ST_NUM+88)
#define KBD_SPACE		(KBD_ST_NUM+89)
#define KBD_DOT   	(KBD_ST_NUM+90)
#define KBD_OK			(KBD_ST_NUM+91)

#define RTC_ENT	    (KBD_ST_NUM+92)
#define COM_MODE	  (KBD_ST_NUM+93)
#define BACK_P10	  (KBD_ST_NUM+94)


#define REC_EXPORT	(KBD_ST_NUM+95)
#define REC_PRINT		(KBD_ST_NUM+96)
#define REC_ESC	  	(KBD_ST_NUM+97)
#define REC_UPP			(KBD_ST_NUM+98)
#define REC_DNP			(KBD_ST_NUM+99)

#define CLR_RECORD	(KBD_ST_NUM+100)

#define	REMIND_ENT	(KBD_ST_NUM+101)
#define	REMIND_ESC	(KBD_ST_NUM+102)

#define	RCF_V	  (KBD_ST_NUM+103)
#define	V_RCF	  (KBD_ST_NUM+104)

#define	TIME_UNIT	  (KBD_ST_NUM+105)

#define	V_CURVE	  	(KBD_ST_NUM+106)
#define TEMP_CURVE  (KBD_ST_NUM+107)

#define	REC_V_CURVE	   (KBD_ST_NUM+108)
#define REC_TEMP_CURVE (KBD_ST_NUM+109)
#define	REC_ACC_CURVE	 (KBD_ST_NUM+110)
#define REC_DEC_CURVE  (KBD_ST_NUM+111)



#define KEY_NORMAL	  (KBD_ST_NUM+112)//常规模式
#define KEY_START	  (KBD_ST_NUM+113)
#define KEY_STOP	  (KBD_ST_NUM+114)
#define KEY_OPEN	  (KBD_ST_NUM+115)

#define PROG_S1			(KBD_ST_NUM+116)
#define PROG_S2			(KBD_ST_NUM+117)
#define PROG_S3			(KBD_ST_NUM+118)
#define PROG_S4			(KBD_ST_NUM+119)
#define PROG_S5			(KBD_ST_NUM+120)
#define PROG_S6			(KBD_ST_NUM+121)
#define PROG_S7			(KBD_ST_NUM+122)
#define PROG_S8			(KBD_ST_NUM+123)
#define PROG_S9			(KBD_ST_NUM+124)
#define PROG_S10		(KBD_ST_NUM+125)

#define	PROG_EDIT		(KBD_ST_NUM+126)
#define	PROG_DEL		(KBD_ST_NUM+127)

#define	SPEED_SEL		(KBD_ST_NUM+128)
#define	RCF_SEL			(KBD_ST_NUM+129)

#define	BTN_PROG_SEL	(KBD_ST_NUM+130)
#define	PROG_SAVE	(KBD_ST_NUM+131)
#define	EDIT_EXIT	(KBD_ST_NUM+132)

#define	PROG_UPP	(KBD_ST_NUM+133)
#define	PROG_DNP	(KBD_ST_NUM+134)
#define	PROG_ADD	(KBD_ST_NUM+135)

#define	DEL_YES	(KBD_ST_NUM+136)
#define	DEL_NO	(KBD_ST_NUM+137)

#define	PROG_V  	(KBD_ST_NUM+138)
#define	PROG_RCF  (KBD_ST_NUM+139)

#define	PROG_DETAILS  (KBD_ST_NUM+140)
#define NEXT_P9	   (KBD_ST_NUM+141)

#define KEY_START2	(KBD_ST_NUM+142)
#define KEY_STOP2	  (KBD_ST_NUM+143)
//#define BACK_P10	 (KBD_ST_NUM+37)

#define	ROT_HINT_SP  (KBD_ST_NUM+144)
#define ROT_HINT_ST	 (KBD_ST_NUM+145)

#define	PRE_REPLACE  (KBD_ST_NUM+146)
#define PRE_USE			 (KBD_ST_NUM+147)

#define NORMAL_SHORT (KBD_ST_NUM+148)//点动

#define KEY_ROT        (TBT_ST_NUM+0)
#define KEY_SPEED      (TBT_ST_NUM+1)
#define SET_SPEED      (TBT_ST_NUM+2)
#define KEY_TMIN       (TBT_ST_NUM+3)
#define KEY_TSEC       (TBT_ST_NUM+4)
#define SET_TIME       (TBT_ST_NUM+5)
#define LAB_SPEED      (TBT_ST_NUM+6)
#define LAB_RCF        (TBT_ST_NUM+7)
#define LAB_TMIN       (TBT_ST_NUM+8)
#define LAB_TSEC       (TBT_ST_NUM+9)
#define KEY_PROG       (TBT_ST_NUM+10)


#define KEY_ACC        (TBT_ST_NUM+11)
#define KEY_DEC        (TBT_ST_NUM+12)
#define KEY_TEMP       (TBT_ST_NUM+13)
#define SET_TEMP       (TBT_ST_NUM+14)
#define LAB_TEMP       (TBT_ST_NUM+15)


#define STATE_P2   (TBT_ST_NUM+16)
#define ENTRE_P2   (TBT_ST_NUM+17)
#define PASSW_P2   (TBT_ST_NUM+18)
#define KEY_SET	 	(TBT_ST_NUM+19)//设置


#define KEY_SPEED2      (TBT_ST_NUM+20)
#define SET_SPEED2      (TBT_ST_NUM+21)
#define LAB_SPEED2      (TBT_ST_NUM+22)
#define KEY_TEMP2       (TBT_ST_NUM+23)
#define SET_TEMP2       (TBT_ST_NUM+24)
#define LAB_TEMP2       (TBT_ST_NUM+25)
#define KEY_TMIN2       (TBT_ST_NUM+26)
#define KEY_TSEC2       (TBT_ST_NUM+27)
#define SET_TIME2       (TBT_ST_NUM+28)
#define LAB_TIME2       (TBT_ST_NUM+29)

#define PASSWORD_P3       (TBT_ST_NUM+30)
#define PASSWORD_P4       (TBT_ST_NUM+31)
#define PASSWORD_P5       (TBT_ST_NUM+32)
#define PASSWORD_P8       (TBT_ST_NUM+33)
#define PASSWORD1_P6       (TBT_ST_NUM+34)
#define PASSWORD2_P6       (TBT_ST_NUM+35)
#define PASSWORD3_P6       (TBT_ST_NUM+36)
#define PASSWORD4_P6       (TBT_ST_NUM+37)

#define B_KSP_P3      (TBT_ST_NUM+38)
#define B_KSI_P3      (TBT_ST_NUM+39)
#define LOCK_MODE     (TBT_ST_NUM+40)//门锁类型
#define OPEN_TIME     (TBT_ST_NUM+41)//开锁时间
#define ANGLE_P3      (TBT_ST_NUM+42)

#define LID_CHECK     (TBT_ST_NUM+43)//门盖保护

#define DATA_P5	      (TBT_ST_NUM+44)//出厂日期
#define NUMBER_P5	    (TBT_ST_NUM+45)//产品编号

#define ROTOR_NUM_P8	(TBT_ST_NUM+46)//转子个数

#define SP1_P8	    (TBT_ST_NUM+47)//自定义转子参数 转速
#define SP2_P8	    (TBT_ST_NUM+48)
#define SP3_P8	    (TBT_ST_NUM+49)
#define SP4_P8	    (TBT_ST_NUM+50)
#define SP5_P8	    (TBT_ST_NUM+51)
#define SP6_P8	    (TBT_ST_NUM+52)
#define SP7_P8	    (TBT_ST_NUM+53)
#define SP8_P8	    (TBT_ST_NUM+54)
#define SP9_P8	    (TBT_ST_NUM+55)

#define RCF1_P8			(TBT_ST_NUM+56)//自定义转子参数 离心力
#define RCF2_P8			(TBT_ST_NUM+57)
#define RCF3_P8			(TBT_ST_NUM+58)
#define RCF4_P8			(TBT_ST_NUM+59)
#define RCF5_P8			(TBT_ST_NUM+60)
#define RCF6_P8			(TBT_ST_NUM+61)
#define RCF7_P8			(TBT_ST_NUM+62)
#define RCF8_P8			(TBT_ST_NUM+63)
#define RCF9_P8			(TBT_ST_NUM+64)

#define BRIG			(TBT_ST_NUM+65)
#define COOL_V			(TBT_ST_NUM+66)
#define COOL_TIME		(TBT_ST_NUM+67)
#define COOL_TEMP		(TBT_ST_NUM+68)
#define BACK_SYS	  (TBT_ST_NUM+69)

#define PRE_COOL_SET (TBT_ST_NUM+70)
#define SYS_TIME_SET (TBT_ST_NUM+71)
#define RECORD			 (TBT_ST_NUM+72)

#define BACK_COOL	  (TBT_ST_NUM+73)

#define COOL_V_SET	    (TBT_ST_NUM+74)
#define COOL_TEMP_SET	  (TBT_ST_NUM+75)
#define COOL_MIN_SET    (TBT_ST_NUM+76)
#define COOL_SEC_SET	  (TBT_ST_NUM+77)

#define	RTC_YEAR			(TBT_ST_NUM+78)
#define	RTC_MONTH			(TBT_ST_NUM+79)
#define RTC_DATE			(TBT_ST_NUM+80)
#define RTC_HOUR			(TBT_ST_NUM+81)
#define RTC_MINUTE		(TBT_ST_NUM+82)
#define BACK_RTC	  (TBT_ST_NUM+83)

#define LAB_RTC1 		(TBT_ST_NUM+84)
#define LAB_RTC2	  (TBT_ST_NUM+85)

#define ACC_DEC 	(TBT_ST_NUM+86)//9档对应升降速时间
#define ADC_TIME  (TBT_ST_NUM+87)//相邻档位时间间隔
#define SPEED_REF (TBT_ST_NUM+88)//升降速时间参考转速
#define KP        (TBT_ST_NUM+89)
#define KI        (TBT_ST_NUM+90)

#define FREEZR_TYPE	(TBT_ST_NUM+91)//温控极性
#define DISP_RATE		(TBT_ST_NUM+92)//显示倍率
#define DIFF_HIGH		(TBT_ST_NUM+93)//上偏差
#define DIFF_LOW		(TBT_ST_NUM+94)//下偏差
#define HEAT_TIMES	(TBT_ST_NUM+95)//加热时间
#define TIMP_DEVI		(TBT_ST_NUM+96)//温度校准

#define MODE_NAME		(TBT_ST_NUM+97)//机型名称

#define RNAME1_P8	    (TBT_ST_NUM+98)//自定义转子参数 转子名
#define RNAME2_P8	    (TBT_ST_NUM+99)
#define RNAME3_P8	    (TBT_ST_NUM+100)
#define RNAME4_P8	    (TBT_ST_NUM+101)
#define RNAME5_P8	    (TBT_ST_NUM+102)
#define RNAME6_P8	    (TBT_ST_NUM+103)
#define RNAME7_P8	    (TBT_ST_NUM+104)
#define RNAME8_P8	    (TBT_ST_NUM+105)
#define RNAME9_P8	    (TBT_ST_NUM+106)

#define RTYPE1_P8			(TBT_ST_NUM+107)//自定义转子参数 转子类型
#define RTYPE2_P8			(TBT_ST_NUM+108)
#define RTYPE3_P8			(TBT_ST_NUM+109)
#define RTYPE4_P8			(TBT_ST_NUM+110)
#define RTYPE5_P8			(TBT_ST_NUM+111)
#define RTYPE6_P8			(TBT_ST_NUM+112)
#define RTYPE7_P8			(TBT_ST_NUM+113)
#define RTYPE8_P8			(TBT_ST_NUM+114)
#define RTYPE9_P8			(TBT_ST_NUM+115)

#define BACK_RUN	  	(TBT_ST_NUM+116)
#define HIS_RECORD		(TBT_ST_NUM+117)

#define START_ITEM	   (TBT_ST_NUM+118)
#define END_ITEM		   (TBT_ST_NUM+119)

#define	MAX_CNT	(TBT_ST_NUM+120)
#define	MAX_V	  (TBT_ST_NUM+121)
#define BOOT_TIME     (TBT_ST_NUM+122)

#define RUN_CURVE	   (TBT_ST_NUM+123)
#define CURVE_RUN		 (TBT_ST_NUM+124)

#define KEY_SPEED3      (TBT_ST_NUM+125)
#define SET_SPEED3      (TBT_ST_NUM+126)
#define LAB_SPEED3      (TBT_ST_NUM+127)
#define KEY_TMIN3       (TBT_ST_NUM+128)
#define KEY_TSEC3       (TBT_ST_NUM+129)
#define SET_TIME3       (TBT_ST_NUM+130)
#define LAB_TIME3       (TBT_ST_NUM+131)

#define CURVE_RECORD		(TBT_ST_NUM+132)
#define BACK_CURVE	    (TBT_ST_NUM+133)


#define LAB_SPEED_SET  (TBT_ST_NUM+134)
#define LAB_SPEED_MEA  (TBT_ST_NUM+135)
#define LAB_TEMP_SET   (TBT_ST_NUM+136)
#define LAB_TEMP_MEA	 (TBT_ST_NUM+137)
#define LAB_PROCESS	   (TBT_ST_NUM+138)
#define LAB_TIME_SET	 (TBT_ST_NUM+139)
#define LAB_TIME_MEA	 (TBT_ST_NUM+140)

#define PROG_NAME			 (TBT_ST_NUM+141)
#define KEY_ROTOR			 (TBT_ST_NUM+142)
#define LAB_MAX_SPEED	 (TBT_ST_NUM+143)
#define LAB_MAX_RCF		 (TBT_ST_NUM+144)

#define LAB_SET_TIME	 (TBT_ST_NUM+145)

#define KEY_TEMP3      (TBT_ST_NUM+146)
#define SET_TEMP3      (TBT_ST_NUM+147)
#define LAB_TEMP3      (TBT_ST_NUM+148)

#define ACC1_P8	    (TBT_ST_NUM+149)//自定义转子参数 升降时间
#define ACC2_P8	    (TBT_ST_NUM+150)
#define ACC3_P8	    (TBT_ST_NUM+151)
#define ACC4_P8	    (TBT_ST_NUM+152)
#define ACC5_P8	    (TBT_ST_NUM+153)
#define ACC6_P8	    (TBT_ST_NUM+154)
#define ACC7_P8	    (TBT_ST_NUM+155)
#define ACC8_P8	    (TBT_ST_NUM+156)
#define ACC9_P8	    (TBT_ST_NUM+157)

#define ADC1_P8	    (TBT_ST_NUM+158)//自定义转子参数 间隔时间
#define ADC2_P8	    (TBT_ST_NUM+159)
#define ADC3_P8	    (TBT_ST_NUM+160)
#define ADC4_P8	    (TBT_ST_NUM+161)
#define ADC5_P8	    (TBT_ST_NUM+162)
#define ADC6_P8	    (TBT_ST_NUM+163)
#define ADC7_P8	    (TBT_ST_NUM+164)
#define ADC8_P8	    (TBT_ST_NUM+165)
#define ADC9_P8	    (TBT_ST_NUM+166)

#define ID1_P8 	    (TBT_ST_NUM+167)//自定义转子参数 转子识别码
#define ID2_P8 	    (TBT_ST_NUM+168)
#define ID3_P8 	    (TBT_ST_NUM+169)
#define ID4_P8 	    (TBT_ST_NUM+170)
#define ID5_P8 	    (TBT_ST_NUM+171)
#define ID6_P8 	    (TBT_ST_NUM+172)
#define ID7_P8 	    (TBT_ST_NUM+173)
#define ID8_P8 	    (TBT_ST_NUM+174)
#define ID9_P8 	    (TBT_ST_NUM+175)

#define BACK_SET   	(TBT_ST_NUM+176)
#define COOL_MODE   (TBT_ST_NUM+177)
#define ALARM_STATE (TBT_ST_NUM+178)
#define TIMER_UNIT  (TBT_ST_NUM+179)
#define ROTOR_ID   	(TBT_ST_NUM+180)
#define START_DEG   (TBT_ST_NUM+181)
#define STEP_DEG   	(TBT_ST_NUM+182)
#define DEBUG_MODE  (TBT_ST_NUM+183)

#define ROTOR_SET 	 (TBT_ST_NUM+184)
#define PASSWORD_SET (TBT_ST_NUM+185)
#define COOL_SET 	 (TBT_ST_NUM+186)
#define KEY_IMPORT (TBT_ST_NUM+187)
#define KEY_EXPORT (TBT_ST_NUM+188)

#define SET_NEXT (TBT_ST_NUM+189)
#define SET_BACK (TBT_ST_NUM+190)

#define DRIVER_MODE	  (TBT_ST_NUM+191)

#define START_PWM	  (TBT_ST_NUM+192) //启动PWM
#define FREQ_RATA	  (TBT_ST_NUM+193) //基准频率
#define START_FREQ  (TBT_ST_NUM+194) //启动频率
#define START_VOLT  (TBT_ST_NUM+195) //启动电压
#define BRK_PWM		  (TBT_ST_NUM+196) //制动量
#define BRK_TIME	  (TBT_ST_NUM+197) //制动时间
#define GEAR_RATIO	(TBT_ST_NUM+198) //传动比

#define SCREEN_SAVER	  (TBT_ST_NUM+199)
#define PAS_BACK (TBT_ST_NUM+200)
#define DRIVER_VER	(TBT_ST_NUM+201)//驱动版本

#define BACK_ROT (TBT_ST_NUM+202)
#define ROT_NEXT (TBT_ST_NUM+203)
#define ROT_BACK (TBT_ST_NUM+204)//

#define ROT_SEL1 (TBT_ST_NUM+205)//转子选择
#define ROT_SEL2 (TBT_ST_NUM+206)//
#define ROT_SEL3 (TBT_ST_NUM+207)//
#define ROT_SEL4 (TBT_ST_NUM+208)//
#define ROT_SEL5 (TBT_ST_NUM+209)//
#define ROT_SEL6 (TBT_ST_NUM+210)//
#define ROT_SEL7 (TBT_ST_NUM+211)//
#define ROT_SEL8 (TBT_ST_NUM+212)//
#define ROT_SEL9 (TBT_ST_NUM+213)//
#define ROT_SEL10 (TBT_ST_NUM+214)//

#define DEC1_P8	    (TBT_ST_NUM+215)//自定义转子参数 升降时间
#define DEC2_P8	    (TBT_ST_NUM+216)
#define DEC3_P8	    (TBT_ST_NUM+217)
#define DEC4_P8	    (TBT_ST_NUM+218)
#define DEC5_P8	    (TBT_ST_NUM+219)
#define DEC6_P8	    (TBT_ST_NUM+220)
#define DEC7_P8	    (TBT_ST_NUM+221)
#define DEC8_P8	    (TBT_ST_NUM+222)
#define DEC9_P8	    (TBT_ST_NUM+223)

#define DDC1_P8	    (TBT_ST_NUM+224)//自定义转子参数 间隔时间
#define DDC2_P8	    (TBT_ST_NUM+225)
#define DDC3_P8	    (TBT_ST_NUM+226)
#define DDC4_P8	    (TBT_ST_NUM+227)
#define DDC5_P8	    (TBT_ST_NUM+228)
#define DDC6_P8	    (TBT_ST_NUM+229)
#define DDC7_P8	    (TBT_ST_NUM+230)
#define DDC8_P8	    (TBT_ST_NUM+231)
#define DDC9_P8	    (TBT_ST_NUM+232)

#define LAB_RCF_MEA	    (TBT_ST_NUM+233)

#define PIC_IMPORT 	(TBT_ST_NUM+234)
#define PIC_IMPORT2 (TBT_ST_NUM+235)
#define PIC_IMPORT3 (TBT_ST_NUM+236)
#define PRE_IMPORT 	(TBT_ST_NUM+237)
#define PRE_EXPORT 	(TBT_ST_NUM+238)

#define KEY_HELP  	(TBT_ST_NUM+239)
#define BACK_HELP 	(TBT_ST_NUM+240)

#define HELP_NUM 	(TBT_ST_NUM+241)
#define LAB_MODE 	(TBT_ST_NUM+242)

#define VFD_MODE 	(TBT_ST_NUM+243)

#define	PID_P   	 (TBT_ST_NUM+244)
#define	PID_I   	 (TBT_ST_NUM+245)
#define	PID_N   	 (TBT_ST_NUM+246)
#define	PID_TEMP   (TBT_ST_NUM+247)
#define	PID_INIT   (TBT_ST_NUM+248)

#define	KEY_ACC2   (TBT_ST_NUM+249)
#define	KEY_DEC2   (TBT_ST_NUM+250)
#define	KEY_ACC3   (TBT_ST_NUM+251)
#define	KEY_DEC3   (TBT_ST_NUM+252)
#define	PID_TEMP2  (TBT_ST_NUM+253)

#define	COOL_CTRL  (TBT_ST_NUM+254)

#define SET_SPEED4  (TBT_ST_NUM+255)
#define LAB_SPEED4  (TBT_ST_NUM+256)
#define LAB_RCF4    (TBT_ST_NUM+257)
#define LAB_THOUR4  (TBT_ST_NUM+258)
#define LAB_TMIN4   (TBT_ST_NUM+259)
#define LAB_TSEC4   (TBT_ST_NUM+260)

#define SET_TEMP4   (TBT_ST_NUM+261)
#define LAB_TEMP4   (TBT_ST_NUM+262)

#define FLAG_LH   (TBT_ST_NUM+263)
#define LH_TIME   (TBT_ST_NUM+264)

#define COMP_PRO_SEL (TBT_ST_NUM+265)//压缩机控制开关
#define PRO_DELAY		 (TBT_ST_NUM+266)//保护延时
#define OPEN_DELAY	 (TBT_ST_NUM+267)//开启延时
#define CLOSE_DELAY	 (TBT_ST_NUM+268)//关闭延时

#define STANDBY_DELAY	(TBT_ST_NUM+269)//待机延时
#define KEY_DEFROST	  (TBT_ST_NUM+270)//除霜
#define KEY_HL_SW	  (TBT_ST_NUM+271)//高低速切换开关

extern void get_touch_val(void);
extern void do_touch(void);

#endif
