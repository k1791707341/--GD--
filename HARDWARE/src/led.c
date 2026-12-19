#include "led.h"

//////////////////////////////////////////////////////////////////////////////////	 
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//ALIENTEK miniSTM32开发板
//LED驱动代码	   
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
//修改日期:2012/9/2
//版本：V1.0
//版权所有，盗版必究。
//Copyright(C) 广州市星翼电子科技有限公司 2009-2019
//All rights reserved									  
////////////////////////////////////////////////////////////////////////////////// 	   

//初始化PB5和PE5为输出口.并使能这两个口的时钟		    
//LED IO初始化
void LED_Init(void)
{
	rcu_periph_clock_enable(RCU_GPIOE);
	//绿灯，PE3，红灯，PE5
	gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_2 | GPIO_PIN_5);						 
	gpio_bit_reset(GPIOE,GPIO_PIN_2 | GPIO_PIN_5);	
//	gpio_bit_set(GPIOE,GPIO_PIN_2 | GPIO_PIN_5);
}
 
