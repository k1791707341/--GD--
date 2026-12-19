#include "system_define.h"
#include "timer.h"
#include "param_init.h"
#include "ZDP1460.h"
#include "do_key.h"
#include "SD3078.h"
#include "adc.h"
#include "NTC.h"
#include "temp_ctrl.h"
#include "temp_control.h"
#include "temp_shaker.h"


#include "24cxx.h"
#include "uart.h"
#include "uart_print.h"
#include "rot_identify.h"
#include "lock.h"
#include "ZDP1460.h"
#include "CM1310.h"
#include "pt100.h"
#include "PT100_temp.h"
#include <string.h>

#define PARA_GLOBALS
#include "main_para.h"

int16_t env_temp_measure = 0;
DEBUG_INFO_Type g_debug_info;
extern uint16_t volt_cal;

extern void Delay_ms(uint16_t time);
/* 上电背光延时：mscounter 是 TIM1 的 2ms 计数，1400 × 2ms = 2800ms。
	 * 进主循环之前一次性阻塞等到这个计数，不再在主循环里轮询标志。*/
#define BL_ON_DELAY_TICKS   1400
/* 环境温度采样异常时的兜底值：33.3℃，单位 0.1℃，仅环境温度通道使用 */
#define ENV_TEMP_FAULT_DEFAULT   333

void input_sig_check(void);
void running(void);
void LED_ctrl(void);
void record_time_deal(void);
void err_detail_get(uint8_t type);
void get_NTC_temp(void);
void get_PT100_temp(void);
void get_env_temp(void);
//                  秒 分 时 周 日 月 年	//2019/9/10 8:20:10
Time_Def time_init={10,20, 8, 2,10, 9,19};	//初始化实时时间
Time_Def sysTime;
uint8_t heat_state=0;

void GPIO_Configuration(void)
{
	rcu_periph_clock_enable(RCU_GPIOA);
	rcu_periph_clock_enable(RCU_GPIOB);
	rcu_periph_clock_enable(RCU_GPIOC);
	rcu_periph_clock_enable(RCU_GPIOD);
	rcu_periph_clock_enable(RCU_GPIOE);
	rcu_periph_clock_enable(RCU_GPIOF);
	rcu_periph_clock_enable(RCU_GPIOG);
	
	gpio_init(GPIOA, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_8);//EN_485
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_13 | GPIO_PIN_14);//ctrl_ctrl3,ctrl_ctrl4
	gpio_init(GPIOD, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_0 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_7);//BL_EN,ctrl_ctrl1,ctrl_air3,ctrl_ctrl2
	gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_4 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_14 | GPIO_PIN_15);//LED1,ctrl_door1,ctrl_air1,key_en,key_brk
	gpio_init(GPIOG, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_5 | GPIO_PIN_9);//LCD_BL_EN,ctrl_air2
	
	gpio_init(GPIOA, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_8);//NET_OUT
	gpio_init(GPIOA, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_4 | GPIO_PIN_5);//K9,K8
	gpio_init(GPIOC, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9);//sig_fc,sig_move,lock,error_door
	gpio_init(GPIOD, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_1);//BL_STATE
	gpio_init(GPIOE, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_12);//K3,K2,K1,count
	gpio_init(GPIOF, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_14 | GPIO_PIN_15);//K7,K6
	
	gpio_init(GPIOG, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_10 | GPIO_PIN_12 | GPIO_PIN_13);//K5,K4,balance,brk_count,rotor_id

	gpio_init(GPIOC, GPIO_MODE_AIN, GPIO_OSPEED_2MHZ, GPIO_PIN_4 | GPIO_PIN_5);//NTC2,NTC1
	
	gpio_init(GPIOG, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_2MHZ, GPIO_PIN_4);//ZDP_RST,浮空输入
	gpio_init(GPIOD, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_2MHZ, GPIO_PIN_9);//ZDP_KEY,浮空输入
	
    //摇床引脚
		gpio_init(GPIOF, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_2);//门
    gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_1);           // PB1 泄压阀
    gpio_init(GPIOF, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ,
              GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_8 | GPIO_PIN_10);  // PF4加热 PF5压缩机 PF6照明 PF8灭菌 PF10风机
    // 初始化各引脚为默认低电平
    ctrl_valve(0);         // PB1 泄压阀 关
    ctrl_light(0);         // PF6 照明 关
    ctrl_steril(0);        // PF8 灭菌 关
    ctrl_fan(0);           // PF10 风机 关
    ctrl_heat_shaker(0);   // PF4 加热管 关
    ctrl_comp_shaker(0);   // PF5 压缩机 关
	
	EN_485(0);
	LED1(1);
	LCD_BL_EN(0);   /* PG5：上电先熄背光，进主循环前硬延时 2.8s 再点亮 */
//	ZDP_RST(0);//高电平ZDP芯片复位
//	ZDP_KEY(1);
	BL_EN(1);   

	
	key_brk(1);
	key_en(1);
	
	ctrl_door(0);
	ctrl_air(0);
	ctrl_H_L(0);
	ctrl_comp(0);
	ctrl_air3(0);
	ctrl_L_UV(0);
	ctrl_L_green(0);
	ctrl_L_red(0);
	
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
}

void nvic_config(void)
{
	nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);//设置NVIC中断分组2:2位抢占优先级，2位响应优先级
}

