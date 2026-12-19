#include "uart.h"
#include "main_para.h"
#include "CRC_Check.h"
#include "do_key.h"
#include "ZDP1460.h"

extern void err_detail_get(uint8_t type);
extern void Delay_ms(uint16_t time);

uint8_t tx_buf[14];
uint8_t rx_buf[8];
uint8_t flag_stat_receiver,rx_time_cnt,rx_cnt,flag_stat_send;
uint8_t tx_cnt,tx_times;
UART2_BIT uart_bit;

uint32_t vmax_tx_val;
uint16_t vm_sent_val;

unsigned char TxBuffer[MAX_TX_BYTE_NUM];//发送数组
unsigned char RxBuffer[MAX_RX_BYTE_NUM];//接收数组

const SET_VALUE setvalues[]=
{
//reg_addr wr_right *value                  min_val max_val 
{P0000,  w_r, &v_sent_ratio_val},	//设定转速
{P0001,  w_r, &acc_time_sent},	//升速时间
{P0002,  w_r, &dec_time_sent},	//降速时间
{P0003, w_r, &speed_ratio_ref},	//升降速档参考转速
{P0004, w_r, &motor_cw, 0, 1},	//正反转：0正转，1反转


{P0100,  w_r, &Kp_spd},	//KP
{P0101,  w_r, &Ki_spd},	//KI
{P0102,  w_r, &star_pwm},	//启动PWM
{P0103,  w_r, &flag_H_L},	//高低速状态

{P0200,  w_r, &Errors},	//故障
{P0201,  w_r, &current},	//电流
{P0202,  w_r, &Voltage},	//电压
{P0203,  w_r, &drive_version},//驱动版本号

{P0300, w_r, &drv_record_ID},	//故障记录ID
{P0301, r_o, &drv_record_num},	//故障记录总数
{P0302, r_o, &read_record.err_val},	//故障记录
{P0303, r_o, &read_record.MotorSpeed},	//故障记录
{P0304, r_o, &read_record.ActualSpeed},	//故障记录
{P0305, r_o, &read_record.run_state},	//故障记录
{P0306, r_o, &read_record.Voltage},	//故障记录
{P0307, r_o, &read_record.Current},	//故障记录
{P0308, r_o, &read_record.Ia.Half[0]},	//故障记录
{P0309, r_o, &read_record.Ia.Half[1]},	//故障记录
{P030A, r_o, &read_record.Ib.Half[0]},	//故障记录
{P030B, r_o, &read_record.Ib.Half[1]},	//故障记录
{P030C, r_o, &read_record.Ic.Half[0]},	//故障记录
{P030D, r_o, &read_record.Ic.Half[1]},	//故障记录
{P030E, r_o, &read_record.Iq.Half[0]},	//故障记录
{P030F, r_o, &read_record.Iq.Half[1]},	//故障记录
{P0310, r_o, &read_record.PWM_val},	//故障记录
{P0311, r_o, &read_record.IGBT_temp},	//故障记录
{P0312, r_o, &read_record.Hall_val},	//故障记录
{P0313, r_o, &read_record.Anglae},	//故障记录
{P0314, r_o, &read_record.motor_cable},	//故障记录
{P0315, r_o, &read_record.set_speed},	//故障记录
{P0316, r_o, &read_record.speed_ref},	//故障记录
{P0317, r_o, &read_record.acc_time},	//故障记录
{P0318, r_o, &read_record.dec_time},	//故障记录
{P0319, r_o, &read_record.rec_ver},	//故障记录

{0xFFFF}
};

void USART0_INIT(uint32_t stblen)
{
    /* enable GPIO clock */
	rcu_periph_clock_enable(RCU_GPIOA);

    /* enable USART clock */
	rcu_periph_clock_enable(RCU_USART0);

    /* connect port to USARTx_Tx */
	gpio_init(GPIOA, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);

    /* connect port to USARTx_Rx */
	gpio_init(GPIOA, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_10);

    /* USART configure */
	usart_deinit(USART0);
	
	usart_baudrate_set(USART0, 9600);
	usart_parity_config(USART0,USART_PM_NONE);//无校验
	usart_word_length_set(USART0, USART_WL_8BIT);//8位数据
	usart_stop_bit_set(USART0, stblen);//2位停止位
	usart_hardware_flow_rts_config(USART0, USART_RTS_DISABLE);
  usart_hardware_flow_cts_config(USART0, USART_CTS_DISABLE);
	usart_receive_config(USART0, USART_RECEIVE_ENABLE);
	usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);
	usart_enable(USART0);
	
	/* clear the USART2 data register */
  usart_data_receive(USART0);
	
	/* enable USART0 receive interrupt */
	usart_interrupt_enable(USART0, USART_INT_RBNE);
	
	nvic_irq_enable(USART0_IRQn, 2, 1);
}

