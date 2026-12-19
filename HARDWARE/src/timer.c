#include "timer.h"
#include "system_define.h"
#include "main_para.h"
#include "temp_shaker.h"
#include "SD3078.h"

uint16_t volt_cal,volt_cnt;
unsigned char TMR_rotid_cnt=0;

//通用定时器1中断初始化
//arr：自动重装值。
//psc：时钟预分频数
//定时器溢出时间计算方法:Tout=((arr+1)*(psc+1))/Ft us.
//Ft=定时器工作频率,单位:Mhz
//这里使用的是定时器1!
void TIM1_Int_Init(uint16_t arr,uint16_t psc)
{
	/* ----------------------------------------------------------------------------
    TIMER1 Configuration: 
    TIMER1CLK = SystemCoreClock/3 = 40MHz.
    TIMER1 configuration is timing mode, and the timing is 0.67ms(4000/6000000 = 0.67ms).
    ---------------------------------------------------------------------------- */
	//3分频，120/3=40M，由定时器模拟PWM输出，频率减半，所以计算的频率为TIMER_FREQ (20000000UL)20M
	timer_parameter_struct timer_initpara;

	rcu_periph_clock_enable(RCU_TIMER1);
	timer_deinit(TIMER1);
	
	/* TIMER1 configuration */
	timer_initpara.prescaler         = psc;
	timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
	timer_initpara.counterdirection  = TIMER_COUNTER_UP;
	timer_initpara.period            = arr;
	timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
	timer_initpara.repetitioncounter = 0;
	timer_init(TIMER1, &timer_initpara);

	timer_interrupt_enable(TIMER1, TIMER_INT_CH0);
	timer_enable(TIMER1);
	
	nvic_irq_enable(TIMER1_IRQn, 1, 1);
}

//定时器1中断服务函数
void TIMER1_IRQHandler(void)
{
	static uint16_t half_sec_cnt=0;
	
	if(SET == timer_interrupt_flag_get(TIMER1, TIMER_INT_CH0)) //溢出中断
	{
		/* clear channel 0 interrupt bit */
		timer_interrupt_flag_clear(TIMER1, TIMER_INT_CH0);

		mscounter++;

		half_sec_cnt++;
		if(half_sec_cnt>=250)
		{
			half_sec_cnt=0;
			volt_cal=volt_cnt;
			volt_cnt=0;
		}
		
		if(RS485_tx_finish)
		{
			RS485_tx_finish++;
			if(RS485_tx_finish>=4)//>=2,通信失败，>=3,通信成功，为保证通信质量，最终定为>=4
			{
				RS485_tx_finish=0;
				EN_485(0);
			}
		}
		//摇床专属温控 PWM 任务 (每 2ms 调用一次)
		if (cool_sel == 4&&flag_zdp4600_init) 
		{
			Shaker_PWM_Task();
		}
	}
}

void timer2_config(void)
{
    /* ----------------------------------------------------------------------------
    TIMER2 Configuration: 
    TIMER2CLK = SystemCoreClock/2 = 0.125MHz.
    TIMER2 configuration is timing mode, and the timing is 0.67ms(4000/6000000 = 0.67ms).
    ---------------------------------------------------------------------------- */
    timer_parameter_struct timer_initpara;

    rcu_periph_clock_enable(RCU_TIMER2);
    timer_deinit(TIMER2);

    /* TIMER1 configuration */
    timer_initpara.prescaler         = 479;
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 0xffff;
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
		timer_initpara.repetitioncounter = 0;
    timer_init(TIMER2, &timer_initpara);

    timer_interrupt_enable(TIMER2, TIMER_INT_CH0);
    timer_enable(TIMER2);
		
		nvic_irq_enable(TIMER2_IRQn, 1, 2);
}

void TIMER2_IRQHandler(void)
{
	if(SET == timer_interrupt_flag_get(TIMER2, TIMER_INT_CH0))
	{
        /* clear channel 0 interrupt bit */
		timer_interrupt_flag_clear(TIMER2, TIMER_INT_CH0);	
		TMR_rotid_cnt++;
	
		if(TMR_rotid_cnt>5)
		{
			TIMER_CNT(TIMER2)=0;
			
			TMR_rotid_cnt=0;
			rotorid_cnt=0;
		}
	}
}

void timer3_config(void)
{
    /* ----------------------------------------------------------------------------
    TIMER1 Configuration: 
    TIMER1CLK = SystemCoreClock/2 = 60MHz.
    TIMER1 configuration is timing mode, and the timing is 0.67ms(4000/6000000 = 0.67ms).
    ---------------------------------------------------------------------------- */
    timer_parameter_struct timer_initpara;

    rcu_periph_clock_enable(RCU_TIMER3);
    timer_deinit(TIMER3);

    /* TIMER1 configuration */
    timer_initpara.prescaler         = 1;
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 1000;
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
		timer_initpara.repetitioncounter = 0;
    timer_init(TIMER3, &timer_initpara);

    timer_interrupt_enable(TIMER3, TIMER_INT_CH0);
    timer_enable(TIMER3);
		
		nvic_irq_enable(TIMER3_IRQn, 1, 0);
}

