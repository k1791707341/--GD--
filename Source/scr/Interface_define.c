#include "Interface_define.h"
#include "uart.h"
#include "adc.h"
#include "main_para.h"

extern void DRIVE_IO_INIT(void);

void Interface_init(void)
{
	if(interface_sel==1)
	{
		//白洋接口板 20240424 BY-CON-BL16R-1
		gpio_init(GPIOF, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_1 | GPIO_PIN_2);//ctrl_cw,ctrl_ccw
		gpio_init(GPIOF, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8);//ctrl_switch,ctrl_pull,ctrl_push,ctrl_ssr,ctrl_val
		gpio_init(GPIOB, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_0 | GPIO_PIN_1);//balance1,brk_count1
		gpio_init(GPIOC, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_14);//mcu_open
		gpio_init(GPIOF, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_9 | GPIO_PIN_10);//mcu_ptc,rotor_id1
		
		gpio_init(GPIOC, GPIO_MODE_AIN, GPIO_OSPEED_2MHZ, GPIO_PIN_3);//TEMP
		
		ctrl_cw(0);
		ctrl_ccw(0);
		ctrl_switch(0);
		ctrl_push(0);
		ctrl_pull(0);
		ctrl_ssr(0);
		ctrl_val(0);
		
		ADC_INIT(ADC_CHANNEL_13);
	}
	else if(interface_sel==0)
	{
		//卢湘仪锁板 20250813 LXY-CON-7D0-DOOR_LOCK-1.5
		gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_0 | GPIO_PIN_1);//ctrl_close_right,ctrl_close_left
		gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_3);//ctrl_LED2,ctrl_LED1,ctrl_LED3
		gpio_init(GPIOF, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_6);//ctrl_pull_res,ctrl_push_res,ctrl_pull0,ctrl_push0,ctrl_BEEP
		gpio_init(GPIOF, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_9 | GPIO_PIN_10);//ctrl_open_right,ctrl_open_left
		gpio_init(GPIOB, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_8 | GPIO_PIN_9);//open_ok_right,open_ok_left
		gpio_init(GPIOC, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);//footrest,antipinch,pull_ok
		gpio_init(GPIOE, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_5 | GPIO_PIN_6);//close_ok_right,close_ok_left
		gpio_init(GPIOF, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_0 | GPIO_PIN_7 | GPIO_PIN_8);//push_ok,lid_right,lid_left
		
		ctrl_open_left(0);
		ctrl_close_left(0);
		ctrl_open_right(0);
		ctrl_close_right(0);
		
		l_red(1);
		l_yellow(0);
		l_green(0);
		
		ctrl_push0(0);
		ctrl_pull0(0);
		ctrl_push_res(0);
		ctrl_pull_res(0);
		
		ADC_INIT(ADC_CHANNEL_15);
	}
	
	DRIVE_IO_INIT();
}

FlagStatus balance(void)
{
	if(interface_sel==0)
		return balance0;
	else if(interface_sel==1)
		return balance1;
	else
        return 1;   // 板二：无不平衡检测硬件，永远返回"平衡"
}

FlagStatus brk_count(void)
{
    if(interface_sel==0)      return brk_count0;
    else if(interface_sel==1) return brk_count1;
    else                      return 0;
}

FlagStatus rotor_id(void)
{
    if(interface_sel==0)      return rotor_id0;
    else if(interface_sel==1) return rotor_id1;
    else                      return 0;
}




