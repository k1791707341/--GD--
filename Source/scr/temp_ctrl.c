#include "temp_ctrl.h"
#include "main_para.h"
#include "ZDP1460.h"

#include "math.h"
#include "stdlib.h"
#include "stdint.h"


uint8_t flag_PID_init;//PID自整定
uint32_t temp_ctrl_cnt;//温度计时
uint32_t time_d[5];
int16_t temp_up_max;
int16_t temp_down_max;

uint16_t P_cycle;//正周期

uint32_t Period=1200;//总周期
uint32_t Period_out=0;//加热
double measure_range;
double temp_Ku;
double temp_Kp;
double temp_Ti;
double temp_Ki;
double temp_Pout;
double temp_Iout;
double PID_out;

double temp_p1;
double temp_p2;
double temp_n;
double temp_out;

int16_t temp_up_buff;
int16_t temp_down_buff;
int16_t temp_down_line,temp_up_line;     
int16_t temp_set_dat;
_Bool flag_temp_up_down,flag_hot_cold;
uint8_t temp_frist=0;
uint8_t temp_frist_arrive=1;
_Bool flag_temp_stable=0;
int16_t temp_down_set,temp_up_set;
double temp_seta,temp_meaa;

unsigned int flag_heat_cool;//0：第一次为加热  1：第一次为制冷

