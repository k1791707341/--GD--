#include "do_key.h"
#include "system_define.h"
#include "ZDP1460.h"
#include "main_para.h"
#include "param_init.h"
#include "temp_ctrl.h"
#include "temp_control.h"

#include "temp_shaker.h"
uint8_t flag_motor_paused = 0; // 1: 门开电机暂停 0: 正常运行或彻底停机

uint8_t get_btn_val(void)
{
//	if(!key_sp)
//		return KEY_SP;
//	else if(!key_open)
//		return KEY_OPEN;
//	else if(!key_st)
//		return KEY_ST;
//	else if(!key_p1)
//		return KEY_P1;
//	else if(!key_p2)
//		return KEY_P2;
//	else if(!key_p3)
//		return KEY_P3;
//	else if(!key_p4)
//		return KEY_P4;
//	else if(!key_p5)
//		return KEY_P5;
//	else
		return 0;
}

void do_btn(void)
{
	static uint8_t flag_key_press=0;
	static uint8_t k_delay=10;
	static uint8_t btn_buf=0;
	uint8_t btn_num;

	btn_num=get_btn_val();
	
	if(btn_num)
	{
		if(btn_num==btn_buf)
		{
			k_delay--;
			if(!k_delay)
			{
				k_delay=10;
				
				if(btn_num==KEY_ST)
				{
					if(!flag_key_press)
					{
						flag_key_press=1;
						
					}
				}
				else if(btn_num==KEY_SP)
				{
					if(!flag_key_press)
					{
						flag_key_press=1;
					
					}
				}
				else if(btn_num==KEY_OPEN)
				{
					if(!flag_key_press)
					{
						flag_key_press=1;
						
					}
				}
			}
		}
		else
		{
			btn_buf=btn_num;
			k_delay=10;
		}
	}
	else
	{
		flag_key_press=0;
		
		btn_buf=btn_num;
		k_delay=10;
	}
}

void start(void)
{
	flag_error_val=0;
	rec_error_val=0;
	flag_motor_paused = 0;
	
	if(lid_check && !flag_error_door)
		flag_error_val=3;//门盖未盖
	else if(flag_balance)
		flag_error_val=1;//不平衡
	else if(flag_move)
		flag_error_val=24;//传动故障
	else if(flag_fc)
		flag_error_val=25;//变频器保护
	else if(cool_sel>1 && flag_temp_error)
		flag_error_val=10;	//测温故障
	else if(!flag_send)
	{
		degree_id=0;
		flag_r_degree=0;
		flag_hall_check=0;
		degree_already=0;
		
		flag_rot_adjust=0;
		if(flag_rot_adj_C && flag_rot_apart && flag_rot_apart<3 && v_set_val)
			flag_rot_adjust=1;
		
		if(v_set_val<0)
			v_sent_val=0;
		else
			v_sent_val=v_set_val;
		if(flag_rot_adjust && v_set_val>600)
			v_sent_val=600;

		v_hope_val=v_set_val;
		
		if(v_set_max>=8000)
			flag_H_L=1;
		else
			flag_H_L=0;
		
		if(HL_switch_sel==1)
		{
			ctrl_H_L(flag_H_L);
		}
		flag_speed_free=0;
		
		if(comm_mode==3)
		{
			uart_bit.sent_unit=1; 
			uart_bit.sent_acc=1; 
			uart_bit.sent_dec=1; 
			uart_bit.sent_max_v=1;
			uart_bit.sent_free=1;
			if(v_set_val)
			{
				uart_bit.sent_v=1;
				uart_bit.sent_start=1;
			}
		}
		else
		{
			if(v_set_val)
			{
				flag_send=1;
			if(comm_mode==1)
			{
				uart_tran.cmd=cmd_w_datas;
				uart_tran.reg_addr=P0000;
				uart_tran.data_amount=4;
				UART_Transition(uart_tran,&uart_dispatch);
				
				uart_tran.cmd=cmd_w_datas;
				uart_tran.reg_addr=P0100;
				if(HL_switch_sel==2)
					uart_tran.data_amount=4;
				else
					uart_tran.data_amount=3;
				UART_Transition(uart_tran,&uart_dispatch);

				/* 正反转：启动时下发一次方向到驱动板 */
				uart_tran.cmd=cmd_write;
				uart_tran.reg_addr=P0004;
				uart_tran.data_amount=1;
				UART_Transition(uart_tran,&uart_dispatch);
			}

			}
		}
		
		flag_start=1;
		
		flag_error_check=0;
		clamp_cnt=0;
		
		drive_data_en=0;
		flag_err_stop=0;
		
		if (cool_sel == 4) {
				Shaker_Temp_Start();
		} else {
				temp_ctrl(1,temp_set_val,diff_high,diff_low,temp_measure);
				temp_control(0,temp_measure,temp_set_val,diff_high,diff_low);
		}
		ctrl_L_green(1);
	}
}

