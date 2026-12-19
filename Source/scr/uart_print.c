#include "uart_print.h"
#include "main_para.h"
#include "param_init.h"
#include "CRC_Check.h"
#include "ZDP1460.h"
#include "do_key.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "temp_shaker.h"

extern ZDP_PARAM ZDP_param;
UART_PARAM uart_param;

unsigned char M_TxBuffer[200];//发送数组
unsigned char M_RxBuffer[200];//接收数组

uint16_t M_position;
uint16_t M_run_cmd,M_open_cmd;

uint16_t rx_M_cnt;

SET_VALUE setmvalues[]=
{
//reg_addr wr_right *value  min_val max_val 
{M0001, w_r, &uart_param.M_spd_s, 	20,     600},	
{M0002, w_r, &uart_param.M_hour_s,    0,     9999},	
{M0003, w_r, &uart_param.M_min_s,    0,    99},	
{M0004, w_r, &uart_param.M_sec_s,     0,    59},	
{M0005, w_r, &uart_param.M_temp_s,    0,    0xFFFF},
{M0006, w_r, &uart_param.flag_light,    0, 1},
{M0007, w_r, &uart_param.flag_steril,   0,1},

{M0100, r_o, &uart_param.M_state_m,   },
{M0101, r_o, &uart_param.M_speed_m,   },
{M0102, r_o, &uart_param.M_temp_m,     },
{M0103, r_o, &uart_param.M_hour_run,    },
{M0104, r_o, &uart_param.M_min_run,  },
{M0105, r_o, &uart_param.M_sec_run,   },
{M0106, r_o, &uart_param.temp_rate,   },
{M0107, r_o, &uart_param.M_error,   	},
{M0108, r_o, &uart_param.M_lock_state,},
{M0109, r_o, &uart_param.M_temp_state,},

{M0200, r_o, 0,},
{M0201, r_o, 0,},
{M0202, r_o, 0,},
{M0203, r_o, 0,},
{M0204, r_o, 0,},

{M0300, r_o, &v_set_max,				},
{M0301, r_o, &temp_lower_limit,			},
{M0302, r_o, &temp_upper_limit, },


{M0800, w_r, &uart_param.M_run_cmd,   1,     8},


{ 0 },
};

void UART3_INIT(void)
{
    /* enable GPIO clock */
	rcu_periph_clock_enable(RCU_GPIOC);

    /* enable USART clock */
	rcu_periph_clock_enable(RCU_UART3);

    /* connect port to USARTx_Tx */
	gpio_init(GPIOC, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_10);

    /* connect port to USARTx_Rx */
	gpio_init(GPIOC, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_11);

    /* USART configure */
	usart_deinit(UART3);
	
	usart_baudrate_set(UART3, 9600);//303ZE
	usart_parity_config(UART3,USART_PM_NONE);//无校验
	usart_word_length_set(UART3, USART_WL_8BIT);//8位数据
	usart_stop_bit_set(UART3, USART_STB_1BIT);//1位停止位
	usart_hardware_flow_rts_config(UART3, USART_RTS_DISABLE);
  	usart_hardware_flow_cts_config(UART3, USART_CTS_DISABLE);
	usart_receive_config(UART3, USART_RECEIVE_ENABLE);
	usart_transmit_config(UART3, USART_TRANSMIT_ENABLE);
	usart_enable(UART3);
	
	usart_data_receive(UART3);
	usart_interrupt_enable(UART3, USART_INT_RBNE);
	nvic_irq_enable(UART3_IRQn, 2, 1);
}