void USART0_IRQHandler(void)
{
	uint8_t data_buff;
	if(RESET != usart_interrupt_flag_get(USART0, USART_INT_FLAG_RBNE))
	{
		/* read one byte from the receive data register */
		data_buff = (uint8_t)usart_data_receive(USART0);
		usart_interrupt_flag_clear(USART0, USART_INT_FLAG_RBNE);
		if(comm_mode==3 && interface_sel==1)//变频器
		{
			rx_buf[rx_cnt] = data_buff;
			flag_stat_receiver=1;
			rx_time_cnt=10;   
			rx_cnt++;//一帧8个字节
			if(rx_cnt>=8)	
			{
				rx_cnt=0;
				flag_stat_send=0;
			}
		}
	}
}

void USART0SendByte(uint8_t ch )
{
	usart_data_transmit(USART0, ch);
  while(RESET == usart_flag_get(USART0, USART_FLAG_TBE));
}

void USART0Send(uint8_t *BufferPtr, uint32_t Length )
{
	while ( Length != 0 )
  {
		USART0SendByte(*BufferPtr);
	  BufferPtr++;
	  Length--;
	}
}

void UART4_INIT(uint32_t stblen)
{
    /* enable GPIO clock */
	rcu_periph_clock_enable(RCU_GPIOC);
	rcu_periph_clock_enable(RCU_GPIOD);

    /* enable USART clock */
	rcu_periph_clock_enable(RCU_UART4);

    /* connect port to USARTx_Tx */
	gpio_init(GPIOC, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_12);

    /* connect port to USARTx_Rx */
	gpio_init(GPIOD, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_2);

    /* USART configure */
	usart_deinit(UART4);
	
	usart_baudrate_set(UART4, 9600);//303ZE
	usart_parity_config(UART4,USART_PM_NONE);//无校验
	usart_word_length_set(UART4, USART_WL_8BIT);//8位数据
	usart_stop_bit_set(UART4, stblen);//2位停止位
	usart_hardware_flow_rts_config(UART4, USART_RTS_DISABLE);
  usart_hardware_flow_cts_config(UART4, USART_CTS_DISABLE);
	usart_receive_config(UART4, USART_RECEIVE_ENABLE);
	usart_transmit_config(UART4, USART_TRANSMIT_ENABLE);
	usart_enable(UART4);
	
	usart_data_receive(UART4);
	usart_interrupt_enable(UART4, USART_INT_RBNE);
	nvic_irq_enable(UART4_IRQn, 2, 1);
}

void UART4_IRQHandler(void)
{
	uint8_t data_buff;
	
	if(RESET != usart_interrupt_flag_get(UART4, USART_INT_FLAG_RBNE))
	{
		/* read one byte from the receive data register */
		data_buff = (uint8_t)usart_data_receive(UART4);
		usart_interrupt_flag_clear(UART4, USART_INT_FLAG_RBNE);
		if(comm_mode==3 && interface_sel!=1)//变频器
		{
			rx_buf[rx_cnt] = data_buff;
			flag_stat_receiver=1;
			rx_time_cnt=10;   
			rx_cnt++;//一帧8个字节
			if(rx_cnt>=8)	
			{
				rx_cnt=0;
				flag_stat_send=0;
			}
		}
	}
}

void UART4SendByte(uint8_t ch )
{
	usart_data_transmit(UART4, ch);
  while(RESET == usart_flag_get(UART4, USART_FLAG_TBE));
}

void UART4Send(uint8_t *BufferPtr, uint32_t Length )
{
	EN_485(1);
	while ( Length != 0 )
  {
		UART4SendByte(*BufferPtr);
	  BufferPtr++;
	  Length--;
	}
	RS485_tx_finish=1;
}

void Serial_sent(uint8_t cmd,uint16_t addr,uint16_t data)
{  //tx_buf2[0] :变频器地址  [1] 功能号cmd; [2] LEN;[3] addr; [4][5] data;
	unsigned int crc_data;
	
	tx_buf[0]=1;
	tx_buf[1]=cmd;
	tx_buf[2]=(addr>>8);
	tx_buf[3]=addr;
	
	tx_buf[4]=(data>>8);
	tx_buf[5]=data;	

	crc_data=CRC16_Check(tx_buf,6);
	tx_buf[6]= crc_data;
	tx_buf[7]=(crc_data>>8);

	if(interface_sel==0)
		UART4Send(tx_buf,8);
	else
		USART0Send(tx_buf,8);
	
	tx_cnt=0;
	tx_times=0;
	flag_stat_send=1;
	rx_cnt=0;//........................  
}

