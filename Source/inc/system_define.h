#ifndef __SYSTEM_DEFINE_H
#define __SYSTEM_DEFINE_H

#include "gd32f30x.h"
#include "Interface_define.h"
#include <stdint.h>

//十位：0：常规程序，1：测试程序T，2：特殊程序P
#define Version	0x1004	//V1.00
#define Ver_disp "SV1.00"




typedef union
{
	unsigned short int Word;
	unsigned char Byte[2];
}DEF_U16;

typedef union
{
	unsigned short int DWord;
	unsigned char Byte[4];
}DEF_U32;

typedef struct{
	unsigned CorrectTouch:	1;
	unsigned CorrectKey:	1;
	unsigned TouchDown:	1;
}FLAG_BIT;

//屏板接口
#define LED1(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOE,GPIO_PIN_4);\
								else  gpio_bit_reset(GPIOE,GPIO_PIN_4)
#define LCD_BL_EN(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOG,GPIO_PIN_5);\
								else  gpio_bit_reset(GPIOG,GPIO_PIN_5)
#define BL_EN(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOD,GPIO_PIN_0);\
								else  gpio_bit_reset(GPIOD,GPIO_PIN_0)
#define key_en(bit_set_val)  if(bit_set_val) gpio_bit_set(GPIOE,GPIO_PIN_14);\
								else  gpio_bit_reset(GPIOE,GPIO_PIN_14)
#define key_brk(bit_set_val) if(bit_set_val) gpio_bit_set(GPIOE,GPIO_PIN_15);\
								else  gpio_bit_reset(GPIOE,GPIO_PIN_15)
#define ctrl_door1(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOE,GPIO_PIN_10);\
								else  gpio_bit_reset(GPIOE,GPIO_PIN_10)
#define ctrl_air1(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOE,GPIO_PIN_11);\
								else  gpio_bit_reset(GPIOE,GPIO_PIN_11)
#define ctrl_air2(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOG,GPIO_PIN_9);\
								else  gpio_bit_reset(GPIOG,GPIO_PIN_9)
#define ctrl_air3(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOD,GPIO_PIN_5);\
								else  gpio_bit_reset(GPIOD,GPIO_PIN_5)
#define ctrl_ctrl1(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOD,GPIO_PIN_4);\
								else  gpio_bit_reset(GPIOD,GPIO_PIN_4)
#define ctrl_ctrl2(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOD,GPIO_PIN_7);\
								else  gpio_bit_reset(GPIOD,GPIO_PIN_7)
#define ctrl_ctrl3(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOB,GPIO_PIN_13);\
								else  gpio_bit_reset(GPIOB,GPIO_PIN_13)
#define ctrl_ctrl4(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOB,GPIO_PIN_14);\
								else  gpio_bit_reset(GPIOB,GPIO_PIN_14)
									
#define ZDP_RST(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOG,GPIO_PIN_4);\
								else  gpio_bit_reset(GPIOG,GPIO_PIN_4)
#define ZDP_KEY(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOD,GPIO_PIN_9);\
								else  gpio_bit_reset(GPIOD,GPIO_PIN_9)
									
//RS485使能信号,高电平发送使能，低电平接收使能
#define EN_485(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOA,GPIO_PIN_8);\
								else  gpio_bit_reset(GPIOA,GPIO_PIN_8)
									
#define ctrl_door 	ctrl_door1//开锁控制
#define ctrl_air 		ctrl_air1
#define ctrl_H_L 		ctrl_ctrl1//高低速切换
#define ctrl_L_UV 	ctrl_ctrl2//紫外灯控制		
#define ctrl_L_green		ctrl_ctrl3//呼吸灯		
#define ctrl_L_red			ctrl_ctrl4//呼吸灯										
								
#define CPU_O12(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOB,GPIO_PIN_0);\
								else  gpio_bit_reset(GPIOB,GPIO_PIN_0)
#define CPU_O11(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOB,GPIO_PIN_1);\
								else  gpio_bit_reset(GPIOB,GPIO_PIN_1)
#define CPU_O10(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOB,GPIO_PIN_8);\
								else  gpio_bit_reset(GPIOB,GPIO_PIN_8)
#define CPU_O9(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOB,GPIO_PIN_9);\
								else  gpio_bit_reset(GPIOB,GPIO_PIN_9)
#define CPU_O8(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOE,GPIO_PIN_5);\
								else  gpio_bit_reset(GPIOE,GPIO_PIN_5)
#define CPU_O7(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOE,GPIO_PIN_6);\
								else  gpio_bit_reset(GPIOE,GPIO_PIN_6)							
#define CPU_O6(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOC,GPIO_PIN_13);\
								else  gpio_bit_reset(GPIOC,GPIO_PIN_13)
#define CPU_O5(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOC,GPIO_PIN_14);\
								else  gpio_bit_reset(GPIOC,GPIO_PIN_14)						