unsigned char temp_ctrl(unsigned char init,int16_t t_set,unsigned char range_up,unsigned char range_down,int16_t t_mea)
{
	static unsigned char debounce_up_buff,debounce_down_buff;
	static int16_t temp_buff_set=0x7FFF;
	
	temp_set_dat=t_set; 
	
	if(temp_buff_set!=temp_set_dat)
	{
		temp_buff_set=temp_set_dat;
		init=1;
	}
	if(init)
	{                        //设定初始值
		temp_up_line=temp_set_dat+range_up;         //温控上下限
		temp_down_line=temp_set_dat-range_down;
		temp_up_set=temp_set_dat-1;                   //加热点初始化为设定值
		temp_down_set=temp_set_dat+1;                 //制冷点初始化为设定值
		temp_frist=0;                               //初状态置位 
		flag_temp_up_down=0;                        //上升下降标志初始化
		flag_hot_cold=0;                            //加热制冷状态
//		temp_frist_arrive=0;                        //第一次到达极值标志置位
		flag_temp_stable=0;		//温度未稳定状态

		return 2;
//		return(flag_hot_cold);
	}
	else
	{
		if(flag_PID_init)
		{
			temp_ctrl_cnt++;
		}
 		if(temp_frist)                             //状态控制
		{
			if(flag_temp_up_down)                     //如果在上升状态中
			{
				if(t_mea+1<temp_up_buff)                  //如果到达上升极值
				{
					debounce_up_buff++;
					if(debounce_up_buff>DELAY_TIME)
					{
						debounce_up_buff=0;
						flag_temp_up_down=0;                  //变更为下降状态
						temp_down_buff=t_mea;
					
						if(temp_frist_arrive==1)                 //第一次到达极值不进行计算
						{
							temp_frist_arrive=0;
							temp_down_max=t_mea;
						}
						else if(temp_frist_arrive==0)
						{
							if(cool_mode==1)
							{
								if(flag_PID_init==4||flag_PID_init==5)
								{
									temp_up_max=temp_up_buff;
								}
							}
							else
							{
								if(temp_up_buff>temp_up_line)
								{
									temp_down_set-=(temp_up_buff-temp_up_line)/2;
								}
								else
								{
									temp_down_set+=(temp_up_line-temp_up_buff)/2;
								}
								//固定范围
								if(temp_down_set>temp_up_line)
								{
									temp_down_set=temp_up_line;
								}
								if(temp_down_set<temp_down_line)
								{
									temp_down_set=temp_down_line;
								}
							}
						}
					}
				}
				else
				{
					if(t_mea>temp_up_buff)
						temp_up_buff=t_mea;
					
					if(t_mea>=t_set)
					{
						if(flag_PID_init&&flag_PID_init<6)
						{
							if(((!flag_heat_cool)&&(flag_PID_init%2==1))||((flag_heat_cool)&&(flag_PID_init%2==0)))
							{
								time_d[flag_PID_init-1]=temp_ctrl_cnt;
								flag_PID_init++;
							}
						}
					}
					debounce_up_buff=0;
				}
			}
			else                                      //如果在下降状态中
			{
				if(t_mea>temp_down_buff+1)                //如果到达下降极值
				{
					debounce_down_buff++;
					if(debounce_down_buff>DELAY_TIME)
					{
						debounce_down_buff=0;
						flag_temp_up_down=1;                  //切换升温状态
						temp_up_buff=t_mea;
						
						if(temp_frist_arrive==2)                 //第一次到达极值不进行计算
						{
							temp_frist_arrive=0;
						}
						else if(temp_frist_arrive==0)
						{
							if(cool_mode==1)
							{
								if(flag_PID_init==4||flag_PID_init==5)
								{
									temp_down_max=temp_down_buff;
								}
							}
							else 
							{
								if(temp_down_buff<temp_down_line)  //调整加热点
								{
									temp_up_set+=(temp_down_line-temp_down_buff)/2;
								}
								else
								{
									temp_up_set-=(temp_down_buff-temp_down_line)/2;
								}
								//固定范围
								if(temp_up_set>temp_up_line)
								{
									temp_up_set=temp_up_line;
								}
								if(temp_up_set<temp_down_line)
								{
									temp_up_set=temp_down_line;
								}
							}
						}
					}
				}
				else
				{
					if(t_mea<temp_down_buff)
						temp_down_buff=t_mea;
					
					if(t_mea<=t_set)
					{
						if(flag_PID_init&&flag_PID_init<6)
						{
							if(((flag_heat_cool)&&(flag_PID_init%2==1))||((!flag_heat_cool)&&(flag_PID_init%2==0)))
							{
								time_d[flag_PID_init-1]=temp_ctrl_cnt;
								flag_PID_init++;
							}
						}
					}
					debounce_down_buff=0;
				}
			}
		}
		if(!temp_frist)      //上电第一次温控
		{
			temp_frist=1;
			temp_up_buff=t_mea;
			temp_down_buff=t_mea;
			temp_up_max=0;
			temp_down_max=0;
			temp_ctrl_cnt=0;//温度计时
			time_d[0]=0;
			time_d[1]=0;
			time_d[2]=0;
			time_d[3]=0;
			time_d[4]=0;
			flag_PID_init=0;
			P_cycle=0;//正周期
			measure_range=0;
			temp_Ku=0;
			temp_Kp=0;
			temp_Ti=0;
			temp_Ki=0;
			temp_Pout=0;
			temp_Iout=0;
			PID_out=0;
			
			temp_p1=0;
			temp_p2=0;
			temp_n=0;
			temp_out=0;
			if(cool_mode==2)//温度点控制
			{
				temp_frist=3;//温度点控制
				temp_up_set=temp_set_dat+range_up*4/10;   //加热点初始化为设定值
				temp_down_set=temp_set_dat-range_up*4/10; //制冷点初始化为设定值
			}
			else
			{
				if(PID_init)
				{
					temp_frist=2;//跳过自整定
					temp_ctrl_cnt=Period;//温度计时
					temp_Kp=temp_seve_Kp;
					temp_Ki=temp_seve_Ki;
					temp_n=temp_seve_N;
				}
			}
			if(t_mea<temp_set_dat)
			{
				flag_temp_up_down=0;//温度下降态 
				flag_hot_cold=1;
				temp_frist_arrive=1;//以上升为首次极值
				flag_heat_cool=0;  //首次为加热
				return(flag_hot_cold);
			}
			else
			{
				flag_temp_up_down=1;//温度上升态 
				flag_hot_cold=0;
				temp_frist_arrive=2;//以下降为首次极值
				flag_heat_cool=1;	//首次为加热
				return(flag_hot_cold); 
			}
		}
		else if(temp_frist==1)//自整定
		{
			if(flag_hot_cold)//加热
			{
				if((flag_temp_up_down)&&(t_mea>=temp_down_set))
				{
					flag_hot_cold=0;
					if(!flag_PID_init)
					{
						flag_PID_init=1;
					}
				}
			}
			else
			{
				if((!flag_temp_up_down)&&(t_mea<=temp_up_set))
				{
					flag_hot_cold=1;
					if(!flag_PID_init)
					{
						flag_PID_init=1;
					}
				}
			}
			if(flag_PID_init==6)
			{
				flag_PID_init=0;
				Period=1200;
				measure_range=(temp_up_max-temp_down_max)/20.0;
				temp_Ku=1.0/(3.14*measure_range);
				temp_Kp=0.82*temp_Ku;
				temp_Kp=temp_Kp/2.0;
				if(!flag_heat_cool)
				{
					P_cycle=time_d[3]-time_d[2];
				}
				else
				{
					P_cycle=time_d[4]-time_d[3];
				}
//				temp_Ti=0.065*P_cycle;
				temp_Ti=3.25*P_cycle;
				temp_Ki=temp_Kp*Period/temp_Ti;
				temp_frist=2;
				temp_ctrl_cnt=Period;
				temp_p1=temp_up_max-t_set;
				temp_p2=t_set-temp_down_max;
				if(temp_p1<0.05)
				{
					temp_p1=0.05;
				}
				if(temp_p2<0.05)
				{
					temp_p2=0.05;
				}
				temp_n=temp_p1/temp_p2;
				if(temp_n>20)
				{
					temp_n=20;
				}
				else if(temp_n<0.05)
				{
					temp_n=0.05;
				}
				{
					PID_init=1;
					temp_seve_Kp=temp_Kp/2;
					temp_seve_Ki=temp_Ki;
					temp_seve_N=temp_n;
					flag_para_save=1;
					pid_init_finish=1;
					ZDP_Transition(cmd_special,ZA1,1);
				}
			}
			return(flag_hot_cold);
		}
		else if(temp_frist==2)//PID控制
		{
			if(temp_ctrl_cnt<(Period-1))
				temp_ctrl_cnt++;
			else
				temp_ctrl_cnt=0;
			if(temp_ctrl_cnt==0)
			{
			//	temp_Pout=temp_Kp*((double)((int16_t)t_set-t_mea))/10.0;
				temp_Kp=temp_seve_Kp;//更改后可在下个周期装填
				temp_seta=(double)t_set;
				temp_meaa=(double)t_mea;
				temp_Pout=(temp_Kp*(temp_seta-temp_meaa)/10.0);
				if((run_state==1)&&v_measure&&v_set_val)
				{
					temp_n=temp_seve_N+((v_set_val*1.0*temp_seve_N)/(double)v_set_max);
				}
				else 
				{
					temp_n=temp_seve_N;
				}
				if(temp_seve_N>=20||temp_seve_N<=0.05||temp_n>=20)
				{
					temp_Ki=temp_seve_Ki/2;
					Period=600;
				}
				else
				{
					temp_Ki=temp_seve_Ki;
					Period=1200;
				}
				if(temp_Pout>=1)
				{
					temp_Pout=1;
					temp_Iout=0;
				}
				else if(temp_Pout<(-1/temp_n))
				{
					temp_Pout=(-1/temp_n);
					temp_Iout=0;
				}
				else
				{
					temp_Iout+=temp_Ki*(temp_seta-temp_meaa)/10.0;
					if(temp_Iout>=1)
					{
						temp_Iout=1;
					}
					else if(temp_Iout<=(-1/temp_n))
					{
						temp_Iout=(-1/temp_n);
					}
				}
				PID_out=temp_Pout+temp_Iout;
				if(PID_out>=1)
				{
					PID_out=1;
				}
				else if(PID_out<=(-1/temp_n))
				{
					PID_out=(-1/temp_n);
				}
				temp_out=(temp_n*(PID_out+(1/temp_n)))/(temp_n+1);
				Period_out=Period*temp_out;
			}
			if(temp_ctrl_cnt<Period_out)
			{
				flag_hot_cold=1;
			}
			else 
			{
				flag_hot_cold=0;
			}
			return(flag_hot_cold);
		}
		else //if(temp_frist==3)//温度点控制
		{
			if(flag_hot_cold)//加热
			{
				if((flag_temp_up_down)&&(t_mea>=temp_down_set))
				{
					flag_hot_cold=0;
				}
			}
			else
			{
				if((!flag_temp_up_down)&&(t_mea<=temp_up_set))
				{
					flag_hot_cold=1;
				}
			}
			return(flag_hot_cold);
		}
	}
}  

