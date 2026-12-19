#include "pt100.h"
#include "CM1310.h"
#include "system_define.h"
#include "PT100_temp.h"
#include "main_para.h"

//extern void Delay_us(uint16_t time_us);

PT100_DATE PT100;
uint8_t flag_pt100_update = 0; 


void cm1310_read_channel_stable(void)
{
	static uint8_t channel = CM_CHANNEL_TEMP_ADC1;
	static uint8_t sw = 0 , init = 1;
	static uint8_t temp_cnt=0,add_cnt=0,err_cnt=0;
	static int temp_total=0;
	int temp; 
	
	
	if(temp_cnt<6)//切换通道后
	{		
		if(init)
		{
			init=0;
			switch (sw)
			{
			case 0:
				CTRL_PT1(0);
				CTRL_PT2(0);
				break;
			case 1:
				CTRL_PT1(1);
				CTRL_PT2(0);
				break;
			case 2:
				CTRL_PT1(0);
				CTRL_PT2(1);				
				break;
			case 3:
				CTRL_PT1(1);
				CTRL_PT2(1);				
				break;
			default:
				break;
			}
		}
		temp_cnt++;
		cm1310_read_channel_data(channel , 5000);
	}
	else
	{
		temp = cm1310_read_channel_data(channel , 5000);
		if(temp==0xFFFFFFFF)
		{
				err_cnt++;
				if(err_cnt>3)
				{
						err_cnt=3;
						flag_error_val=48;
				}
				return;
		}
		err_cnt=0;
		temp_total+=temp;
		add_cnt++;
		if(add_cnt>15)
		{
			add_cnt=0;		
			temp=temp_total>>4;		
			temp_total=0;
			switch (sw)
			{
			case 0:
				if(channel==CM_CHANNEL_TEMP_ADC1)
				{
					PT100.PT1_1 = temp;
				}
				else if(channel==CM_CHANNEL_TEMP_ADC2)
				{
					
					PT100.PT1_2 = temp;
				}
				break;
			case 1:
				if(channel==CM_CHANNEL_TEMP_ADC1)
				{
					PT100.PT1_3 = temp;
				}
				else if(channel==CM_CHANNEL_TEMP_ADC2)
				{

					if(temp<10000)
						PT100.PT100_temp_1=1500;
					else
					{
						PT100.PT1_4 = temp;
						temp = PT100.PT1_1 - PT100.PT1_2;
						
						PT100.PT_RES_1 = (uint16_t)(((int64_t)temp * 120000ULL) / PT100.PT1_4);
						PT100.PT100_temp_1 = PT100_Temp_Calculate(PT100.PT_RES_1);

					}
					flag_pt100_update = 1;
				}
				break;
			case 2:
				if(channel==CM_CHANNEL_TEMP_ADC1)
				{
					PT100.PT2_1 = temp;
				}
				else if(channel==CM_CHANNEL_TEMP_ADC2)
				{
					PT100.PT2_2 = temp;
					PT100.PT_RES_2 = (uint16_t)(((int64_t)PT100.PT2_1 * 120000ULL) / PT100.PT2_2);
					PT100.PT100_temp_2 = Get_PT100temp(PT100.PT_RES_2);
				}
				break;
			case 3:
				if(channel==CM_CHANNEL_TEMP_ADC1)
				{
					PT100.PT3_1 = temp;
				}
				else if(channel==CM_CHANNEL_TEMP_ADC2)
				{
					PT100.PT3_2 = temp;
					PT100.PT_RES_3 = (uint16_t)(((int64_t)PT100.PT3_1 * 120000ULL) / PT100.PT3_2);
					PT100.PT100_temp_3 = Get_PT100temp(PT100.PT_RES_3);
				}
				break;
			default:
				break;
			}		
			if(channel==CM_CHANNEL_TEMP_ADC2)
			{
				
				init = 1;
				sw= (sw+1)%4;
//				if(sw==0)
//					sw=2;
			}
			temp_cnt=0;
			channel=(channel+1)%2;
		}
	}
}