void UART2_Manage(void)
{
	static uint8_t key_sents=0;
	uint16_t vmax_sent_val=0;
	
	if(flag_stat_receiver)
	{
		if(rx_time_cnt)
			rx_time_cnt--;
		if(!rx_time_cnt)
		{
			flag_stat_receiver=0;
			rx_cnt=0;
		}
	}
	if(flag_stat_send)
	{
		tx_cnt++;
		if(tx_cnt>50)
		{
			tx_cnt=0;
			tx_times++;
			if(tx_times<5)
			{
				if(interface_sel==0)
					UART4Send(tx_buf,8);
				else
					USART0Send(tx_buf,8);
			}
			else
			{
				tx_times=0;
				flag_stat_send=0;
				uart_bit.sent_v=0;
				uart_bit.sent_acc=0;
				uart_bit.sent_dec=0;
				uart_bit.sent_start=0;
				uart_bit.sent_stop=0;
				uart_bit.sent_max_v=0;
				uart_bit.sent_unit=0;
				uart_bit.sent_free=0;
				uart_bit.uart_error=1;
			}		
		}
	}
	else
	{
		if(uart_bit.sent_v || uart_bit.sent_acc || uart_bit.sent_dec || uart_bit.sent_start || uart_bit.sent_stop || uart_bit.sent_max_v||uart_bit.sent_free)
		{
			key_sents++;
			
			if(key_sents>=12)
			{
				key_sents=0;
					
				if(uart_bit.sent_max_v)
				{
					uart_bit.sent_max_v=0;
					vmax_sent_val=v_set_max+v_set_max/10;	
					switch (vfd_model)
          {
          	case VFD_B:
						case VFD_MS300:
							vmax_sent_val=(uint16_t)((uint32_t)vmax_sent_val*1667/gear_ratio*motor_poles/2);
							Serial_sent(6,0x0100,vmax_sent_val);//0.01HZ
          		break;
						case VFD_E550:
							vmax_sent_val=(uint16_t)((uint32_t)vmax_sent_val*1667/gear_ratio*motor_poles/2);
							Serial_sent(6,0xF004,vmax_sent_val/10);//0.1HZ
          		break;
						case HLP_C100:
							vmax_sent_val=(uint16_t)((uint32_t)vmax_sent_val*167/gear_ratio*motor_poles/2);	//1位小数		
							Serial_sent(6,0x0BD5,vmax_sent_val);//最高频率
							break;
          	default:
          		break;
          }	
				}
				else if(uart_bit.sent_unit)	   //B系列特有的
				{
					uart_bit.sent_unit=0;
					switch (vfd_model)
          {
          	case VFD_B:
							Serial_sent(6,0x0117,1);	  //时间单位
          		break;
						case VFD_MS300:
							Serial_sent(6,0x012D,1);	  //时间单位
          		break;
          	default:
          		break;
          }
				}
				else if(uart_bit.sent_free)
				{
					uart_bit.sent_free=0;
					switch (vfd_model)
          {
          	case VFD_B:
							if(dec_set_val==0)
								Serial_sent(6,0x0202,1);
							else
								Serial_sent(6,0x0202,0);
          		break;
						case VFD_MS300:
							if(dec_set_val==0 || flag_speed_free)
								Serial_sent(6,0x0016,1);
							else
								Serial_sent(6,0x0016,0);
          		break;
						case VFD_E550:
							if(dec_set_val==0)
								Serial_sent(6,0xF202,1);
							else
								Serial_sent(6,0xF202,0);
							break;
          	default:
          		break;
					}
				}
				else if(uart_bit.sent_stop)
				{
					uart_bit.sent_stop=0;
					switch (vfd_model)
          {
          	case VFD_B:
						case VFD_MS300:
							Serial_sent(6,0x2000,1);
          		break;
						case VFD_E550:
							Serial_sent(6,0x1001,3);
          		break;
						case HLP_C100:
							if(dec_set_val==0)
								Serial_sent(6,0xC738,0x0006); //自由停机
							else
								Serial_sent(6,0xC738,0x0005); //停止
							break;
          	default:
          		break;
          }
				}
				else if(uart_bit.sent_v)
				{
						uart_bit.sent_v=0;
						switch (vfd_model)
						{
						case VFD_B:
						case VFD_MS300:
								Serial_sent(6,0x2001,(uint16_t)((uint32_t)v_sent_val*1667/gear_ratio*motor_poles/2));//0.01HZ
								break;
						case VFD_E550:
								Serial_sent(6,0x1002,(uint16_t)((uint32_t)v_sent_val*167/gear_ratio*motor_poles/2));//0.1HZ
								break;
						case HLP_C100:
								Serial_sent(6,0xC739,(uint16_t)((uint32_t)v_sent_val*1667/gear_ratio*motor_poles/2));//0.01HZ
								break;
						default:
								break;
						}
				}

				else if(uart_bit.sent_acc)
				{
					uart_bit.sent_acc=0;
					acc_time_sent=acc_time;
					switch (vfd_model)
          {
          	case VFD_B:
							if(acc_time_sent>3600)
								acc_time_sent=3600;
							Serial_sent(6,0x0109,acc_time_sent*10);	//升速时间			VFD_B
          		break;
						case VFD_MS300:
							if(acc_time_sent>6000)
								acc_time_sent=6000;
							Serial_sent(6,0x010C,acc_time_sent*10);	//升速时间			VFD_MS300
          		break;
						case VFD_E550:
							if(acc_time_sent>600)
								acc_time_sent=600;
							Serial_sent(6,0xf005,acc_time_sent*10);	//升速时间			VFD_E550
          		break;
						case HLP_C100:
							if(acc_time_sent>300)
								acc_time_sent=300;//最大300S
							Serial_sent(6,0x0D51,acc_time_sent*100);	//升速时间	
							break;
          	default:
          		break;
          }
				}
				else if(uart_bit.sent_dec)
				{
					uart_bit.sent_dec=0;
					dec_time_sent=dec_time;
					switch (vfd_model)
          {
          	case VFD_B:
							if(dec_time_sent>3600)
								dec_time_sent=3600;
							Serial_sent(6,0x010a,dec_time_sent*10);		 //降速时间  			VFD_B
          		break;
						case VFD_MS300:
							if(dec_time_sent>6000)
								dec_time_sent=6000;
							Serial_sent(6,0x010D,dec_time_sent*10);		 //降速时间  			VFD_MS300
          		break;
						case VFD_E550:
							if(dec_time_sent>600)
								dec_time_sent=600;
							Serial_sent(6,0xf006,dec_time_sent*10);		 //降速时间  			VFD_E550
          		break;
						case HLP_C100:
							if(dec_time_sent>300)
								dec_time_sent=300;//最大300S
							Serial_sent(6,0x0D5B,dec_time_sent*100);	//降速时间 	
							break;
          	default:
          		break;
          }
				}
				else if(uart_bit.sent_start)
				{
					uart_bit.sent_start=0;
					switch (vfd_model)
          {
          	case VFD_B:
						case VFD_MS300:
							Serial_sent(6,0x2000,2); 				//VFD_B
          		break;
						case VFD_E550:
							Serial_sent(6,0x1001,1); 				//VFD_E550
          		break;
						case HLP_C100:
							Serial_sent(6,0xC738,0x0001); 				//正转启动		
							break;
          	default:
          		break;
          }
				}
			}
		}
	}
}

