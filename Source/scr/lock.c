#include "lock.h"
#include "main_para.h"
#include "ZDP1460.h"

extern void Delay_ms(uint16_t time);

static uint8_t flag_lid_left=0;
static uint8_t open_delay=0,close_delay=0;//开到位延时，关到位延时
static uint8_t close_interval_cnt=0;//吸合式门锁间隔计数

void lock_type_init(void)
{
	if(lock_mode==2)
	{
		gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_9);//error_door
		ctrl_error_door(1);
	}
	else
		gpio_init(GPIOC, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_9);//error_door
	
	if(lock_mode==4)
	{
		gpio_init(GPIOA, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_4);//lock_power6,
		gpio_init(GPIOF, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_15);//ctrl_door6
		lock_power6(1);
		ctrl_door6(1);
	}
	else
	{
		gpio_init(GPIOA, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_4);//KEY9,
		gpio_init(GPIOF, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_15);//KEY6
	}
}

FlagStatus sig_error_door(void)
{
	switch(lock_mode)
	{
		case 0:
		case 1:
		case 3:
			return error_door;
		case 2:
			return error_door2;
		case 4:
			return error_door6;
		default:
			return SET;
	}
}

FlagStatus sig_open_ok(void)
{
	switch(lock_mode)
	{
		case 1:
			return lock;
		case 3:
			return open_ok7;
		case 4:
			return open_ok6;
		default:
			return SET;
	}
}

FlagStatus sig_close_ok(void)
{
	switch(lock_mode)
	{
		case 3:
			return close_ok7;
		case 4:
			return close_ok6;
		default:
			return SET;
	}
}

void lock_init(void)//锁初始化
{
	lock_type_init();
	
	flag_open_door=0;
	switch(lock_mode)
	{
		case 1:
			if(sig_open_ok())
			{
				Delay_ms(10);
				if(sig_open_ok())
				{
					lock_open();
				}
			}
			break;
		case 3:
		case 4:
			//门盖盖下，未关到位，关锁
			if((!(sig_error_door()^lid_polar))&&sig_close_ok())
			{
				Delay_ms(10);
				if((!(sig_error_door()^lid_polar))&&sig_close_ok())
				{
					lock_close();
				}
			}
			else if((sig_error_door()^lid_polar)&&sig_open_ok())//门盖打开，未开到位，开锁
			{
				Delay_ms(10);
				if((sig_error_door()^lid_polar)&&sig_open_ok())
				{
					lock_open();
				}
			}
			break;
		default:
			break;
	}
}

void lock_open(void)//开锁
{
	if(!flag_open_door)
	{
		flag_open_door=1;
		Open_Door_Cnt=0;
		switch(lock_mode)
		{
			case 2:ctrl_error_door(0);break;
			case 3:
				if(!flag_open_ok){
					ctrl_door(1);	  //开门
				}
				break;
			case 4:
				if(!flag_open_ok)
				{
					ctrl_door6(0);
					lock_power6(0);
					open_delay=0;
				}
				break;
			default:ctrl_door(1);break;
		}
	}
}

void lock_close(void)//关锁
{
	if(!flag_open_door)
	{
		flag_open_door=0x10;
		Open_Door_Cnt=0;
		switch(lock_mode)
		{
			case 3:
				if(!flag_close_ok){
					ctrl_door(1);
				}
				break;
			case 4:
				if(!flag_close_ok){
					ctrl_door6(1);
					lock_power6(0);
					close_delay=0;
				}
				break;
			default:break;
		}
	}
}