void UART3_IRQHandler(void)
{
	uint8_t rec_data;
	
	if(RESET != usart_interrupt_flag_get(UART3, USART_INT_FLAG_RBNE))
	{
		/* read one byte from the receive data register */
		rec_data = (uint8_t)usart_data_receive(UART3);
		rx_M_cnt++;
		test_data1++;
		uart_M_dispatch.flag_uart.flag_rx=1;
		uart_M_dispatch.rx_time_cnt=5; //**********间隔10ms未接收到数据则认为当前帧数据接收完成
		if (uart_M_dispatch.RxCounter < 200)	//最多接收MAX_RX_BYTE_NUM个字节
		{
			uart_M_dispatch.data_rx[uart_M_dispatch.RxCounter] = rec_data;	
			uart_M_dispatch.RxCounter++;  
		}
	}
}

void UART3SendByte(uint8_t ch )
{
	usart_data_transmit(UART3, ch);
  while(RESET == usart_flag_get(UART3, USART_FLAG_TBE));
}

void UART3Send(uint8_t *BufferPtr, uint32_t Length )
{
	while ( Length != 0 )
  {
		UART3SendByte(*BufferPtr);
	  BufferPtr++;
	  Length--;
	}
}

void dispatch_m_init(UART_DISPATCH *dispatch)
{
	dispatch->rx_time_cnt=0;
	dispatch->tx_length=0;
	dispatch->RxCounter=0;
	dispatch->TxCounter=0;
	dispatch->flag_uart.flag_rx=0;
	dispatch->flag_uart.flag_tx=0;
	dispatch->machine_address=1;
	dispatch->uart_array=setmvalues;
	dispatch->data_rx=M_RxBuffer;
	dispatch->data_tx=M_TxBuffer;
}


static void state_reflash(void)//更新
{
	uart_param.M_spd_s=ZDP_v_set;
	uart_param.M_hour_s=h_set_val;
	uart_param.M_min_s=t_set_val;
	uart_param.M_sec_s=sec_set_val;
	uart_param.M_temp_s=ZDP_temp_set;
	uart_param.flag_light=flag_light;
	uart_param.flag_steril=flag_steril;
	
	uart_param.M_state_m = (uint16_t)(ZDP_param.ui_shaker_capsule_state & 0x00FF);//低八位
	
	uart_param.M_speed_m=M_v_disp;
	uart_param.M_temp_m=M_temp_disp;
	uart_param.M_hour_run=h_disp_val;
	uart_param.M_min_run=t_disp_val;
	uart_param.M_sec_run=sec_disp_val;
	uart_param.temp_rate=shaker_temp_rate_x10;

	uart_param.M_error = ZDP_param.ui_error_val;

	uart_param.M_lock_state=flag_error_door;
	
	uart_param.M_temp_state=0;
	/* ==================== M0109：冷热图标（高=冷/低=热）==================== */
    if (cool_sel == 4) {
        /* 高 8 位 = comp_out_state（GD 侧 Shaker_Comp_Control 维护） */
        /* 低 8 位 = valve_state   （GD 侧 Shaker_PWM_Task 维护） */
        uint16_t cool_bits = ((uint16_t)(comp_out_state & 0xFF)) << 8;
        uint16_t heat_bits =  (uint16_t)(valve_state    & 0xFF);
        uart_param.M_temp_state = cool_bits | heat_bits;
    } else {
        uart_param.M_temp_state = 0;
    }
    /* ================================================================== */

	M_run_cmd=0;
	uart_param.M_run_cmd=M_run_cmd;
}

