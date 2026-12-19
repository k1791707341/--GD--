#include "temp_control.h"
#include "math.h"

enum
{
	temp_state_idle = 0,
	temp_state_heat = 1,
	temp_state_cool = 2,
	temp_state_heat_count = 3,
	temp_state_cool_count
};

extern unsigned char temp_scale;//档位：该值越大，加热点随时间下降越慢   P66可调  1-10

unsigned char temp_control(unsigned char enable,int16_t temp_meature,int16_t temp_set_val,unsigned char rang_up,unsigned char rang_down)//200ms
{
	static unsigned char temp_state=0,count=0;
	static int16_t last_temp_val=0;
	static unsigned int heat_time=0;
	static unsigned int heat_temp=0;//不加热温度点
	static unsigned int heat_overflow_temp=0,heat_overflow_time=0;
	
	temp_meature = (temp_meature + 3*last_temp_val)>>2;
	last_temp_val = temp_meature;
	if(!enable)
	{
		temp_state=temp_state_idle;
		count=0;
		heat_time=0;
		heat_overflow_time=0;
		return 0;
	}
	else if(enable==2)//状态进入第3阶段
	{ 
		heat_overflow_time=0;
		heat_overflow_temp=temp_meature;
		temp_state=temp_state_heat_count;
		return 0;
	}
	else if(enable==1)//进行温控
	{
		switch(temp_state)//当前控温状态
		{
			case temp_state_idle://判断加热还是制冷
			{
				if(temp_meature<temp_set_val-rang_down) //实际温度小于设定温度-rang_down
				{
					temp_state=temp_state_heat;  //进行加热
					heat_temp=temp_set_val;     //加热点=设定温度
					return 1;                     //加热
				}
				/*else if(temp_meature>temp_set_val+rang_up)
				{
					temp_state=temp_state_cool;
					//关
				}*/
				return 0;
			}break;
			case temp_state_heat:
			{
				heat_time++;
				if(temp_scale>20 || temp_scale==0)
					temp_scale=3;
				heat_temp=temp_set_val-heat_time/temp_scale;//1秒减0.1摄氏度
				if(temp_meature>=heat_temp)//实际温度超过加热温度
				{
					//heat_time=0;
					heat_overflow_time=0;
					heat_overflow_temp=temp_meature;
					temp_state=temp_state_heat_count;
					return 0;//关
				}
				return 1;//加热
			}break;
			/*case temp_state_cool:
			{
				temp_state=temp_state_idle;
				return 0;
			}break;*/
			case temp_state_heat_count:
			{
				heat_overflow_time++;
				if(temp_meature<=heat_overflow_temp)//寻找最高温度点
				{
					count++;
					if(count>15)//3S没有发现温度继续上升，则重新进入空闲状态
					{
						count=0;
						
						heat_time=0;
						temp_state=temp_state_idle;
					}
				}
				else
				{
					heat_overflow_temp=temp_meature;
					count=0;
				}		
				return 0;				
			}break;
			/*case temp_state_cool_count:
			{
				temp_state=temp_state_idle;
				return 0;
			}break;	*/
			default:temp_state=temp_state_idle;return 0;
		}		
	}
}