void temp_heat_delay(unsigned char heat_delay,int16_t t_mea)
{
	static uint16_t heat_delay_cnt=0;
	//温度点控制时启用
	if((cool_mode==2)&&flag_temp_stable && heat_delay)//稳定状态 
	{
		if(flag_hot_cold)//加热状态
		{
			heat_delay_cnt++;
			if(heat_delay_cnt>=heat_delay*10)
			{
				 heat_delay_cnt=0;
				 flag_hot_cold=0;//变成制冷态
				 flag_temp_up_down=1;//切换为升温状态
				 temp_up_buff=t_mea;
			}	
		}
		else
			heat_delay_cnt=0;
	}
	else
		heat_delay_cnt=0;
}

int16_t temp_disp_shied(int16_t t_meac,int16_t ctrl_a_set)
{
	static int16_t pre_temperature=400,last_temperature=0;
	int16_t temp_m_buff;
	
	temp_m_buff=t_meac;
	
	if(abs(temp_m_buff-last_temperature)>20)//有2度的跳变
	{
		last_temperature=temp_m_buff;
		pre_temperature=temp_m_buff;
		flag_temp_stable=0;
		return(pre_temperature);
	}
	else
	{
		last_temperature=temp_m_buff;
		
		if(temp_m_buff>ctrl_a_set)	       //显示数值需减小
		{
			if(temp_m_buff<pre_temperature)
				pre_temperature-=1;
			else
			{
				if(temp_m_buff>(pre_temperature+3))
					pre_temperature+=1;	
			}
		}
		else if(temp_m_buff<ctrl_a_set) 	 //显示数值需增大
		{
			if(temp_m_buff>pre_temperature)
				pre_temperature+=1;
			else
			{
				if(temp_m_buff<(pre_temperature-3))
					pre_temperature-=1;	
			} 	
		}
		else//if(temp_m_buff==ctrl_a_set) 	//显示数值需增大
		{
			pre_temperature=ctrl_a_set;	
		} 
			
		if((pre_temperature>=ctrl_a_set-2)&&(pre_temperature<=ctrl_a_set+2))
			flag_temp_stable=1;
		else if((pre_temperature>(ctrl_a_set+80))||(pre_temperature<(ctrl_a_set-80)))
			flag_temp_stable=0;
		if(!PID_init)
			flag_temp_stable=0;

		return(temp_m_buff);
	}
}