static void param_reflash(void)//接收控制响应
{
	uint8_t flag_uart_para_adjust=0;
	//设定参数
	if(ZDP_v_set!=uart_param.M_spd_s)
	{
		ZDP_v_set=uart_param.M_spd_s;
		flag_uart_para_adjust=1;
	}
	if(h_set_val!=uart_param.M_hour_s || t_set_val!=uart_param.M_min_s || sec_set_val!=uart_param.M_sec_s)
	{
		h_set_val=uart_param.M_hour_s;
		t_set_val=uart_param.M_min_s;
		sec_set_val=uart_param.M_sec_s;
		
		h_disp_val=h_set_val;
		t_disp_val=t_set_val;
		sec_disp_val=sec_set_val;
		
		ZDP_param.h_set_val=h_set_val;
		ZDP_param.t_set_val=t_set_val;
		ZDP_param.sec_set_val=sec_set_val;
		
		flag_uart_para_adjust=1;
	}
	if(ZDP_temp_set!=uart_param.M_temp_s)
	{
		ZDP_temp_set=uart_param.M_temp_s;
		
		flag_uart_para_adjust=1;
	}
	if(flag_light!=uart_param.flag_light)
	{
		flag_light=uart_param.flag_light;
		ZDP_param.flag_light=uart_param.flag_light;
		if(flag_light) ctrl_light(1); 
		else           ctrl_light(0); 
		ZDP_Transition(cmd_w_datas,Z89,1);
	}
	
	if(flag_steril!=uart_param.flag_steril)
	{
		flag_steril=uart_param.flag_steril;
		ZDP_param.flag_steril=uart_param.flag_steril;
		if(flag_steril) ctrl_steril(1);
		else            ctrl_steril(0);
		ZDP_Transition(cmd_w_datas,Z8A,1);
	}
	
	//控制指令
	if(M_run_cmd!=uart_param.M_run_cmd)
	{
		M_run_cmd=uart_param.M_run_cmd;
		switch(M_run_cmd)
		{
			case 1:
				if((!run_state)&&(!flag_start))
				{
//					start();
//					if(flag_start)
					{
						uart_run_cmd=1;
						ZDP_Transition(cmd_write,Z75,1);
					}
				}
				break;
			case 2:
				if(run_state==1)
				{
					uart_run_cmd=2;
					ZDP_Transition(cmd_write,Z75,1);
					
				}
				stop();
				break;
			case 4:
				/* 无条件清硬件报警并通知 UI：即使本侧标志为 0，
				 * 也要发 Z8D=3 让 UI 关闭弹窗（等同按钮消警） */
				flag_error_val = 0;
				rec_error_val = 0;
				uart_run_cmd = 3;
				ZDP_Transition(cmd_write, Z75, 1);
				break;
			default:
				break;
		}
	}
	if(flag_uart_para_adjust && flag_zdp4600_init)//往屏发送设置参数
	{
		flag_uart_para_adjust=0;
		ZDP_Transition(cmd_w_datas,ZC0,5);
	}
}