#define CPU_O4(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOC,GPIO_PIN_15);\
								else  gpio_bit_reset(GPIOC,GPIO_PIN_15)
#define CPU_O3(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_0);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_0)
#define CPU_O2(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_1);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_1)
#define CPU_O1(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_2);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_2)
									
#define CPU_I8	 gpio_input_bit_get(GPIOF,GPIO_PIN_3)
#define CPU_I7	 gpio_input_bit_get(GPIOF,GPIO_PIN_4)
#define CPU_I6	 gpio_input_bit_get(GPIOF,GPIO_PIN_5)
#define CPU_I5	 gpio_input_bit_get(GPIOF,GPIO_PIN_6)
#define CPU_I4	 gpio_input_bit_get(GPIOF,GPIO_PIN_7)
#define CPU_I3	 gpio_input_bit_get(GPIOF,GPIO_PIN_8)
#define CPU_I2	 gpio_input_bit_get(GPIOF,GPIO_PIN_9)
#define CPU_I1	 gpio_input_bit_get(GPIOF,GPIO_PIN_10)

#define KEY9		gpio_input_bit_get(GPIOA,GPIO_PIN_4)
#define KEY8		gpio_input_bit_get(GPIOA,GPIO_PIN_5)
#define KEY7		gpio_input_bit_get(GPIOF,GPIO_PIN_14)
#define KEY6		gpio_input_bit_get(GPIOF,GPIO_PIN_15)
#define KEY5		gpio_input_bit_get(GPIOG,GPIO_PIN_0)
#define KEY4		gpio_input_bit_get(GPIOG,GPIO_PIN_1)
#define KEY3		gpio_input_bit_get(GPIOE,GPIO_PIN_7)
#define KEY2		gpio_input_bit_get(GPIOE,GPIO_PIN_8)
#define KEY1		gpio_input_bit_get(GPIOE,GPIO_PIN_9)

#define sig_fc			gpio_input_bit_get(GPIOC,GPIO_PIN_6)//变频器故障检测，J14-P2
#define sig_move		gpio_input_bit_get(GPIOC,GPIO_PIN_7)//传动检测，J14-P1
#define lock				gpio_input_bit_get(GPIOC,GPIO_PIN_8)
#define error_door	gpio_input_bit_get(GPIOF,GPIO_PIN_2)//C9屏幕 F2摇床
#define count 			gpio_input_bit_get(GPIOE,GPIO_PIN_12)

#define balance0		gpio_input_bit_get(GPIOG,GPIO_PIN_10)
#define brk_count0	gpio_input_bit_get(GPIOE,GPIO_PIN_15)
#define rotor_id0		gpio_input_bit_get(GPIOG,GPIO_PIN_13)

#define BL_STATE		gpio_input_bit_get(GPIOD,GPIO_PIN_1)

//开门板 门盖检测
#define error_door2 	lock	
//吸合式	关到位和开到位
#define close_ok	sig_move
#define open_ok		sig_fc	
//推拉门锁 左右门盖检测
#define error_door_left		lock
#define error_door_right	sig_fc
//吸合式2门锁，配TJ20251230 TJ-DOOR-LOCK-ELEC-1锁板
#define error_door6		KEY2
#define close_ok6			KEY5
#define open_ok6			KEY4

#define lock_power6(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOA,GPIO_PIN_4);\
								else  gpio_bit_reset(GPIOA,GPIO_PIN_4)
#define ctrl_door6(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_15);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_15)
//反馈控制2，配卢湘仪20230620 LXY-DOOR-HALL-1.1-B霍尔板
#define close_ok7			KEY3
#define open_ok7			KEY4

//开门板 开门信号
//原error_door								
#define ctrl_error_door(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOC,GPIO_PIN_9);\
								else  gpio_bit_reset(GPIOC,GPIO_PIN_9)
//原sig_move
#define ctrl_sig_move(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOC,GPIO_PIN_7);\
								else  gpio_bit_reset(GPIOC,GPIO_PIN_7)

//卢湘仪锁板接口 20250813 LXY-CON-7D0-DOOR_LOCK-1.5
//左门锁板开关锁信号J16
#define ctrl_open_left(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_10);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_10)
#define ctrl_close_left(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOB,GPIO_PIN_1);\
								else  gpio_bit_reset(GPIOB,GPIO_PIN_1)
//右门锁板开关锁信号J17
#define ctrl_open_right(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_9);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_9)
#define ctrl_close_right(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOB,GPIO_PIN_0);\
								else  gpio_bit_reset(GPIOB,GPIO_PIN_0)