void DRIVE_IO_INIT(void)
{
	if(comm_mode<=1)//无刷
	{
		gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_15);
		key_brk(1);
	}
	else
	{
		gpio_init(GPIOE, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_15);
	}
	
	if(interface_sel==0)
	{
		switch(vfd_model)
		{
			case VFD_B:
				UART4_INIT(USART_STB_2BIT);
				break;
			case VFD_MS300:
			case VFD_E550:
			case HLP_C100:
				UART4_INIT(USART_STB_1BIT);
				break;
			default:
				UART4_INIT(USART_STB_1BIT);
				break;
		}
	}
	else
	{
		switch(vfd_model)
		{
			case VFD_B:
				USART0_INIT(USART_STB_2BIT);
				break;
			case VFD_MS300:
			case VFD_E550:
			case HLP_C100:
				USART0_INIT(USART_STB_1BIT);
				break;
			default:
				USART0_INIT(USART_STB_1BIT);
				break;
		}
	}
}

unsigned char time_out(unsigned short int *timer,unsigned short int time_out_val)
{
	unsigned short int diff;
	if(time_out_val==0)
	{
		*timer=mscounter;
		return(0);
	}
	else
	{
		diff=mscounter-*timer;
		if(mscounter>=(*timer))
			diff=mscounter-*timer;
		else
			diff=65536-*timer+mscounter;

		if(diff>=time_out_val)
		{
			*timer=mscounter;
			return(1);
		}
		else
		{
			return(0);
		}
	}
}