void USART2_INIT(void)
{
    /* enable GPIO clock */
	rcu_periph_clock_enable(RCU_GPIOB);

    /* enable USART clock */
	rcu_periph_clock_enable(RCU_USART2);

    /* connect port to USARTx_Tx */
	gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_10);

    /* connect port to USARTx_Rx */
	gpio_init(GPIOB, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_11);

    /* USART configure */
	usart_deinit(USART2);
	
	usart_baudrate_set(USART2, 1200);
	usart_parity_config(USART2,USART_PM_NONE);//无校验
	usart_word_length_set(USART2, USART_WL_8BIT);//8位数据
	usart_stop_bit_set(USART2, USART_STB_1BIT);//1位停止位
	usart_hardware_flow_rts_config(USART2, USART_RTS_DISABLE);
  usart_hardware_flow_cts_config(USART2, USART_CTS_DISABLE);
	usart_receive_config(USART2, USART_RECEIVE_ENABLE);
	usart_transmit_config(USART2, USART_TRANSMIT_ENABLE);
	usart_enable(USART2);
	
	/* clear the USART2 data register */
  usart_data_receive(USART2);
	
	/* enable USART0 receive interrupt */
	usart_interrupt_enable(USART2, USART_INT_RBNE);
	
	nvic_irq_enable(USART2_IRQn, 1, 3);
}