#define lid_left		gpio_input_bit_get(GPIOF,GPIO_PIN_8)//左门盖检测信号	J10
#define lid_right		gpio_input_bit_get(GPIOF,GPIO_PIN_7)//右门盖检测信号	J11
#define open_ok_left		gpio_input_bit_get(GPIOB,GPIO_PIN_9)//左开到位			J12
#define close_ok_left		gpio_input_bit_get(GPIOE,GPIO_PIN_6)//左关到位			J14						
#define open_ok_right		gpio_input_bit_get(GPIOB,GPIO_PIN_8)//右开到位			J13
#define close_ok_right		gpio_input_bit_get(GPIOE,GPIO_PIN_5)//右关到位		J15
								
//推杆信号	J1
#define ctrl_push0(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_4);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_4)	
//拉杆信号	J2
#define ctrl_pull0(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_3);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_3)									
//预留推杆信号	J4
#define ctrl_push_res(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_2);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_2)	
//预留拉杆信号	J5
#define ctrl_pull_res(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_1);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_1)
		
#define push_ok			gpio_input_bit_get(GPIOF,GPIO_PIN_0)//推到位信号		J7
#define pull_ok			gpio_input_bit_get(GPIOC,GPIO_PIN_15)//拉到位信号		J9
#define antipinch		gpio_input_bit_get(GPIOC,GPIO_PIN_14)//防夹开关			J6
#define footrest		gpio_input_bit_get(GPIOC,GPIO_PIN_13)//脚踏开关			J8	
//拉杆过程中检测到防夹开关有效后先停止拉杆，延时0.02S后推杆，推杆时间持续2S
								
#define ctrl_BEEP(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_6);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_6)
#define ctrl_LED1(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOC,GPIO_PIN_1);\
								else  gpio_bit_reset(GPIOC,GPIO_PIN_1)
#define ctrl_LED2(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOC,GPIO_PIN_0);\
								else  gpio_bit_reset(GPIOC,GPIO_PIN_0)
#define ctrl_LED3(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOC,GPIO_PIN_3);\
								else  gpio_bit_reset(GPIOC,GPIO_PIN_3)

#define l_red			ctrl_LED1
#define l_yellow	ctrl_LED2
#define l_green		ctrl_LED3
								
//白洋接口板接口 20240424 BY-CON-BL16R-1
//正反转直流电机，J15
#define ctrl_cw(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_1);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_1)
#define ctrl_ccw(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_2);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_2)
//主接触器控制信号，J10	控制压缩机								
#define ctrl_switch(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_4);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_4)
//推杆前进，J19
#define ctrl_push(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_6);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_6)
//推杆后退，J20
#define ctrl_pull(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_5);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_5)
//控制压缩机，J17
#define ctrl_ssr(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_7);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_7)
//控制压缩机1，J23
#define ctrl_val(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_8);\
								else  gpio_bit_reset(GPIOF,GPIO_PIN_8)
								
#define balance1		gpio_input_bit_get(GPIOB,GPIO_PIN_0)
#define brk_count1	gpio_input_bit_get(GPIOB,GPIO_PIN_1)
#define rotor_id1		gpio_input_bit_get(GPIOF,GPIO_PIN_10)
#define mcu_ptc			gpio_input_bit_get(GPIOF,GPIO_PIN_9)//PTC过温保护，J18
#define mcu_open		gpio_input_bit_get(GPIOC,GPIO_PIN_14)//开到位，J5
//NTC	   PC3 , 	AD_IN13,

//根据接口板不同需重定义的输出信号
//压缩机控制
#define ctrl_comp(bit_set_val)   if(interface_sel==0)	ctrl_air2(bit_set_val);\
																	else{ctrl_ssr(bit_set_val);ctrl_switch(bit_set_val);}
//压缩机1控制
#define ctrl_comp1(bit_set_val)  if(interface_sel==0)	ctrl_air3(bit_set_val);\
																	else ctrl_val(bit_set_val)
																		
																	

//NTC2	   PC4 ,AD_IN14,
//NTC1	   PC5 ,AD_IN15,
//ad_in6   PA7 ,AD_IN7,
//ad_in5   PA6 ,AD_IN6,
//ad_in4   PC3 ,AD_IN13,
//ad_in3   PC2 ,AD_IN12,
//ad_in2   PC1 ,AD_IN11,
//ad_in1   PC0 ,AD_IN10,
																	
//CD4052芯片
#define CTRL_PT1_PORT     GPIOE
#define CTRL_PT1_PIN      GPIO_PIN_5

#define CTRL_PT2_PORT     GPIOB
#define CTRL_PT2_PIN      GPIO_PIN_9

//低位
#define CTRL_PT1(bit_set_val)    if(!bit_set_val) gpio_bit_set(CTRL_PT1_PORT,CTRL_PT1_PIN);\
                                else  gpio_bit_reset(CTRL_PT1_PORT,CTRL_PT1_PIN)
//高位
#define CTRL_PT2(bit_set_val)    if(!bit_set_val) gpio_bit_set(CTRL_PT2_PORT,CTRL_PT2_PIN);\
                                else  gpio_bit_reset(CTRL_PT2_PORT,CTRL_PT2_PIN)
		

//																	
								
								
#endif