int main(void)
{
	uint16_t ms2,ms10,ms15,ms30,ms50,ms100,ms200,ms500,ms1000,s2;
	uint8_t debounce_balance=0;
	uint8_t falg_led=0;
	
	uint8_t heat_buff=0;
	uint8_t flag_comp_init=0;
	uint8_t t=0;
	uint16_t v_m[3];
	uint8_t v_cnt;
	uint8_t spk_delay;
	
  nvic_vector_table_set(NVIC_VECTTAB_FLASH,0x10000);
	
	nvic_config();
	GPIO_Configuration();
	
	TIM1_Int_Init(1999,119);//2ms时基
	timer2_config();//转子识别
	timer3_config();//测速
	
	USART1_INIT();//ZDP1460
	USART2_INIT();//与驱动板通信
	UART3_INIT();//与不平衡板通信，J32
	
	ADC_INIT(ADC_CHANNEL_13);//15屏幕自带,13接口板二
	
	AT24CXX_Init();
	
	Delay_ms(100);
//	SD3078_Init();
	RTC_ReadDate(&sysTime);
	
	get_param();
	
//	if(interface_sel!=0)
//		Interface_init();
	
	DRIVE_IO_INIT();
	dispatch_init(&uart_dispatch);
	
	dispatch_m_init(&uart_M_dispatch);//与不平衡板通信
	
	lock_init();
	
	ZDP_param_init();
	Shaker_Temp_Init();//
	cm1310_init();
	
	PID_init=1;
	flag_comp_pro=1;
	comp_pro_cnt=0;
	comp_pro_cnt2=1000;
	comp_standby_cnt=0;
	
	comp_out_state=0;
	valve_state=0;
	
	flag_zdp4600_init=0;
	
	time_out(&ms2,0);
	time_out(&ms10,0);
	time_out(&ms15,0);
	time_out(&ms30,0);
	time_out(&ms50,0);
	time_out(&ms100,0);
	time_out(&ms200,0);
	time_out(&ms500,0);
	time_out(&ms1000,0);
	time_out(&s2,0);
	

	/* ---- 上电背光延时 2.8s：进主循环前一次性阻塞等待 ----
	 * 此刻周期任务一个都还没开始跑，阻塞没有副作用；
	 * mscounter 由 TIM1 中断每 2ms 自增，是 volatile，循环不会被优化掉；
	 * 不用 Delay_ms(2800)：那是软件空循环，随优化等级变化，不准。*/
	while(mscounter < BL_ON_DELAY_TICKS)
	{
	}
	LCD_BL_EN(1);      /* PG5：屏背光使能，唯一背光控制脚 */
	while(1)
	{
		if(time_out(&ms2,1))
		{
			get_temp();
			

			
			if (interface_sel != 2){
				if((!balance())&&(flag_balance))
				{
					debounce_balance++;
					if(debounce_balance>=Imbalance_cnt)
					{
						debounce_balance=0;
						flag_balance=1;
					}
				}
				else if((balance())&&(flag_balance))
				{
					debounce_balance++;
					if(debounce_balance>=4)
					{
						debounce_balance=0;
						flag_balance=0;
					}
				}
				else
					debounce_balance=0;
			}
			if((run_state==1)&&(flag_balance))
			{
				flag_error_val=1;//不平衡
				stop();
			}
			
			if(comm_mode<3)
			{
				UART_Manage(&uart_dispatch);
				if(uart_dispatch.flag_uart.flag_err==1)
				{
					uart_dispatch.flag_uart.flag_err=0;
					flag_error_val=8;//通信故障
					stop();
					
					drive_data_en=0;
					if(flag_res_ZA8)
					{
						flag_res_ZA8=0;
						ZDP_Transition(cmd_special,ZA8,1);
					}
				}
			}
			
			ZDP_Manage();
			
			UART_M_Manage(&uart_M_dispatch);
		}
		if(time_out(&ms10,5))
		{
			input_sig_check();
			
			lock_time_out();
			
			if(comm_mode==3)
			{
				UART2_Manage();
				if(uart_bit.uart_error)
				{
					uart_bit.uart_error=0;
					flag_error_val=8;
					stop();
				}
			}
			cm1310_read_channel_stable();
		}
		if(time_out(&ms15,7))
		{
			lock_signal_scan();
			if(!flag_error_door && flag_UV_lamp_on)//门盖打开
			{
				flag_UV_lamp_on=0;
				ctrl_L_UV(0);
			}
//			do_btn();
		}
		if(time_out(&ms30,15))
		{
			if(flag_rot_adjust && !degree_already)
			{
				rot_descern();
			}
			if((flag_v_adjust)&&(!flag_rot_adjust))	 //非预冷状态且非转子识别状态且转速调整后
			{
				flag_v_adjust=0;
				
				if(v_set_val<0)
					v_sent_val=0;
				else
					v_sent_val=v_set_val;
				v_hope_val=v_set_val;
				
				if(run_state==1)
				{
					if(v_hope_val>v_disp_val)
						stable_state=1;
					else
						stable_state=2;
				}
				/* ===== 无刷模式（cool_sel==4）0 转速时"暂停电机"／"恢复电机"的判定 ===== */
				if(cool_sel==4 && v_set_val==0)
				{
					/* 目标转速为 0 = 暂停电机；flag_motor_paused 记录"已暂停"状态 */
					flag_motor_paused = 1;    /* 标记电机已暂停 */
					key_brk(0);
					key_en(1);
					flag_send=0;              /* 暂停期间不发送转速指令 */
				}
				else if(cool_sel==4 && flag_motor_paused)
				{
						flag_motor_paused = 0;
						key_en(0);
						key_brk(1);
						v_sent_val = v_set_val;
						v_hope_val = v_set_val;
						flag_send=1;
						if(comm_mode==1)
						{
								uart_tran.cmd=cmd_write;
								uart_tran.reg_addr=P0000;
								uart_tran.data_amount=1;
								UART_Transition(uart_tran,&uart_dispatch);
						}
				}
				else if(comm_mode==3)
					uart_bit.sent_v=1;
				else
				{
					flag_send=1;
					if(comm_mode==1)
					{
						uart_tran.cmd=cmd_write;
						uart_tran.reg_addr=P0000;
						uart_tran.data_amount=1;
						UART_Transition(uart_tran,&uart_dispatch);
					}
				}
			}
		}
		if(time_out(&ms50,25))
		{
			if(cool_sel == 4&&flag_zdp4600_init) 
			{
					// 摇床恒温控制
					Shaker_Temp_Control();   // PID 计算
			}
       else if((cool_sel>1)&&flag_zdp4600_init)
			{
				if(flag_temp_error==0)
				{
					if(cool_sel==2)
					{
						if(pid_init_finish)
						{
							pid_init_finish=0;
							temp_ctrl(1,temp_set_val,diff_high,diff_low,temp_measure);
						}
						
						if(comp_pro_cnt>comp_close_dalay && comp_close_dalay && !flag_error_door)//开盖除霜，控制压缩机时，关闭压缩机，控制电磁阀时，温度控制在15摄氏度
						{
							if(temp_ctrl_type==1)//压缩机控温
								heat_state=1;	  //不供电
							else//电磁阀，温度控制在15℃
							{
								heat_buff=temp_ctrl(0,150,diff_high,diff_low,temp_measure);
								if(heat_buff!=2)
									heat_state=heat_buff;
							}
						}
						else
						{
							heat_buff=temp_ctrl(0,temp_set_val,diff_high,diff_low,temp_measure);
							if(heat_buff!=2)
								heat_state=heat_buff;
						}
						
						if(temp_ctrl_type==1)//压缩机控温 //电磁阀一直制冷，开关根据极性 //压缩机开关控温，ECO有效
						{
							ctrl_air(signal_polar);
							valve_state=signal_polar;
							
							if(!flag_comp_pro)//压缩机不处于保护状态
							{
								if(heat_state==0 && comp_out_state==0)
								{
									if(flag_ptc)
									{
										comp_out_state=1;
										ctrl_comp(1);
									}
								}
								else if(heat_state==1 && comp_out_state==1)
								{
									comp_out_state=0;
									ctrl_comp(0);
									comp_pro_cnt2=0;
									flag_comp_pro=1;
								}
							}
						}
						else//电磁阀开关控温，压缩机只ECO有效
						{
							if(flag_comp_pro)//压缩机保护状态
								heat_state=0;	//不输出
							
							if(signal_polar)
								heat_state=!heat_state;
							ctrl_air(heat_state);
							valve_state=heat_state;
						}
					}
				}
				else
				{
					heat_state=0;	//不输出
					ctrl_air(signal_polar);
					valve_state=signal_polar;
					if(comp_out_state==1)
					{
						comp_out_state=0;
						ctrl_comp(0);
						comp_pro_cnt2=0;
						flag_comp_pro=1;
					}
				}
			}
			else
			{
				heat_state=0;	//不输出
				ctrl_air(0);
				valve_state=0;
				ctrl_comp(0);
				comp_out_state=0;
			}
			
			if(fast_spk_num)
			{
				spk_delay++;
				if(spk_delay==1)
				{
					if(interface_sel==0)
					{
						ctrl_BEEP((fast_spk_num-1)%2);
					}
				}
				else if(spk_delay>=5)
				{
					spk_delay=0;
					fast_spk_num--;
				}
			}
			else if(spk_num)
			{
				spk_delay++;
				if(spk_delay==1)
				{
					if(interface_sel==0)
					{
						ctrl_BEEP((spk_num-1)%2);
					}
				}
				else if(spk_delay>=10)
				{
					spk_delay=0;
					spk_num--;
				}
			}
		}
		if(time_out(&ms100,51))
		{			
			//get_NTC_temp();
			if (cool_sel == 4) {
				
				if (flag_pt100_update) {
            flag_pt100_update = 0;
            get_PT100_temp();
        }
				
			}
			if(!PID_init&&flag_temp_error)//探头出错 取消自整定
			{
				PID_init=1;
				flag_error_val=10;	//测温故障
			}
			
			if((flag_start)&&(((comm_mode<3)&&(!flag_send))||((comm_mode==3)&&(!flag_stat_send))))	//..................
			{
			  flag_start=0;

				stable_state=1;
				v_buff_val=0;
		
				flag_erreb=0;
				errb_cnt=0;
				
				clamp_cnt=0;
				v_disp_val=0;
	
				v_max_buff=0;
				
				zdp_cmd_state=1;
				ZDP_Transition(cmd_write,Z81,1);
				
				if(v_set_val|| cool_sel == 4)//新增:摇床可以纯控温
				{
					run_state=1;
					
					if (v_set_val)
					{
						key_brk(1);
						key_en(0);
					}
					else
					{
						flag_motor_paused = 1;
						key_brk(0);
						key_en(1);
						flag_send = 0;
					}
					
					//if(flag_e_imbalance || (flag_rot_apart==3 && flag_card_enable))//更新运行状态
						//UART_M_Transition(cmd_write,M0006,&uart_M_dispatch);
				
					if(comm_mode==1)
					{
						drive_data_en=1;
						
						uart_tran.cmd=cmd_read;
						uart_tran.reg_addr=P0301;//为了验证驱动程序是否支持读故障详情
						uart_tran.data_amount=1;
						UART_Transition(uart_tran,&uart_dispatch);
						
						uart_tran.cmd=cmd_read;
						uart_tran.reg_addr=P0200;
						uart_tran.data_amount=4;
						UART_Transition(uart_tran,&uart_dispatch);
					}
				}
				else
					flag_reserve_cool=1;
			}
			
			falg_led++;
			if(falg_led>9)
				falg_led=0;
			if(falg_led==1)
				LED1(0);
			else
				LED1(1);
			
			if(flag_error_val || rec_error_val)
			{
				ctrl_L_red(1);
			}
			else
			{
				ctrl_L_red(0);
			}
		
			if(cool_sel==2)
			{
				temp_heat_delay(heat_time,temp_measure);
			}
		}
		if(time_out(&ms200,101))
		{
			if(HL_switch_sel==1)
			{
				if(flag_HL_switch)
				{
					HL_switch_cnt++;
					if(HL_switch_cnt>=3)
					{
						HL_switch_cnt=0;
						switch (flag_HL_switch)
						{
							case 1:
								flag_HL_switch=2;
								ctrl_H_L(flag_H_L);
								break;
							case 2:
								flag_HL_switch=0;
								key_en(0);
								key_brk(1);
								break;
							default:
								break;
						}
					}
				}
			}
			else if(HL_switch_sel==2)
			{
				if(flag_HL_switch)
				{
					if(run_state!=1)
					{
						flag_HL_switch=0;
					}
					else if(flag_HL_switch==1)
					{
						if(comm_mode==1)
						{
							uart_tran.cmd=cmd_w_datas;
							uart_tran.reg_addr=P0103;
							uart_tran.data_amount=1;
							UART_Transition(uart_tran,&uart_dispatch);
						}
						flag_send=1;
						flag_HL_switch=2;
					}
					else if(!flag_send)
					{
						flag_HL_switch=0;
						key_en(0);
						key_brk(1);
					}
				}
			}
			else 
			{
				flag_HL_switch=0;
				HL_switch_cnt=0;
			}
			
			if(cool_sel==3 &&flag_zdp4600_init)
			{
				if(run_state==1)//电机运行
				{
					heat_state=temp_control(1,temp_measure,temp_set_val,diff_high,diff_low);
				}
				else
					heat_state=0;
				
				if(flag_temp_error==0)
				{
					ctrl_air(heat_state);	
				}	
				else
				{
					ctrl_air(0);
				}
			}
			
			if(flag_para_save)
			{
				flag_para_save=0;
				set_param();
			}
		}
		if(time_out(&ms500,251))
		{
			v_cnt++;//.................
			if(v_cnt>2)
				v_cnt=0;
			if((comm_mode==2)||(comm_mode==3))
				v_m[v_cnt]=volt_cal*60;
			else
				v_m[v_cnt]=volt_cal*40/motor_poles;
			v_measure=(v_m[0]+v_m[1]+v_m[2])/3;
			if(flag_ratio)
				v_measure=(v_measure*gear_ratio/1000);
			
			running();
			
			ZDP_Transition(cmd_special,ZA0,1);
			
			t++;
			if(t%2)
			{
				RTC_ReadDate(&sysTime);
				ZDP_Transition(cmd_special,ZA2,1);
			}
			
			if(flag_read_drive_ver==1)
			{
				if(drive_version!=0)
				{
					flag_read_drive_ver=0;
					ZDP_Transition(cmd_write,Z98,1);
				}
			}
			else if(flag_read_drive_ver==2)
			{
				if(imbalance_version!=0)
				{
					flag_read_drive_ver=0;
					ZDP_Transition(cmd_write,Z99,1);
				}
			}
			
			if(flag_e_imbalance)
			{
				ZDP_Transition(cmd_special,ZA5,1);
			}
			
			if(flag_comp_init==0 && flag_zdp4600_init)
			{
				if(comp_state_power_on && !flag_temp_error && temp_ctrl_type==0 && flag_ptc&& cool_sel != 4)//开机压缩机状态为1，
				{
					flag_comp_pro=0;
					comp_pro_cnt=0;
					ctrl_comp(1);
					comp_out_state=1;
				}
				flag_comp_init=1;
			}
			
			//if(flag_e_imbalance && run_state)//实时更新转速
				//UART_M_Transition(cmd_write,M0021,&uart_M_dispatch);
			
			LED_ctrl();
		}
		if(time_out(&ms1000,500))
		{
		 g_debug_info.PT1_1=PT100.PT1_1;
		 g_debug_info.PT1_2=PT100.PT1_2;
		 g_debug_info.PT1_3=PT100.PT1_3;
		 g_debug_info.PT100_temp_1=PT100.PT100_temp_1;

		 g_debug_info.PT_RES_1=PT100.PT_RES_1;

						/* 温度 PID 调试信息，各项按不同倍数定点化后上报 */
			g_debug_info.pid_hope    = (int32_t)(PIDPara_TempHeat.HopeVal    * 100);
			g_debug_info.pid_measure = (int32_t)(PIDPara_TempHeat.MeasureVal * 100);
			g_debug_info.pid_diff    = (int32_t)(PIDPara_TempHeat.DiffVal1   * 1000);
			g_debug_info.pid_diffsum = (int32_t)(PIDPara_TempHeat.DiffSum    * 1000);
			g_debug_info.pid_p_out   = (int32_t)(PIDPara_TempHeat.POutVal    * 10000);
			g_debug_info.pid_i_out   = (int32_t)(PIDPara_TempHeat.IOutVal    * 10000);
			g_debug_info.pid_d_out   = (int32_t)(PIDPara_TempHeat.DOutVal    * 10000);
			g_debug_info.pid_out     = (int32_t)(PIDPara_TempHeat.OutVal     * 10000);
			g_debug_info.pid_kp      = (int32_t)(PIDPara_TempHeat.Kp         * 1000);
			g_debug_info.pid_ti      = (int32_t)(PIDPara_TempHeat.Ti         * 1000);
			g_debug_info.pid_td      = (int32_t)(PIDPara_TempHeat.Td         * 1000);
			g_debug_info.pid_td      = (int32_t)(PIDPara_TempHeat.Td         * 1000);
			g_debug_info.heat_duty   = (PWMPara_TempHeat.PeriodSet > 0) ?
			                           (int32_t)((uint32_t)PWMPara_TempHeat.DutySet * 1000 / PWMPara_TempHeat.PeriodSet) : 0;
			g_debug_info.pid_group   = (int32_t)pid_use_num;   /* active PID group */

			// 定时上报调试数据结构
            ZDP_Transition(cmd_special, ZAA, 1);
			if (cool_sel == 4) {
        		Shaker_Comp_Control();          // 每秒 1 次
				Shaker_Temp_Slope_Calc();       // 斜率控制空函数，可留
			}

			//必须保留的安全底线：开门或报警自动关闭硬件
			if (flag_error_val || !flag_error_door) {
				if (flag_steril) {
						flag_steril = 0;
						ZDP_param.flag_steril = 0; // 同步回传变量，防闪烁
						ZDP_Transition(cmd_write, Z8A, 1);
						ctrl_steril(0);
				}
			}
			
			
			if(flag_zdp4600_init && cool_sel==2)
			{
				if(comp_model_sel==0 && temp_ctrl_type==0)//节能模式，电磁阀控温
				{
					if(comp_out_state==1)
					{
						flag_comp_pro=1;
						comp_pro_cnt=comp_open_dalay;
						comp_pro_cnt2=0;
					}
					ctrl_comp(0);
					comp_out_state=0;
				}
				else
				{
					if(comp_pro_cnt2<1000)//记录上次压缩机断电时间
						comp_pro_cnt2++;
					
					if((!run_state && !flag_reserve_cool) && comp_standby_dalay)//待机中
					{
						if(comp_standby_cnt<65500)
							comp_standby_cnt++;
						if(!flag_standby_pro)
						{
							if(comp_standby_cnt>=comp_standby_dalay)
								flag_standby_pro=1;
						}
					}
					else
					{
						flag_standby_pro=0;
						comp_standby_cnt=0;
					}
					
					if(flag_door_up)
					{
						flag_door_up=0;
						if(flag_standby_pro && flag_error_door && comp_open_dalay)//门盖盖上
						{
							flag_standby_pro=0;
							comp_standby_cnt=0;
							comp_pro_cnt=0;
						}
					}
					
					if(flag_standby_pro)
					{
						if(!flag_comp_pro)//非保护状态 断电
						{
							flag_comp_pro=1;
							comp_pro_cnt2=0;
							ctrl_comp(0);
							comp_out_state=0;
						}
						comp_pro_cnt=2000;//启动时可不用等待开启延时;
					}
					else if(!flag_error_door)//门盖打开
					{
						if(!flag_comp_pro)//非保护状态 延时 秒断电
						{
							comp_pro_cnt++;
							if(comp_pro_cnt>comp_close_dalay && comp_close_dalay)
							{
								flag_comp_pro=1;
								comp_pro_cnt=0;
								comp_pro_cnt2=0;
								ctrl_comp(0);
								comp_out_state=0;
							}
						}
						else
							comp_pro_cnt=0;
					}
					else
					{
						if(flag_comp_pro)//保护状态 延时 秒供电
						{
							comp_pro_cnt++;
							if(comp_pro_cnt>comp_open_dalay&&(comp_pro_cnt2>comp_pro_dalay))//停机 S内不能启动
							{
								flag_comp_pro=0;
								comp_pro_cnt=0;
								
								if(temp_ctrl_type==0 && flag_ptc)
								{
									ctrl_comp(1);
									comp_out_state=1;
								}
							}
						}
						else
							comp_pro_cnt=0;
					}
				}
			}
			if(flag_ptc==0 && comp_out_state==1&& cool_sel != 4)
			{
				flag_comp_pro=1;
				comp_pro_cnt=comp_open_dalay;
				comp_pro_cnt2=0;
				ctrl_comp(0);
				comp_out_state=0;
			}
			
			temp_disp_shied(temp_measure,temp_set_val);
			
			if(cool_sel != 4 &&comp_out_state==0 && comp1_state==1)
			{
				comp1_state=0;
				ctrl_comp1(0);
				comp1_open_cnt=0;
			}
			else if(cool_sel != 4 &&comp_out_state==1 && comp1_state==0)
			{
				comp1_open_cnt++;
				if(comp1_open_cnt>3)
				{
					comp1_open_cnt=0;
					comp1_state=1;
					ctrl_comp1(1);
				}
			}
			
			record_time_deal();
		}
		if(time_out(&s2,1000))
		{
			get_env_temp();
			if(comm_mode==1)
			{
				if(run_state&&(flag_err_stop==0))
				{
					uart_tran.cmd=cmd_read;
					uart_tran.reg_addr=P0200;
					uart_tran.data_amount=4;
					UART_Transition(uart_tran,&uart_dispatch);
					
					flag_error_check=2;
				}
			}
		}
	}
}