void USART2_IRQHandler(void)
{
	uint8_t data_buff;
	
	if(RESET != usart_interrupt_flag_get(USART2, USART_INT_FLAG_RBNE))
	{
		/* read one byte from the receive data register */
		data_buff = (uint8_t)usart_data_receive(USART2);
		usart_interrupt_flag_clear(USART2, USART_INT_FLAG_RBNE);
		
		if(comm_mode<3)
		{
			uart_dispatch.flag_uart.flag_rx=1;
			uart_dispatch.rx_time_cnt=50; //**********间隔100ms未接收到数据则认为当前帧数据接收完成
			if (uart_dispatch.RxCounter < MAX_RX_BYTE_NUM)	//最多接收MAX_RX_BYTE_NUM个字节
			{
				uart_dispatch.data_rx[uart_dispatch.RxCounter] = data_buff;	
				uart_dispatch.RxCounter++;  
			}
		}
	}
}

void USART2SendByte(uint8_t ch )
{
	usart_data_transmit(USART2, ch);
  while(RESET == usart_flag_get(USART2, USART_FLAG_TBE));
}

void USART2Send(uint8_t *BufferPtr, uint32_t Length )
{
	while ( Length != 0 )
  {
		USART2SendByte(*BufferPtr);
	  BufferPtr++;
	  Length--;
	}
}

void UART_TX(unsigned char * data,unsigned char length)
{
	USART2SendByte(data[uart_dispatch.TxCounter]);
	uart_dispatch.TxCounter++; 
	if(uart_dispatch.TxCounter>=length)//发送
	{
		uart_dispatch.flag_uart.flag_tx=0;
	}
}

void dispatch_init(UART_DISPATCH *dispatch)
{
	dispatch->num_send=0;
	dispatch->num_push=0;
	dispatch->buzy_num=0;
	dispatch->delay_cnt=0;
	dispatch->tx_cnt=0;
	dispatch->rx_time_cnt=0;
	dispatch->tx_length=0;
	dispatch->RxCounter=0;
	dispatch->TxCounter=0;
	dispatch->flag_uart.flag_rx=0;
	dispatch->flag_uart.flag_tx=0;
	dispatch->flag_uart.flag_err=0;
	
	dispatch->machine_address=0x01;//**********
	dispatch->uart_array=setvalues;
	dispatch->data_rx=RxBuffer;
	dispatch->data_tx=TxBuffer;
}

void queue_release(UART_DISPATCH *dispatch)
{
	if(dispatch->uart_queue[dispatch->num_send].buzy)
	{
		dispatch->uart_queue[dispatch->num_send].buzy=0;//释放当前队列
		if(dispatch->buzy_num)
			dispatch->buzy_num--;//忙个数减1
		if(dispatch->buzy_num==0)
			flag_send=0;
		dispatch->num_send++;//当前发送队列号加1
		if(dispatch->num_send>=QUEUE_AMOUNT)
			dispatch->num_send=0;
		dispatch->tx_cnt=0;//重复发送次数清零
	}
}

static void param_reflash(void)
{
	if(flag_drive_updata)
	{
		flag_drive_updata=0;
		if(flag_drive_record)
		{
			flag_drive_record=0;
			err_detail_get(3);
		}
		else//将读取到的驱动故障发送到LG芯片
		{
			flag_res_ZA8=0;
			ZDP_Transition(cmd_special,ZA8,1);
		}
	}
}