void lock_signal_scan(void)//门锁检测  15ms
{
	static uint8_t debounce_error_door=0,debounce_lock=0;
	static uint8_t debounce_open_ok=0,debounce_close_ok=0;
	
	if(lock_mode<=1)
	{
		if((!(sig_error_door()^lid_polar))&&(!flag_error_door))
		{
			debounce_error_door++;
			if(debounce_error_door>=4)
			{
				debounce_error_door=0;
				flag_error_door=1;
				flag_door_up=1;
			}
		}
		else if((sig_error_door()^lid_polar)&&(flag_error_door))
		{
			debounce_error_door++;
			if(debounce_error_door>=4)
			{
				debounce_error_door=0;
				flag_error_door=0;
				flag_door_up=1;
			}
		}
		else
			debounce_error_door=0;
		
		if(lock_mode==1)
		{
			if((!sig_open_ok())&&(!flag_lock))
			{
				debounce_lock++;
				if(debounce_lock>=4)
				{
					debounce_lock=0;
					flag_lock=1;
					
					if(flag_open_door)
					{
						flag_force_stop=1;
						lock_time_out();
					}
				}
			}
			else if((sig_open_ok())&&(flag_lock))
			{
				debounce_lock++;
				if(debounce_lock>=4)
				{
					debounce_lock=0;
					flag_lock=0;
				}
			}
			else
				debounce_lock=0;
		}
	}
	else if(lock_mode==2)
	{
		if((!sig_error_door())&&(!flag_error_door))
		{
			debounce_error_door++;
			if(debounce_error_door>=4)
			{
				debounce_error_door=0;
				flag_error_door=1;
				flag_door_up=1;
			}
		}
		else if((sig_error_door())&&(flag_error_door))
		{
			debounce_error_door++;
			if(debounce_error_door>=4)
			{
				debounce_error_door=0;
				flag_error_door=0;
				flag_door_up=1;
			}
		}
		else
			debounce_error_door=0;
	}
	else if(lock_mode==3 || lock_mode==4)
	{
		if((!sig_open_ok())&&(!flag_open_ok))
		{
			debounce_open_ok++;
			if(debounce_open_ok>=4)
			{
				debounce_open_ok=0;
				flag_open_ok=1;
				
				if(flag_open_door==1)
				{
					if(lock_mode==4 && push_time)
						open_delay=1;
					else
					{
						flag_force_stop=1;
						lock_time_out();
					}
				}
			}
		}
		else if((sig_open_ok())&&(flag_open_ok))
		{
			debounce_open_ok++;
			if(debounce_open_ok>=4)
			{
				debounce_open_ok=0;
				flag_open_ok=0;
			}
		}
		else
			debounce_open_ok=0;
		
		if((!sig_close_ok())&&(!flag_close_ok))
		{
			debounce_close_ok++;
			if(debounce_close_ok>=4)
			{
				debounce_close_ok=0;
				flag_close_ok=1;
				
				if(flag_open_door==0x10)
				{
					if(lock_mode==4 && pull_time)
						close_delay=1;
					else
					{
						flag_force_stop=1;
						lock_time_out();
					}
				}
			}
		}
		else if((sig_close_ok())&&(flag_close_ok))
		{
			debounce_close_ok++;
			if(debounce_close_ok>=4)
			{
				debounce_close_ok=0;
				flag_close_ok=0;
			}
		}
		else
			debounce_close_ok=0;
		
		if((!sig_error_door()^lid_polar)&&(!flag_lid_left))
		{
			debounce_error_door++;
			if(debounce_error_door>=5)
			{
				debounce_error_door=0;
				flag_lid_left=1;
				if(!flag_close_ok && !flag_open_door)
				{
					lock_close();
					close_interval_cnt=0;
				}
			}
		}
		else if((sig_error_door()^lid_polar)&&(flag_lid_left))
		{
			debounce_error_door++;
			if(debounce_error_door>=4)
			{
				debounce_error_door=0;
				flag_lid_left=0;
			}
		}
		else
			debounce_error_door=0;
		
		//关门过程中门盖打开了
		if(flag_open_door==0x10 && (sig_error_door()^lid_polar))
		{
			flag_force_stop=1;//停止关锁
			lock_time_out();
			close_interval_cnt=30;//				
		}
		if(close_interval_cnt)
		{
			close_interval_cnt--;
			if(close_interval_cnt==0)
			{
				if((sig_error_door()^lid_polar))//如果门盖还是开的，开锁
				{
					lock_open();
				}
			}
		}
		
		if(flag_lid_left && flag_close_ok)
		{
			if(!flag_error_door)
				flag_door_up=1;
			flag_error_door=1;
		}
		else
		{
			if(flag_error_door)
				flag_door_up=1;
			flag_error_door=0;
		}
		
		if(flag_open_door==1 && flag_open_ok && open_delay==0)
		{
			flag_force_stop=1;
			lock_time_out();
		}
	}
}

void lock_time_out(void)//门锁计时  10ms
{
	uint16_t open_time_comp=0;
	
	if(lock_mode==4)
	{
		if(open_delay)
		{
			open_delay++;
			if(open_delay>push_time)
			{
				open_delay=0;
				flag_force_stop=1;
			}
		}
		if(close_delay)
		{
			close_delay++;
			if(close_delay>pull_time)
			{
				close_delay=0;
				flag_force_stop=1;
			}
		}
	}
	
	if(lock_mode==2)
		open_time_comp=100;
	else
		open_time_comp=open_time;
	
	if(flag_open_door)
	{
		Open_Door_Cnt++;
		
		if(flag_force_stop)
			Open_Door_Cnt=open_time_comp;
		
		if(Open_Door_Cnt>=open_time_comp)
		{			
			Open_Door_Cnt=0;
			if(lock_mode==2)
			{
				ctrl_error_door(1);
			}
			else if(lock_mode==4)
			{
				lock_power6(1);
				ctrl_door6(1);
			}
			else
			{
				ctrl_door(0);
			}
			
			if(!flag_force_stop && (run_state==0)&&(!flag_error_val))
			{
				if(lock_mode==1)
					flag_error_val=18;//锁到位信号无效
				else if(lock_mode>=3)
				{
					if(flag_open_door<0x10)
						flag_error_val=21;//开锁超时
					else
						flag_error_val=22;//关锁超时
				}
			}
			flag_open_door=0;
			flag_force_stop=0;
			
			open_state=0;
			ZDP_Transition(cmd_write,Z83,1);
		}
	}
}