void get_env_temp(void)
{
    int16_t ntc_val;
    static uint8_t env_error_cnt = 0;
//    if (!flag_adc_adjust) return;
    flag_adc_adjust = 0;

    ntc_val = Temp_Calculate(adc_value);      // 0.01℃ 为单位
		 
    if ((ntc_val > NTC_LOW_LIMITE) && (ntc_val < NTC_UP_LIMITE)) {

        env_temp_measure = (int16_t)(ntc_val / 10);
        env_error_cnt = 0;
    } else {
        if (++env_error_cnt >= 3) {
            env_error_cnt = 0;
						env_temp_measure = ENV_TEMP_FAULT_DEFAULT;
        }
    }
}
void get_PT100_temp(void)
{
    static uint8_t temp_error_cnt = 0;
    int16_t pt100_val;
    
    // 获取 PT100 通道 1 的温度，已经是 0.1℃ 精度
    pt100_val = PT100.PT100_temp_1; 

    // 判断是否在有效范围内（大于下限且小于上限，因为越界会直接返回边界值）
    if((pt100_val > PT100_LOW_LIMITE) && (pt100_val < PT100_UP_LIMITE))	
    {
        // 处于正常范围，加上温度校准偏置
        temp_measure = pt100_val + temp_devi;	
        
        // 如果当前处于故障状态，连续 2 次正常则解除故障
        if(flag_temp_error)
        {
            temp_error_cnt++;
            if(temp_error_cnt >= 2)
            {
                temp_error_cnt = 0;
                flag_temp_error = 0;		
            }	
        }
        else
        {
            temp_error_cnt = 0;	
        }
    }
    else
    {
        // 处于越界或断线状态
        temp_error_cnt++;
        // 连续 3 次异常，才真正报测温故障
        if(temp_error_cnt >= 3)
        {
            temp_error_cnt = 0;
            flag_temp_error = 1;
            temp_measure = -999; //
        }
    }
}
void get_NTC_temp(void)
{
	int16_t TM7705_TempValue;
	static uint8_t temp_error_cnt=0;
	
	if(flag_adc_adjust)	 //
	{
		flag_adc_adjust=0;
		
		TM7705_TempValue=Temp_Calculate(adc_value);	////0.01的精度

		if((TM7705_TempValue>NTC_LOW_LIMITE)&&(TM7705_TempValue<NTC_UP_LIMITE))	
		{
			temp_measure=(int16_t)(TM7705_TempValue/10)+temp_devi;	//0.1的精度	 

			if(flag_temp_error)
			{
				temp_error_cnt++;
				if(temp_error_cnt>=2)
				{
					temp_error_cnt=0;
					flag_temp_error=0;		
				}	
			}
			else
				temp_error_cnt=0;	
		}
		else
		{
			temp_error_cnt++;
			if(temp_error_cnt>=3)
			{
				temp_error_cnt=0;
				flag_temp_error=1;
				temp_measure=-270;
			}
		}
	}
}