void UART_proc(UART_DISPATCH *dispatch) //接收到数据后进行处理
{
	unsigned short int reg_address,date_amount;
	uint16_t reg_crc,temp;
	uint8_t cmd;
	uint8_t date_location,ix;
	uint8_t rx_error=1;
	
	if(dispatch->RxCounter<2)
	{
		dispatch->RxCounter=0;
		return;
	}
	
	if(comm_mode==1)
	{
		reg_crc=CRC16_Check(dispatch->data_rx,dispatch->RxCounter-2);
		temp=(unsigned short int)(dispatch->data_rx[dispatch->RxCounter-1])<<8 | dispatch->data_rx[dispatch->RxCounter-2];
		cmd=dispatch->uart_queue[dispatch->num_send].cmd;
		
		if((reg_crc==temp)&&(dispatch->data_rx[0]==dispatch->machine_address)&&(dispatch->machine_address!=0)&&(cmd==(dispatch->data_rx[1]&0x7F)))//校验通过
		{
			if((dispatch->data_rx[1]&0x80)==0)//驱动未报通信故障
			{
				reg_address=dispatch->uart_queue[dispatch->num_send].reg_addr;
				date_amount=dispatch->uart_queue[dispatch->num_send].data_amount;
				switch(cmd)
				{
					case cmd_read://读取数据
						date_location=2;
						while(date_amount--)
						{
							ix=0;
							while(dispatch->uart_array[ix].reg_addr!=0xFFFF)
							{
								if((dispatch->uart_array[ix].reg_addr)==reg_address)
								{
									temp=((unsigned short int)(dispatch->data_rx[date_location])<<8) | dispatch->data_rx[date_location+1];
									*dispatch->uart_array[ix].value=temp;
									
									if(reg_address==P0300)
										flag_drive_updata=1;
									
									reg_address++;
									date_location+=2;
									break;
								}
								ix++;
							}
						}
						rx_error=0;
						break;
					case cmd_write://写单笔数据
						temp=((unsigned short int)(dispatch->data_rx[2])<<8) | dispatch->data_rx[3];
						if((cmd==dispatch->data_rx[1])&&(reg_address==temp))//发送的寄存器地址，功能码和接收的寄存器地址、功能码一致
							rx_error=0;
						break;
					case cmd_w_datas://写多笔数据
						temp=((unsigned short int)(dispatch->data_rx[2])<<8) | dispatch->data_rx[3];
						reg_crc=((unsigned short int)(dispatch->data_rx[4])<<8) | dispatch->data_rx[5];
						if((cmd==dispatch->data_rx[1])&&(reg_address==temp)&&(date_amount==reg_crc))//发送的寄存器地址，功能码、数据个数和接收的寄存器地址、功能码、数据个数一致
							rx_error=0;
						break;
					default:
						break;
				}
				if(rx_error==0)//通信成功
				{
					queue_release(dispatch);
				}
			}
			else//驱动报错
			{
				reg_address=dispatch->uart_queue[dispatch->num_send].reg_addr;
				if(reg_address>=P0300)
				{
					drive_data_en=0;//驱动板不支持读驱动故障详情
					flag_drive_updata=1;
					queue_release(dispatch);//删除该条
				}
			}
		}
		param_reflash();
	}
	else	//if((comm_mode==0)||(comm_mode==2))//无刷变频回复检测一致
	{
		if(dispatch->data_rx[7]==(dispatch->data_rx[0]^dispatch->data_rx[1]^dispatch->data_rx[2]^dispatch->data_rx[3]^dispatch->data_rx[4]^dispatch->data_rx[5]^dispatch->data_rx[6]))
		{
			if((dispatch->data_rx[0]==dispatch->data_tx[0])&&(dispatch->data_rx[1]==dispatch->data_tx[1]))
			{
				flag_send=0;
				dispatch->tx_cnt=0;//重复发送次数清零
			}
		}
	}
	dispatch->RxCounter=0;
	
	if(flag_error_check==1||flag_error_check==2)//
	{
		uint8_t error_buff=flag_error_val;
		if(comm_mode==1)	
		{
			rx_error=Errors;
			Errors=0;
		}
		else
			rx_error=dispatch->data_rx[4];
	
		if(comm_mode==2)//变频板错误码
		{
			if(rx_error==1)
				flag_error_val=5;//刹车过压
			else if(rx_error==2)
				flag_error_val=19;//低压
			else if(rx_error==4)
				flag_error_val=6;//过流
			else if(rx_error==8)
				flag_error_val=9;//过压
			else if(flag_error7)
				flag_error_val=7;//无测速
		}
		else//无刷板错误码
		{
			if(rx_error==1)
				flag_error_val=4;//霍尔故障
			else if(rx_error==2)
				flag_error_val=6;//过流
			else if(rx_error==4)
				flag_error_val=9;//过压
			else if(rx_error==8)
				flag_error_val=5;//刹车过压
			else if(rx_error==10)
				flag_error_val=19;//低压
			else if((rx_error==5)||(rx_error==11))
				flag_error_val=17;//模块温度过高
			else if(rx_error==3)
				flag_error_val=26;//电机堵转
			else if(rx_error==6)
				flag_error_val=27;//电机超速
			else if(rx_error==9)
				flag_error_val=28;//动惯量识别错误
			else if(rx_error==20)
				flag_error_val=29;//制动电路故障
			else if(rx_error==21)
				flag_error_val=30;//电机温度过高
			else if(flag_error7)
				flag_error_val=7;//无测速
		}
					
		if(flag_error_val)
		{
			flag_error7=0;
			if(error_buff!=flag_error_val)
			{
				err_detail_get(0);//获取故障详情
			}
		}
		
		if(flag_error_check==2&&flag_error_val)
		{
			flag_error_check=3;
			stop();
		}
		else
			flag_error_check=0;
	}
}