void TIMER3_IRQHandler(void)
{
	static uint8_t flag_count_cnt=2;
//	static uint8_t flag_count=0;
	static uint8_t flag_rotorid_cnt=2;
	static unsigned long int Cal_Val3=0,Cal_Val5=0,Cal_Val7=0;
	static unsigned long int cal_buf_val1=0,cal_buf_val2=0;
	static uint16_t Rotor_Val[5]={0,0,0,0,0};
	static unsigned long int cal_r_1,cal_r_2,cal_r_3,cal_r_val1,cal_r_val2;
	if(SET == timer_interrupt_flag_get(TIMER3, TIMER_INT_CH0))
	{
        /* clear channel 0 interrupt bit */
		timer_interrupt_flag_clear(TIMER3, TIMER_INT_CH0);	

		if(comm_mode>=2)//变频
		{
			if(((!brk_count())&&flag_count)||((brk_count())&&(!flag_count)))
			{
				flag_count_cnt--;
				if(!flag_count_cnt)
				{
					flag_count_cnt=2;
					flag_count=!flag_count;
					volt_cnt++;
				}
			}
		}
		else 
		{
			if(((!count)&&flag_count)||((count)&&(!flag_count)))
			{
				flag_count_cnt--;
				if(!flag_count_cnt)
				{
					flag_count_cnt=2;
					flag_count=!flag_count;
					volt_cnt++;
				}
			}
		}
		
		if(flag_hall_check)
		{
			if(((!rotor_id())&&flag_rotorid)||((rotor_id())&&(!flag_rotorid)))
			{
				flag_rotorid_cnt--;
				if(!flag_rotorid_cnt)
				{
					flag_rotorid_cnt=2;
					if(flag_rotorid)
						flag_rotorid=FALSE;
					else 
						flag_rotorid=TRUE;
					rotorid_cnt++;
					if(rotorid_cnt==1)
					{
						TMR_rotid_cnt=0;
						cal_r_3=TIMER_CNT(TIMER2);
					}
					else if(rotorid_cnt==3)
					{
						cal_r_1=TIMER_CNT(TIMER2);
						Cal_Val3=TMR_rotid_cnt*0xFFFF+cal_r_1-cal_r_3;
						TMR_rotid_cnt=0;
					}
					else if(rotorid_cnt==5)
					{
						cal_r_3=TIMER_CNT(TIMER2);
						Cal_Val5=TMR_rotid_cnt*0xFFFF+cal_r_3-cal_r_1;
						TMR_rotid_cnt=0;
						
						//2磁钢每次检测两个角度
						Cal_Val7=Cal_Val5;
					}
					else if(rotorid_cnt>=7)
					{
						cal_r_1=TIMER_CNT(TIMER2);
						Cal_Val7=TMR_rotid_cnt*0xFFFF+cal_r_1-cal_r_3;
						TMR_rotid_cnt=0;
					}
					
					if(((flag_rot_apart==1)&&(rotorid_cnt==5))||((flag_rot_apart==2)&&(rotorid_cnt>=7)))
					{
						rotorid_cnt=0;
						get_message=1;
						if(Cal_Val7>=Cal_Val3)
						{
							if(Cal_Val7>=Cal_Val5)//7最大
							{
								cal_r_1=Cal_Val7;
								cal_r_2=Cal_Val3;
								cal_r_3=Cal_Val5;
							}
							else//5最大
							{
								cal_r_1=Cal_Val5;
								cal_r_2=Cal_Val7;
								cal_r_3=Cal_Val3;
							}
						}
						else
						{
							if(Cal_Val5>=Cal_Val3)//5最大
							{
								cal_r_1=Cal_Val5;
								cal_r_2=Cal_Val7;
								cal_r_3=Cal_Val3;
							}
							else//3最大
							{
								cal_r_1=Cal_Val3;
								cal_r_2=Cal_Val5;
								cal_r_3=Cal_Val7;
							}
						}
						
						if(cal_r_1&&cal_r_2&&cal_r_3)
						{
							if(flag_rot_apart==1)//2磁钢
							{
								if(cal_r_2>cal_r_3)
									cal_r_2=cal_r_3;
								cal_r_val1=(cal_r_2*360)/(cal_r_1+cal_r_2);
								cal_r_val2=(cal_r_1*360)/(cal_r_1+cal_r_2);
							}
							else//3磁钢
							{
								cal_r_val1=(cal_r_2*360)/(cal_r_1+cal_r_2+cal_r_3);
								cal_r_val2=(cal_r_3*360)/(cal_r_1+cal_r_2+cal_r_3);
							}

							if((cal_buf_val1<=cal_r_val1+5)&&(cal_buf_val1+5>=cal_r_val1)&&(cal_buf_val2<=cal_r_val2+5)&&(cal_buf_val2+5>=cal_r_val2))
							{
								Rotor_Val[Rotor_Cnt]=cal_r_val1;
								Rotor_Val[Rotor_Cnt+2]=cal_r_val2;
								Rotor_Cnt++;
								if(Rotor_Cnt>1)
								{
									degree_r1=(Rotor_Val[0]+Rotor_Val[1])/2;
									degree_r2=(Rotor_Val[2]+Rotor_Val[3])/2;
									Rotor_Cnt=0;
									flag_get_degree=1;
								}
							}
							else
							{
								Rotor_Cnt=0;
								cal_buf_val1=cal_r_val1;
								cal_buf_val2=cal_r_val2;
							}
						}
					}
					else if(!flag_rot_apart)
					{
						rotorid_cnt=0;
					}
				}
			}	
		}
	}
}

void Delay_us(uint16_t time)
{    
   uint16_t i=0;  
   while(time--)
   {
      i=12;        //自己定义
      while(i--) ;    
   }
}

void Delay_ms(uint16_t time)
{    
   uint16_t i=0;  
   while(time--)
   {
      i=12000;    //自己定义
      while(i--) ;    
   }
}