void record_time_deal(void)
{
	static uint8_t second_cnt=0;
	
	//通电累计时间
	record_time.Data.power_on_time.run_sec++;
	if(record_time.Data.power_on_time.run_sec>59)
	{
		record_time.Data.power_on_time.run_sec=0;
		record_time.Data.power_on_time.run_min++;
		if(record_time.Data.power_on_time.run_min>59)
		{
			record_time.Data.power_on_time.run_min=0;
			record_time.Data.power_on_time.run_hour++;
		}
		if(record_time.Data.power_on_time.run_min%5==0)
			flag_save_rec=1;
	}
	//离心累计时间
	if(run_state)
	{
		record_time.Data.run_time.run_sec++;
		if(record_time.Data.run_time.run_sec>59)
		{
			record_time.Data.run_time.run_sec=0;
			record_time.Data.run_time.run_min++;
			if(record_time.Data.run_time.run_min>59)
			{
				record_time.Data.run_time.run_min=0;
				record_time.Data.run_time.run_hour++;
			}
		}
	}
	//压缩机启动累计时间
	if(comp_out_state)
	{
		record_time.Data.comp_time.run_sec++;
		if(record_time.Data.comp_time.run_sec>59)
		{
			record_time.Data.comp_time.run_sec=0;
			record_time.Data.comp_time.run_min++;
			if(record_time.Data.comp_time.run_min>59)
			{
				record_time.Data.comp_time.run_min=0;
				record_time.Data.comp_time.run_hour++;
			}
		}
	}
	
	record_time_set();
	
	second_cnt++;
	if(flag_zdp4600_init && run_state==0 && second_cnt>=5)
	{
		second_cnt=0;
		ZDP_Transition(cmd_special,ZA6,1);
	}
}