uint8_t UART_Transition(UART_TRAN Uart_trans,UART_DISPATCH *dispatch)
{
	uint8_t ix;
	for(ix=0;ix<QUEUE_AMOUNT;ix++)
	{
		if(dispatch->uart_queue[ix].buzy==1)
		{
			if((Uart_trans.cmd==dispatch->uart_queue[ix].cmd)&&(Uart_trans.reg_addr==dispatch->uart_queue[ix].reg_addr)&&(Uart_trans.data_amount==dispatch->uart_queue[ix].data_amount))
			{
				return 1;
			}
		}
	}
	if(dispatch->uart_queue[dispatch->num_push].buzy==0)
	{
		dispatch->buzy_num++;//忙个数加1
		dispatch->uart_queue[dispatch->num_push].buzy=1;//占用入栈队列
		dispatch->uart_queue[dispatch->num_push].cmd=Uart_trans.cmd;
		dispatch->uart_queue[dispatch->num_push].reg_addr=Uart_trans.reg_addr;
		dispatch->uart_queue[dispatch->num_push].data_amount=Uart_trans.data_amount;
		
		dispatch->num_push++;
		if(dispatch->num_push>=QUEUE_AMOUNT)
			dispatch->num_push=0;
			
		dispatch->tx_cnt=0;
			
		return 1;
	}
	else
		return 0;
}

void UART_Transmit(UART_DISPATCH *dispatch)
{
	uint8_t cmd,tx_num=0;
	uint8_t ix;
	//uint8_t jx;
	uint16_t reg_crc,temp;
	uint16_t date_address,date_amount;
	uint8_t ksp_val,ksi_val;
	uint16_t acc_sent,dec_sent;
	
	if(comm_mode<=1)
		v_sent_ratio_val=(uint16_t)((uint32_t)v_sent_val*1000/gear_ratio*motor_poles/4);
	else 
		v_sent_ratio_val=(uint16_t)((uint32_t)v_sent_val*1000/gear_ratio*motor_poles/2);
	speed_ratio_ref=(uint16_t)((uint32_t)speed_ref*1000/gear_ratio*motor_poles/4);
	
	if(v_sent_ratio_val>25000)
		v_sent_ratio_val=25000;
	else if(v_sent_ratio_val<20)
	{
			if(cool_sel==4)
					v_sent_ratio_val=80;   /* 摇床驱动板最低80rpm*/
			else
					v_sent_ratio_val=20;
	} 
	
	if(speed_ratio_ref>25000)
		speed_ratio_ref=25000;
	
	if(comm_mode==1)
	{
		acc_time_sent=acc_time;
		dec_time_sent=dec_time;
		if(acc_time_sent>3000)
			acc_time_sent=3000;
		if(dec_time_sent>3000)
			dec_time_sent=3000;
		
		cmd=dispatch->uart_queue[dispatch->num_send].cmd;
		date_address=dispatch->uart_queue[dispatch->num_send].reg_addr;
		date_amount=dispatch->uart_queue[dispatch->num_send].data_amount;
		
		dispatch->data_tx[tx_num++]=0xFF;		
		dispatch->data_tx[tx_num++]=dispatch->machine_address;//通讯地址
		dispatch->data_tx[tx_num++]=cmd;//功能码
		dispatch->data_tx[tx_num++]=(uint8_t)(date_address>>8);
		dispatch->data_tx[tx_num++]=date_address;//起始寄存器地址
		
		switch(cmd)
		{
			case cmd_read://读取数据
				dispatch->data_tx[tx_num++]=(uint8_t)(date_amount>>8);
				dispatch->data_tx[tx_num++]=(uint8_t)date_amount;//数据笔数
				break;
			case cmd_write://写单笔数据
				ix=0;
				while(dispatch->uart_array[ix].reg_addr!=0xFFFF)
				{
					if(((dispatch->uart_array[ix].reg_addr)==date_address)&&(dispatch->uart_array[ix].wr_right==w_r))
					{
						dispatch->data_tx[tx_num++]=(uint8_t)((*dispatch->uart_array[ix].value)>>8);
						dispatch->data_tx[tx_num++]=(uint8_t)(*dispatch->uart_array[ix].value);
						break;
					}
					ix++;
				}
				break;
			case cmd_w_datas://写多笔数据
				dispatch->data_tx[tx_num++]=(uint8_t)(date_amount>>8);
				dispatch->data_tx[tx_num++]=(uint8_t)date_amount;//数据笔数
				while(date_amount--)
				{
					ix=0;
					while(dispatch->uart_array[ix].reg_addr!=0xFFFF)
					{
						if(((dispatch->uart_array[ix].reg_addr)==date_address)&&(dispatch->uart_array[ix].wr_right==w_r))
						{
							date_address++;
							dispatch->data_tx[tx_num++]=(uint8_t)((*dispatch->uart_array[ix].value)>>8);
							dispatch->data_tx[tx_num++]=(uint8_t)(*dispatch->uart_array[ix].value);
							break;
						}
						ix++;
					}
				}
				break;
			default:
				break;
		}
		reg_crc=CRC16_Check(dispatch->data_tx,tx_num);
		temp=reg_crc;
		dispatch->data_tx[tx_num++]=(uint8_t)temp;
		dispatch->data_tx[tx_num++]=(uint8_t)(reg_crc>>8);
		
		if(dispatch->machine_address==0)//广播信息，无需回复
		{
			queue_release(dispatch);
		}
	}
	else if(comm_mode==0)
	{
		ksp_val=ksp;
		ksi_val=ksi+(ksi*acc_set_val)/10;
		
		dispatch->data_tx[tx_num++]=v_sent_ratio_val/256;
		dispatch->data_tx[tx_num++]=v_sent_ratio_val%256;

		dispatch->data_tx[tx_num++]=ksp_val;
		dispatch->data_tx[tx_num++]=ksi_val;

		dispatch->data_tx[tx_num++]=((acc_set_val<<4)&0xf0)|(dec_set_val&0x0f);
		dispatch->data_tx[tx_num++]=0xaa;
		dispatch->data_tx[tx_num++]=0x55;
		dispatch->data_tx[tx_num++]=dispatch->data_tx[0]^dispatch->data_tx[1]^dispatch->data_tx[2]^dispatch->data_tx[3]^dispatch->data_tx[4]^0xaa^0x55;
	}
	else if(comm_mode==2)
	{
		acc_sent=speed_ratio_ref/(acc_time);
		dec_sent=speed_ratio_ref/(dec_time);

		if(acc_sent<1)
			acc_sent=1;
		if(dec_sent<1)
			dec_sent=1;
		if(dec_set_val==0 || flag_speed_free)
			dec_sent=30;
		else if(dec_sent==30)
			dec_sent=32;
		
		dispatch->data_tx[tx_num++]=(v_sent_ratio_val/6)/256;
		dispatch->data_tx[tx_num++]=(v_sent_ratio_val/6)%256;
		
		dispatch->data_tx[tx_num++]=acc_sent/256;
		dispatch->data_tx[tx_num++]=acc_sent%256;
		dispatch->data_tx[tx_num++]=dec_sent/256;
		dispatch->data_tx[tx_num++]=dec_sent%256;
		
		dispatch->data_tx[tx_num++]=freq_rata/256;
		dispatch->data_tx[tx_num++]=freq_rata%256;
		
		dispatch->data_tx[tx_num++]=(((brk_time)<<4)&0xf0)|((brk_pwm)&0x0f);
		dispatch->data_tx[tx_num++]=start_freq;
		dispatch->data_tx[tx_num++]=start_volt;
		dispatch->data_tx[tx_num++]=0xaa;
		dispatch->data_tx[tx_num++]=0x55;
		dispatch->data_tx[tx_num++]=dispatch->data_tx[0]^dispatch->data_tx[1]^dispatch->data_tx[2]^\
																dispatch->data_tx[3]^dispatch->data_tx[4]^dispatch->data_tx[5]^\
																dispatch->data_tx[6]^dispatch->data_tx[7]^dispatch->data_tx[8]^\
																dispatch->data_tx[9]^dispatch->data_tx[10]^0xaa^0x55;
	}
	dispatch->tx_length=tx_num;
		
	dispatch->TxCounter=0;
	dispatch->flag_uart.flag_tx=1;
	dispatch->tx_cnt++; 
}