void UART_M_proc(UART_DISPATCH *dispatch)
{
	unsigned short int date_address,date_amount;
	unsigned char tx_num=0;
	unsigned short int temp;
	unsigned char ix=0,tx=0;
	unsigned short int reg_crc;
	unsigned char cmd;
	unsigned char rx_error=0;
	unsigned char flag_addr_error=1;
	
	if(dispatch->RxCounter<5)
	{
		dispatch->RxCounter=0;
		return;
	}
	
	if((dispatch->data_rx[0]==dispatch->machine_address)||(dispatch->data_rx[0]==0))//通信地址为本机地址，或者为广播地址
	{
		dispatch->data_tx[tx_num++]=dispatch->data_rx[0];
		dispatch->data_tx[tx_num++]=dispatch->data_rx[1];
	
		reg_crc=CRC16_Check(dispatch->data_rx,dispatch->RxCounter-2);
		temp=((unsigned short int)(dispatch->data_rx[dispatch->RxCounter-1])<<8) | dispatch->data_rx[dispatch->RxCounter-2];
		if(reg_crc==temp)//CRC校验通过
		{
			cmd=dispatch->data_rx[1];
			switch(cmd)
			{
				case 0x03://读寄存器内容
					date_amount=((unsigned short int)(dispatch->data_rx[4])<<8) | dispatch->data_rx[5];//数据个数
					if((date_amount>20)||(date_amount==0))
						rx_error=4;//读取数据笔数超过范围或读取数据个数为0
					else
					{
						dispatch->data_tx[tx_num++]=date_amount*2;
						date_address=((unsigned short int)(dispatch->data_rx[2])<<8) | dispatch->data_rx[3];//起始寄存器地址
						while(date_amount--)
						{
							flag_addr_error=1;
							ix=0;
							while(dispatch->uart_array[ix].reg_addr)
							{
								if((dispatch->uart_array[ix].reg_addr)==date_address)
								{
									if(dispatch->uart_array[ix].reg_addr>=M0200 && dispatch->uart_array[ix].reg_addr<=M020F)
									{
										dispatch->data_tx[tx_num]=0;
										switch(dispatch->uart_array[ix].reg_addr)
										{											
											case M0200:
												strcat((char *)dispatch->data_tx,serial_number);
												strcat((char *)dispatch->data_tx,",");
												tx_num+=strlen(serial_number)+1;
												break;
											case M0201:
												strcat((char *)dispatch->data_tx,UI_version);
												strcat((char *)dispatch->data_tx,",");
												tx_num+=strlen(UI_version)+1;
												break;
											case M0202:
												strcat((char *)dispatch->data_tx,Ver_disp);
												strcat((char *)dispatch->data_tx,",");
												tx_num+=strlen(Ver_disp)+1;
												break;
											case M0203:
												strcat((char *)dispatch->data_tx,firm_version);
												strcat((char *)dispatch->data_tx,",");
												tx_num+=strlen(firm_version)+1;
												break;
											case M0204:
												strcat((char *)dispatch->data_tx,model_name);
												strcat((char *)dispatch->data_tx,",");
												tx_num+=strlen(model_name)+1;
												break;									
											default:
												break;
										}
									}
									else
									{
										dispatch->data_tx[tx_num++]=(unsigned char)((*dispatch->uart_array[ix].value)>>8);
										dispatch->data_tx[tx_num++]=(unsigned char)(*dispatch->uart_array[ix].value);
									}
									flag_addr_error=0;
									break;
								}
								ix++;
							}
							if(flag_addr_error==1)
							{
								rx_error=2;//寄存器地址超界
								break;
							}
							date_address++;
						}
						if(dispatch->uart_array[ix].reg_addr>=M0200 && dispatch->uart_array[ix].reg_addr<=M020F)
						{
							tx_num--;//去掉最后一个","
							dispatch->data_tx[2]=tx_num-3;
						}
					}
					break;
				case 0x06://写入1笔数据
					date_address=((unsigned short int)(dispatch->data_rx[2])<<8) | dispatch->data_rx[3];//寄存器地址
					flag_addr_error=1;
					ix=0;
					while(dispatch->uart_array[ix].reg_addr)
					{
						if((dispatch->uart_array[ix].reg_addr)==date_address)
						{
							flag_addr_error=0;
							break;
						}
						ix++;
					}
					if(flag_addr_error)
						rx_error=2;//寄存器地址超界
					else
					{
						if(dispatch->uart_array[ix].wr_right==r_o) //只读权限
							rx_error=4;//写只读权限寄存器
						else
						{
							temp=((unsigned short int)(dispatch->data_rx[4])<<8) | dispatch->data_rx[5];
							if((temp>dispatch->uart_array[ix].max_val)||(temp<dispatch->uart_array[ix].min_val))
								rx_error=3;//资料内容超界
							else
								*dispatch->uart_array[ix].value=temp;
							
							dispatch->data_tx[tx_num++]=dispatch->data_rx[2];
							dispatch->data_tx[tx_num++]=dispatch->data_rx[3];
							dispatch->data_tx[tx_num++]=dispatch->data_rx[4];
							dispatch->data_tx[tx_num++]=dispatch->data_rx[5];
						}
					}
					break;
				case 0x10://写入多笔资料到寄存器
					date_amount=((unsigned short int)(dispatch->data_rx[4])<<8) | dispatch->data_rx[5];//数据笔数
					if((date_amount>20)||(date_amount==0))
						rx_error=4;//写入数据笔数超过范围或数据笔数为0
					else if(date_amount*2 != dispatch->data_rx[6])
						rx_error=4;//数据量和数据字节对不上
					else
					{
						date_address=((unsigned short int)(dispatch->data_rx[2])<<8) | dispatch->data_rx[3];//起始寄存器地址
						tx=0;
						while(date_amount--)
						{
							flag_addr_error=1;
							ix=0;
							while(dispatch->uart_array[ix].reg_addr)
							{
								if((dispatch->uart_array[ix].reg_addr)==date_address)
								{
									flag_addr_error=0;
									break;
								}
								ix++;
							}
							
							if(flag_addr_error==1)
							{
								rx_error=2;//寄存器地址超界
								break;
							}
							else
							{
								if(dispatch->uart_array[ix].wr_right==r_o)//只读权限
								{
									rx_error=4;//写只读权限寄存器
									break;
								}
								else
								{
									temp=((unsigned short int)(dispatch->data_rx[7+tx])<<8) | dispatch->data_rx[8+tx];
									if((temp>dispatch->uart_array[ix].max_val)||(temp<dispatch->uart_array[ix].min_val))
									{
										rx_error=3;//资料内容超界
										break;
									}
									else
									{
										*dispatch->uart_array[ix].value=temp;
										date_address++;
										tx+=2;	
									}
								}
							}
						}
						dispatch->data_tx[tx_num++]=dispatch->data_rx[2];
						dispatch->data_tx[tx_num++]=dispatch->data_rx[3];
						dispatch->data_tx[tx_num++]=dispatch->data_rx[4];
						dispatch->data_tx[tx_num++]=dispatch->data_rx[5];
					}
					break;
				default:
					rx_error=1;//错误码1，功能码无法识别
					break;
			}
		}
		else
			rx_error=5;//校验错误
	
		if(rx_error)
		{
			tx_num=2;
			dispatch->data_tx[1]|=0x80;//第二个字节bit7为1，代表故障代码
			dispatch->data_tx[tx_num++]=rx_error;
			rx_error=0;
		}
		reg_crc=CRC16_Check(dispatch->data_tx,tx_num);
		temp=reg_crc;
	
		dispatch->data_tx[tx_num++]=(unsigned char)temp;
		dispatch->data_tx[tx_num++]=(unsigned char)(reg_crc>>8);

		dispatch->TxCounter=0; 
		if(dispatch->data_rx[0]!=0)//非广播信号，需要回送
			dispatch->flag_uart.flag_tx=1;
	}
	
	dispatch->tx_length=tx_num;
	dispatch->RxCounter=0;
	
	param_reflash();
}

void UART_M_Manage(UART_DISPATCH *dispatch)
{
	state_reflash();
	
	if(dispatch->flag_uart.flag_rx)//串口接收标志
	{
		if(dispatch->rx_time_cnt)
			dispatch->rx_time_cnt--;
		else	//串口接收数据完成标志
		{
			dispatch->flag_uart.flag_rx=0;
			UART_M_proc(dispatch);
		}
	}
	if(dispatch->flag_uart.flag_tx)//串口发送标志
	{
		UART3Send(dispatch->data_tx,dispatch->tx_length);
		dispatch->flag_uart.flag_tx=0;
	}
}


// 重定向 printf ---------------------------------------------------- 
int fputc(int ch, FILE *f)
{
//    usart_data_transmit(UART3, (uint8_t)ch);
//    while (usart_flag_get(UART3, USART_FLAG_TBE) == RESET); // 等待发送区空
    return ch;
}

// 重定向 scanf / getchar ------------------------------------------ 
int fgetc(FILE *f)
{
    while (usart_flag_get(UART3, USART_FLAG_RBNE) == RESET); // 等待收到数据
    return (int)usart_data_receive(UART3);
}


/******************************************************************************
**                            End Of File
******************************************************************************/