void input_sig_check(void)
{
	static uint8_t debounce_fc=0,debounce_move=0;
	static uint8_t debounce_ptc=0;
	
	if((!sig_move)&&(!flag_move))
	{
		debounce_move++;
		if(debounce_move>=4)
		{
			debounce_move=0;
			flag_move=1;
		}
	}
	else if((sig_move)&&(flag_move))
	{
		debounce_move++;
		if(debounce_move>=4)
		{
			debounce_move=0;
			flag_move=0;
		}
	}
	else
		debounce_move=0;
	
	if((!sig_fc)&&(!flag_fc))
	{
		debounce_fc++;
		if(debounce_fc>=4)
		{
			debounce_fc=0;
			flag_fc=1;
		}
	}
	else if((sig_fc)&&(flag_fc))
	{
		debounce_fc++;
		if(debounce_fc>=4)
		{
			debounce_fc=0;
			flag_fc=0;
		}
	}
	else
		debounce_fc=0;
	
	if(interface_sel==1)
	{
		if((!mcu_ptc)&&(!flag_ptc))
		{
			debounce_ptc++;
			if(debounce_ptc>=4)
			{
				debounce_ptc=0;
				flag_ptc=1;
			}
		}
		else if((mcu_ptc)&&(flag_ptc))
		{
			debounce_ptc++;
			if(debounce_ptc>=4)
			{
				debounce_ptc=0;
				flag_ptc=0;
			}
		}
		else
			debounce_ptc=0;
	}
	else
		flag_ptc=1;
}