void stop(void)
{
	flag_motor_paused = 0;
	uart_bit.sent_start=0;
	if((comm_mode==3)&&(flag_error_val!=8))//变频器
	{
		uart_bit.sent_stop=1;
	}
	
	if(dec_set_val)
	{
		key_brk(0);
	}
	key_en(1);
	
	if(run_state==1)
		run_state=2;
	
	stable_state=2;
	flag_start=0;
	
	//停机执行
	flag_rot_adjust=0;
	flag_r_degree=0;
	flag_hall_check=0;
	degree_id=0;
	
	flag_PID_run=0;
	
	flag_HL_switch=0;
	HL_switch_cnt=0;
	flag_reserve_cool=0;
	
	if(flag_error_val)
		flag_err_stop=1;
	if (cool_sel == 4) {
        Shaker_Temp_Stop();
	}
	ctrl_L_green(0);
}
/* 只停电机，不停温控：门盖暂停用 */
void stop_motor_only(void)
{
	flag_motor_paused = 1;
    uart_bit.sent_start = 0;
    if((comm_mode==3)&&(flag_error_val!=8))
    {
        uart_bit.sent_stop=1;
    }
    
    if(dec_set_val)
    {
        key_brk(0);
    }
    key_en(1);
    
    if(run_state==1)
        run_state=2;
    
    stable_state=2;
    flag_start=0;
    
    /* 电机侧清理 */
    flag_rot_adjust=0;
    flag_r_degree=0;
    flag_hall_check=0;
    degree_id=0;
    flag_HL_switch=0;
    HL_switch_cnt=0;
    
    /* 关键：不清 flag_PID_run、flag_reserve_cool，不调 Shaker_Temp_Stop() */
    
    ctrl_L_green(0);
}

/* 只启电机，不停温控：门盖恢复用 */
void start_motor_only(void)
{
    /* 不做 flag_error_val=0（不覆盖已有错误） */
    flag_motor_paused = 0;
    if(v_set_val<0)
        v_sent_val=0;
    else
        v_sent_val=v_set_val;
    v_hope_val=v_set_val;
    
    if(v_set_max>=8000)
        flag_H_L=1;
    else
        flag_H_L=0;
    
    if(HL_switch_sel==1)
    {
        ctrl_H_L(flag_H_L);
    }
    flag_speed_free=0;
    
    if(comm_mode==3)
    {
        uart_bit.sent_start=1;
    }
    else
    {
        flag_send=1;
        if(comm_mode==1)
        {
            uart_tran.cmd=cmd_w_datas;
            uart_tran.reg_addr=P0000;
            uart_tran.data_amount=4;
            UART_Transition(uart_tran,&uart_dispatch);

            /* 正反转：门盖恢复启动时也下发一次方向到驱动板 */
            uart_tran.cmd=cmd_write;
            uart_tran.reg_addr=P0004;
            uart_tran.data_amount=1;
            UART_Transition(uart_tran,&uart_dispatch);
        }
    }
    
    flag_start=1;
    flag_error_check=0;
    clamp_cnt=0;
    
    /* 关键：不调 Shaker_Temp_Start()，不重置 PID/斜坡/压缩机状态 */
    
    ctrl_L_green(1);
}