void UART_Manage(UART_DISPATCH *dispatch)
{
	if(dispatch->flag_uart.flag_rx)//串口接收标志
	{
		if(dispatch->rx_time_cnt)
			dispatch->rx_time_cnt--;
		else	//串口接收数据完成
		{
			dispatch->flag_uart.flag_rx=0;
			UART_proc(dispatch);
		}
		dispatch->delay_cnt=0;
	}
	if(dispatch->flag_uart.flag_tx)//串口发送标志
	{
		UART_TX(dispatch->data_tx,dispatch->tx_length);
		dispatch->delay_cnt=0;
	}
	if(dispatch->delay_cnt<220)
		dispatch->delay_cnt++; 
	if(dispatch->delay_cnt>=100)//**********两次数据发送之间间隔200ms
	{
		if(dispatch->tx_cnt>5)//**********重复发送次数大于5次,报警
		{
			dispatch->flag_uart.flag_err=1;
			dispatch->tx_cnt=0;
			flag_send=0;
			queue_release(dispatch);
		}
		if(comm_mode==1)
		{
			if(dispatch->uart_queue[dispatch->num_send].buzy==1)
			{
				UART_Transmit(dispatch);
			}
		}
		else
		{
			if(flag_send)
			{
				UART_Transmit(dispatch);
			}
		}
	}
}

/******************************************************************************
**                            End Of File
******************************************************************************/