void running(void)
{
	static uint8_t error_max_cnt=0;
	static uint8_t stop_cnt=0;
	static uint8_t drive_stop_cnt=0;
	static uint8_t stable_times=0;
	static uint8_t flag_reset=0;
	
	if(run_state)
	{
		if(run_state==1)
		{
			v_error_max=v_set_max+500;
			
			if(v_measure>v_error_max)
			{
				error_max_cnt++;
				if(error_max_cnt>2)
				{
					error_max_cnt=0;
					flag_error_val=2;//超速
					err_detail_get(0);//获取故障详情
					stop();
				}
				else
				{
					v_measure=v_error_max;
				}
			}
			else
				error_max_cnt=0;

			if(lid_check && !flag_error_door)
			{
				flag_error_val=3;//门盖未盖
				stop();
			}
			else if(flag_balance)
			{
				flag_error_val=1;//不平衡
				stop();
			}
			else if(flag_move)
			{
				flag_error_val=24;//传动故障
				stop();
			}
			else if(flag_fc)
			{
				flag_error_val=25;//变频器保护
				stop();
			}
			else if(cool_sel>1 && flag_temp_error)
			{
				flag_error_val=10;	//测温故障
				stop();
			}
			else if(flag_e_imbalance && flag_rfid_comm_err==1)
			{
				flag_error_val=31;	//不平衡板通信故障
				stop();
			}
			else 
			{
				if((comm_mode==3)&&(v_measure+30<v_hope_val))
				{
					if(v_measure>v_buff_val)
					{
						stable_times=0;
						v_buff_val=v_measure;
					}
					else if(v_measure>v_hope_val-v_hope_val/10)
					{
						stable_times++;
						if(stable_times>=16)
						{
							stable_times=0;
							v_sent_val=v_sent_val+(v_hope_val-v_measure);
							
							if(v_sent_val>v_hope_val+v_hope_val/10)
								v_sent_val=v_hope_val+v_hope_val/10;
							
							uart_bit.sent_v=1;
						}
					}
				}
				if(stable_state)
				{
					if(stable_state==1)
					{
						if((v_measure+100)>v_hope_val)
						{
							stable_state=0;
							v_disp_val=v_hope_val;
							flag_erreb=0;
							errb_cnt=0;
						}
						else if(v_measure>v_disp_val)
							v_disp_val=v_measure;
						
						if(!flag_rot_adjust)
							errb_cnt++;
						//5分钟后转速还未稳定                     升速时间+1分钟还未稳定                      升速时间+2分钟还未稳定
						if(flag_erreb==0 && ((comm_mode==0 && errb_cnt>600) || ((comm_mode==1 || comm_mode==2) && errb_cnt>acc_time*2+120) || (comm_mode==3 && errb_cnt>acc_time*2+240)))
						{
							flag_erreb=1;
							errb_cnt=0;
							err_detail_get(2);//获取故障详情
						}
					}
					else if(stable_state==2)
					{
						if(v_measure<v_hope_val+100)
						{
							stable_state=0;
							v_disp_val=v_hope_val;
						}
						else if(v_measure<v_disp_val)
							v_disp_val=v_measure;
					}
				}
				else
				{
					if((v_measure+1600)<v_hope_val)
					{
						v_disp_val=v_measure;
						stable_state=1;
					}
					else if(v_measure>v_hope_val+1600)
					{
						v_disp_val=v_measure;
						stable_state=2;
					}
				}
			}
			
			if(comm_mode<3 && (comm_mode!=1))
			{
				if((stable_state==2)||(stable_state==0))
					v_max_buff=v_hope_val;
				else
				{
					if(v_measure>v_max_buff)
						v_max_buff=v_measure;
				}	
				if(v_measure+300<v_max_buff)
				{
					drive_stop_cnt++;
					if(drive_stop_cnt>2)
					{
						if(!flag_error_check)
						{
							//serial_sent();
							flag_send=1;
							
							flag_error_check=2;
							drive_stop_cnt=0;
						}
						else if(drive_stop_cnt>10)
						{
							drive_stop_cnt=0;
							flag_error_check=0;
						}
					}
				}
				else
				{
					drive_stop_cnt=0;
					flag_error_check=0;
				}
			}
			//只有当期望转速大于 0 时，才去检测测速是否丢失
			if(!v_measure&& v_hope_val > 0)
			{
				clamp_cnt++;
				if(clamp_cnt>20)
				{
					clamp_cnt=0;		
					if(comm_mode==3||comm_mode==1)
					{
						flag_error_val=7;
						err_detail_get(0);//获取故障详情
					}
					else
						flag_error7=1;
					
					stop();
				}
			}
			else
				clamp_cnt=0;	
		}
		else if(run_state==2)
		{
			if(v_measure<v_disp_val)
				v_disp_val=v_measure;
			
			if(free_speed && v_measure<=free_speed)
			{
				if(comm_mode<=1)
				{
					key_brk(1);
				}
				else if(comm_mode==2)
				{
					flag_speed_free=1;
					flag_send=1;
				}
				else if(comm_mode==3 && vfd_model==VFD_MS300)
				{
					flag_speed_free=1;
					uart_bit.sent_free=1;
				}
			}
			
			if(v_measure<=15)
			{
				stop_cnt++;
				if(stop_cnt>=2)
				{
					key_brk(1);
					stop_cnt=0;
					
					if (!flag_motor_paused) 
					{
						// ====== 只有在真正停机（非暂停）时，才执行以下所有逻辑 ======
						run_state=0;
						v_disp_val=0;
						
						if(comm_mode<3)
						{
							if(!flag_error_check)
							{
								flag_send=1;
								if(comm_mode==1)
								{
									uart_tran.cmd=cmd_read;
									uart_tran.reg_addr=P0200;
									uart_tran.data_amount=1;
									UART_Transition(uart_tran,&uart_dispatch);
								}
								flag_error_check=1;
							}
						}
						
						if((!flag_error7)&&(!flag_error_val))
						{
							if(flag_erreb)
							{
								flag_error_val=11;	 // 转速未到达
								flag_erreb=0;
								err_detail_get(4);
							}
						}
						if(comm_mode==3)
						{
							flag_reset=1;
							switch (vfd_model)
							{
								case VFD_B:
								case VFD_MS300:
									Serial_sent(6,0x2002,0x01);//E.F.ON
									break;
								default:
									break;
							}
						}
						
						flag_save_rec=1;
					}
					else
					{
						// ====== 摇床门开暂停时的逻辑 ======
						// 电机转速降为 0，只把显示值清零，保持 run_state = 2
						v_disp_val = 0; 
					}
				}
			}
		}
	}
	else
	{
		if(comm_mode==3)
		{
			if(flag_reset)
			{
				stop_cnt++;
				if(stop_cnt%2==0)
				{
					switch (vfd_model)
					{
						case VFD_B:
							Serial_sent(6,0x2002,0x02);//reset
							flag_reset=0;
							stop_cnt=0;
							break;
						case VFD_MS300:
							Serial_sent(6,0x2002,0x02);//reset
							if(stop_cnt==4)
							{
								flag_reset=0;
								stop_cnt=0;
							}
							break;
						default:
							break;
					}
				}
			}
		}
	}
}

