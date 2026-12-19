#include "rot_identify.h"
#include "main_para.h"
#include "uart.h"
#include "param_init.h"
#include "ZDP1460.h"
#include "stdlib.h"

#define ANGLE_DIFF 3

uint8_t r_check_val;	//转子识别相关

extern void stop(void);

void rot_descern(void)
{
	static uint16_t rot_cnt=0,degree_cnt=0;
	uint16_t buff_val1,buff_val2;
	
	if(run_state==1)
	{
		if(((v_measure>=200)||((v_set_val<200)&&((v_measure+80)>v_set_val)))&&(!flag_r_degree))
		{
			flag_r_degree=1;
			rot_cnt=0;
			degree_cnt=0;
			Rotor_Cnt=0;
			rotorid_cnt=0;
			flag_get_degree=0;
			degree_r1=0;
			degree_r2=0;
			get_message=0;
			flag_hall_check=1;	
		}
		if(flag_r_degree)
		{
			degree_cnt++;
			if(degree_cnt>67)//2S
			{
				if(get_message==0)
				{
					flag_error_val=12;		//无转子识别信号
					stop();		 //无转子识别信号
				}
			}
			if(degree_cnt>=300)//9S
			{
				flag_error_val=15;	  //无法识别是何种转子
				stop();
			}
		
			if(flag_get_degree)
			{
				flag_get_degree=0;
				//2磁钢识别，角度等于180°或小于起始角度
				if((flag_rot_apart==1)&&((degree_r1>(180-ANGLE_DIFF))||(degree_r1<(start_angle-ANGLE_DIFF))))
				{
					flag_error_val=13;	   //转子识别信号缺失
					stop();
				}
				//3磁钢识别，两个小角度中有任意一个大于120°或任意一个小于30°或两个都为120°
				else if((flag_rot_apart==2)&&\
					((degree_r1>(120+ANGLE_DIFF))||(degree_r2>(120+ANGLE_DIFF))||\
					((degree_r1>(120-ANGLE_DIFF))&&(degree_r2>(120-ANGLE_DIFF)))||\
					 (degree_r1<(30-ANGLE_DIFF))||(degree_r2<(30-ANGLE_DIFF))))
				{
					flag_error_val=13;	   //转子信号缺失
					stop();		  
				}
				else
				{
					uint8_t degree_num=0;
					
					buff_val1=degree_r1+ANGLE_DIFF;
					buff_val2=degree_r2+ANGLE_DIFF;
					
					if(flag_rot_apart==1)//2磁钢
					{
						degree_num=(buff_val1-start_angle)/angle_diff;
						buff_val1=start_angle+degree_num*angle_diff;
					}
					else//3磁钢
					{
						degree_num=(buff_val1-30)/10*10+(buff_val2-30)/10;
						buff_val1=buff_val1/10*10;
						buff_val2=buff_val2/10*10;
					}
					//角度差在允许误差范围之内
					if((abs(buff_val1-degree_r1)<=ANGLE_DIFF)&&((flag_rot_apart==1)||(abs(buff_val2-degree_r2)<=ANGLE_DIFF)))
					{
						degree_id=degree_num+1;//得到识别码
						
						degree_already=1;
						flag_r_degree=0;
						flag_hall_check=0;
						
						ZDP_Transition(cmd_special,ZA3,1);
					}
					else
					{
						rot_cnt++;
						if(rot_cnt>3)
						{
							flag_error_val=14;	   //所检测到的转子类型与机型不符
							stop();		  
						}
					}
				}
			}
		}
	}
}