//故障状态：黄灯闪烁
//待机状态：绿灯亮
//运行状态：红灯亮。每次只有一个灯亮
void LED_ctrl(void)
{
	static uint8_t flag_led_flash=0;
	
	if(flag_error_val || rec_error_val)
	{
		flag_led_flash=!flag_led_flash;
		
		l_yellow(flag_led_flash);
		l_green(0);
		l_red(0);
	}
	else if(run_state==0)
	{
		flag_led_flash=0;
		l_yellow(0);
		l_green(1);
		l_red(0);
	}
	else
	{
		flag_led_flash=0;
		l_yellow(0);
		l_green(0);
		l_red(1);
	}
}

//type: 0：记录普通故障详情，2：记录转速未到达标志置位时状态详情，
//3：记录驱动报警详情，4：记录转速未到达报错时故障详情
void err_detail_get(uint8_t type)
{
	if(type==3)//更新驱动记录
	{
		err_record.drive_data_en=drive_data_en;
		err_record.drive_data=read_record;
		if(drive_data_en)
		{
			err_record.Current=read_record.Current;
			err_record.Voltage=read_record.Voltage;
			err_record.drive_version=read_record.rec_ver;
		}
		
		if(err_record.err_val==11)
			err_rec_temp=err_record;
		
		if(flag_error_val)
			ZDP_Transition(cmd_special,ZA7,1);
	}
	else
	{
		err_record.RTC_Year=sysTime.year;
		err_record.RTC_Mon=sysTime.month;
		err_record.RTC_Mday=sysTime.day;
		err_record.RTC_Hour=sysTime.hour;
		err_record.RTC_Min=sysTime.minute;
		if(type==2)
			err_record.err_val=11;
		else
			err_record.err_val=flag_error_val;

		err_record.v_set_val=v_set_val;
		err_record.speed_ref=speed_ref;
		err_record.acc_time=acc_time;
		err_record.dec_time=dec_time;
		err_record.comm_mode=comm_mode;
		
		if(run_state==1)//运行
		{
			if(stable_state==1)
				err_record.run_stage=Stage_acc;
			else if(stable_state==2)
				err_record.run_stage=Stage_dec;
			else
				err_record.run_stage=Stage_steady;
		}
		else if(run_state==2)//停机
			err_record.run_stage=Stage_stop;
		else//待机
			err_record.run_stage=Stage_standby;

		err_record.v_measure=v_measure;
		
		err_record.Current=current;
		err_record.Voltage=Voltage;
		err_record.drive_version=drive_version;
		
		err_record.drive_data_en=drive_data_en;
		err_record.drive_data=read_record;
		
		if((comm_mode==1)&&drive_data_en&&((type==0)||(type==2)))
		{
			flag_drive_record=1;
			flag_drive_updata=0;
			
			uart_tran.cmd=cmd_read;
			uart_tran.reg_addr=P0300;
			uart_tran.data_amount=26;
			UART_Transition(uart_tran,&uart_dispatch);
		}
		else
		{
			err_record.drive_data_en=0;
			flag_drive_record=0;
			
			if(type==2)
				err_rec_temp=err_record;
			else if(type==4)
				err_record=err_rec_temp;
			
			if(flag_error_val)
				ZDP_Transition(cmd_special,ZA7,1);
		}
	}
}

