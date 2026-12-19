#include "GD_CAN0.h"
#include "CRC_Check.h"
#include "ZDP1460.h"
#include "do_key.h"
#include "main_para.h"	
#include <string.h>

#define CAN_QUEUE_AMOUNT		10

uint8_t CANRecPT100Buff[8];//CAN接收缓冲区
uint8_t flag_canPT100_rx=0;
uint8_t PT100_comm_err_cnt=0;

uint8_t rfid_comm_err_cnt=0;

uint8_t CANSendBuff[8];//CAN发送缓冲区
uint8_t CANRecBuff[8];//CAN接收缓冲区
uint8_t can0_rx_len=0,flag_can0_rx=0;
uint8_t flag_can_tx=0,can_tx_length=0;
uint8_t can_addr=0;
uint8_t can_delay_cnt=0;

UART_QUEUE CAN_queue[CAN_QUEUE_AMOUNT];//队列

static uint8_t rfid_state=0;//

CAN_PARAM can_param;

const CAN_VALUE can_values[]=
{
//reg_addr types *value byte_num 
{P01, U_ASCII,0,  4 },
{P02, U_ASCII,0,  4 },
{P03, U_ASCII,0,  4 },
{P04, U_ASCII,0,  4 },
{P05, U_ASCII,0,  4 },

{P09, U_ASCII,0,  4 },
{P0A, U_ASCII,0,  4 },
{P0B, U_ASCII,0,  4 },
{P0C, U_ASCII,0,  4 },
{P0D, U_ASCII,0,  4 },

{P12, U_ASCII,0,  4 },
{P13, U_ASCII,0,  2 },
{P14, U_ASCII,0,  4 },
{P15, U_ASCII,0,  2 },

{P16, U_VALUE,&can_param.ic_state,   	2},
{P17, U_VALUE,&can_param.run_state,  	2},
{P18, U_VALUE,&can_param.detect_state, 2},

{P1F, U_VALUE,&imbalance_version,    	2},

{P20, U_VALUE, &can_param.balance_state,2},
{P21, U_VALUE, &can_param.v_measure,    2},
{P22, U_VALUE, 0,  4},
{P23, U_VALUE, 0,  4},
{P24, U_VALUE, 0,  4},
{P25, U_VALUE, 0,  4},
{P26, U_VALUE, 0,  4},
{P27, U_VALUE, 0,  4},
{P28, U_VALUE, 0,  4},
{P29, U_VALUE, 0,  4},
{P2A, U_VALUE, 0,  4},

{ 0 }
};

//CAN0 RX0中断服务函数
void CAN0_RX0_IRQHandler(void)
{
	uint8_t i;
	can_receive_message_struct receive_message;
	
	can_message_receive(CAN0,CAN_FIFO0,&receive_message);
	can0_rx_len=receive_message.rx_dlen;
	if(receive_message.rx_sfid==SlaveCanID && receive_message.rx_data[0]==SlaveCanID && can0_rx_len>2)//处理总线上ID为0xB1的从机发送的信息
	{
		for(i=0;i<can0_rx_len;i++)
		{
			CANRecBuff[i]=receive_message.rx_data[i];	
		}
		flag_can0_rx=1;
	}
	else if(receive_message.rx_sfid==SlavePT100ID && receive_message.rx_data[0]==SlavePT100ID && can0_rx_len==8)//处理总线上ID为0xB1的从机发送的信息
	{
		for(i=0;i<can0_rx_len;i++)
		{
			CANRecPT100Buff[i]=receive_message.rx_data[i];	
		}
		flag_canPT100_rx=1;
	}
}

void CAN0_config(void)
{
	can_parameter_struct can_parameter;
	can_filter_parameter_struct can_filter;
	
	rcu_periph_clock_disable(RCU_USBFS);
	
	rcu_periph_clock_enable(RCU_CAN0);
//	rcu_periph_clock_enable(RCU_CAN1);
	rcu_periph_clock_enable(RCU_GPIOA);
	
	/* configure CAN0 GPIO */
	gpio_init(GPIOA,GPIO_MODE_IPU, GPIO_OSPEED_50MHZ,GPIO_PIN_11);
	gpio_init(GPIOA,GPIO_MODE_AF_PP,GPIO_OSPEED_50MHZ,GPIO_PIN_12);
	
	can_struct_para_init(CAN_INIT_STRUCT, &can_parameter);
  can_struct_para_init(CAN_INIT_STRUCT, &can_filter);
	
		/* initialize CAN register */
	can_deinit(CAN0);
	
	/* initialize CAN parameters */
	can_parameter.time_triggered = DISABLE;
	can_parameter.auto_bus_off_recovery = ENABLE;
	can_parameter.auto_wake_up = DISABLE;
	can_parameter.auto_retrans = DISABLE;
	can_parameter.rec_fifo_overwrite = DISABLE;
	can_parameter.trans_fifo_order = DISABLE;
	can_parameter.working_mode = CAN_NORMAL_MODE;
	can_parameter.resync_jump_width = CAN_BT_SJW_1TQ;
	can_parameter.time_segment_1 = CAN_BT_BS1_5TQ;
	can_parameter.time_segment_2 = CAN_BT_BS2_4TQ;
    
    /* 1MBps */
#if CAN_BAUDRATE == 1000
    can_parameter.prescaler = 6;
    /* 500KBps */
#elif CAN_BAUDRATE == 500
    can_parameter.prescaler = 12;
    /* 250KBps */
#elif CAN_BAUDRATE == 250
    can_parameter.prescaler = 24;
    /* 125KBps */
#elif CAN_BAUDRATE == 125
    can_parameter.prescaler = 48;
    /* 100KBps */
#elif  CAN_BAUDRATE == 100
    can_parameter.prescaler = 60;
    /* 50KBps */
#elif  CAN_BAUDRATE == 50
    can_parameter.prescaler = 120;
    /* 20KBps */
#elif  CAN_BAUDRATE == 20
    can_parameter.prescaler = 300;
#else
    #error "please select list can baudrate in private defines in main.c "
#endif  
	/* initialize CAN */
	can_init(CAN0, &can_parameter);
	
	/* initialize filter */ 
	can_filter.filter_number=0;
	can_filter.filter_mode = CAN_FILTERMODE_MASK;
	can_filter.filter_bits = CAN_FILTERBITS_32BIT;
	can_filter.filter_list_high = 0x0000;
	can_filter.filter_list_low = 0x0000;
	can_filter.filter_mask_high = 0x0000;
	can_filter.filter_mask_low = 0x0000;
	can_filter.filter_fifo_number = CAN_FIFO0;
	can_filter.filter_enable = ENABLE;
	
	can_filter_init(&can_filter);
	
	 /* enable can receive FIFO0 not empty interrupt */
	can_interrupt_enable(CAN0, CAN_INT_RFNE0);

	/* configure CAN0 NVIC */
	nvic_irq_enable(CAN0_RX0_IRQn,0,3);
}

/*---------------------------------------------------------------------------
参数说明: msg--发送数据缓冲区首地址,id--发送的ID
返 回 值: 0--无数据接收   其他--失败
函数功能：CAN发送数据
----------------------------------------------------------------------------*/ 	
uint8_t Can_Send_Msg(uint8_t *msg,uint8_t Length)
{	
	uint8_t mbox;
	uint16_t i=0;

	if(Length>8)//一次最多发8个字节
		Length=8;
	
	can_trasnmit_message_struct transmit_message;
	transmit_message.tx_sfid=MasterCanID;	// 标准标识符 
	transmit_message.tx_efid=0x12;			// 设置扩展标示符 
	transmit_message.tx_ft=CAN_FT_DATA; 	// 标准帧
	transmit_message.tx_ff=CAN_FF_STANDARD;		// 数据帧
	transmit_message.tx_dlen=Length;				// 要发送的数据长度

	for(i=0;i<Length;i++)
	{
		transmit_message.tx_data[i]=msg[i];		
	}	   
	mbox=can_message_transmit(CAN0, &transmit_message);  
//	i=0; 
//	while((can_transmit_states(CAN0,mbox)==CAN_TRANSMIT_OK)&&(i<0xFFFF))
//		i++;	//等待发送结束
//	if(i>=0xFFFF)
//		return 1;
	return 0;	 
}

void CAN0_RecEndDeal(void)
{
	uint8_t cmd,address,crc;
	uint8_t ix=0,date_location;
	static uint8_t read_ic_error=0;
	
	rfid_state=0;
	can_param.ic_state=rfid_state;
	
	if(flag_can0_rx)
	{
		flag_can0_rx=0;
		
		cmd=CANRecBuff[1];
		date_location=3;
		
		crc=CRC8_Check(CANRecBuff,can0_rx_len-1);
		if(crc==CANRecBuff[can0_rx_len-1])//校验通过
		{
			flag_rfid_comm_err=0;
			rfid_comm_err_cnt=0;
			
			switch(cmd)
			{
				case cmd_read:
					while(can_values[ix].reg_addr)
					{
						if(can_values[ix].reg_addr==can_addr)
						{
							flag_can_tx=0;//发送标志清零
							
							if(can_values[ix].types==U_VALUE)
							{
								*can_values[ix].value=((uint16_t)(CANRecBuff[date_location])<<8) | CANRecBuff[date_location+1];
							}
							else //U_ASCII
							{
								if(can_addr==P01 || can_addr==P02 || can_addr==P03 || can_addr==P04 || can_addr==P05)
								{
									memcpy(&IC_read_data.Byte[(can_addr-P01)<<2],&CANRecBuff[date_location],4);
									
									if(read_cnt==0)
										memcpy(&read_id_Byte[(can_addr-P01)*5],&CANRecBuff[2],5);
									else
										memcpy(&read_id_Byte1[(can_addr-P01)*5],&CANRecBuff[2],5);
									
									if(can_addr==P05)
										read_cnt++;
									
									if(can_addr==P05 && read_cnt==2)
									{
										if(memcmp(read_id_Byte,read_id_Byte1,25)!=0)//两次读取的数据不同
										{
											read_cnt=1;
											memcpy(read_id_Byte,read_id_Byte1,25);
										}
										else//连续两次读取的数据相同
										{
											read_ic_error=0;
											if(read_id_Byte[0]==0xff || read_id_Byte[5]==0xff || read_id_Byte[10]==0xff || read_id_Byte[15]==0xff || read_id_Byte[20]==0xff)//IC读卡失败
												read_ic_error=1;
											
											if(read_ic_error==0)
											{
												if(CANRecBuff[2]==0xfe)//空白卡
													flag_idle_card=1;
												else
													flag_idle_card=0;
												flag_read_ID_ok=1;//IC读卡成功
											}
											else
												flag_read_ID_ok=3;//IC读卡失败
										}
									}
								}
							}
							break;
						}
						ix++;
					}
					break;
				case cmd_write:
					address=CANRecBuff[2];
					if(address==can_addr)//发送的寄存器地址和接收的寄存器地址一致
						flag_can_tx=0;//发送标志清零
					while(can_values[ix].reg_addr)
					{
						if(can_values[ix].reg_addr==address)
						{
							if(can_values[ix].types==U_VALUE)
							{
								switch(address)
								{
									case P20:
										can_param.balance_state=CANRecBuff[4];//
										if(flag_e_imbalance&&(run_state==1)&&(can_param.balance_state)&&(v_measure<10000))
										{
											flag_error_val=33+can_param.balance_state%5;//不平衡,E34:振幅高，E35:振频高
											stop();
										}
										break;
									case P24:memcpy(amplitude_factor.Byte,&CANRecBuff[date_location],4);break;
									case P25:memcpy(frequency_factor.Byte,&CANRecBuff[date_location],4);break;
									case P26:memcpy(acceleration_radial.Byte,&CANRecBuff[date_location],4);break;
									case P27:memcpy(acceleration_axial.Byte,&CANRecBuff[date_location],4);break;
									case P28:memcpy(angle_X.Byte,&CANRecBuff[date_location],4);break;
									case P29:memcpy(angle_Y.Byte,&CANRecBuff[date_location],4);break;
									case P2A:memcpy(angle_Z.Byte,&CANRecBuff[date_location],4);break;
									default:break;
								}
							}
							break;
						}
						ix++;
					}
					break;
				default:
					break;
			}
		}
		
		if(rfid_state!=can_param.ic_state)
		{
			rfid_state=can_param.ic_state;
			
			if(rfid_state==1)//写入ID成功
				rfid_cmd=2;
			else// if(rfid_state==2)
				rfid_cmd=3;
			
			if(flag_rfid_replay)
			{
				flag_rfid_replay=0;
				ZDP_Transition(cmd_write,Z88,1);
			}
			
			flag_write_id=0;
			flag_verify_key=0;
			flag_card_action=0;
		}
		detect_state=can_param.detect_state;
	}
	if(temp_method==1)
	{
		if(flag_canPT100_rx)
		{
			flag_canPT100_rx=0;
			
			date_location=1;
			crc=CRC8_Check(CANRecPT100Buff,7);
			if(crc==CANRecPT100Buff[7])//校验通过
			{
				PT100_comm_err_cnt=0;
				temp_measure= ((uint16_t)(CANRecPT100Buff[date_location]) << 8) | CANRecPT100Buff[date_location + 1];
				if(temp_measure==-20000)
				{
					flag_temp_error=1;
					temp_measure=-270;
				}
				else
				{
					flag_temp_error=0;
					temp_measure=temp_measure/10+temp_devi;
				}
			}
		}
	}
}

void CAN0_PROC(void)//10ms调用1次
{
	static uint8_t detect_buff=0;
	static uint16_t second_delay=0,second_cnt=0,check_cnt=0;
	static uint8_t tx_delay=0,tx_times=0;
	uint8_t ix=0;
		
	second_delay++;
	if(second_delay>=50)//0.5S
	{
		second_delay=0;
		second_cnt++;
		
		if(flag_e_imbalance)
		{
			rfid_comm_err_cnt++;
			if(rfid_comm_err_cnt>6)//连续3S未接收到CAN帧
			{
				rfid_comm_err_cnt=0;
				flag_rfid_comm_err=1;
			}
		}
		
		if(temp_method==1)
		{
			PT100_comm_err_cnt++;
			if(PT100_comm_err_cnt>=6)//连续3S未接收到温度帧
			{
				PT100_comm_err_cnt=0;
				flag_temp_error=1;
				temp_measure=-300;
			}
		}
	}
	
	CAN0_RecEndDeal();
	
	if(flag_can_tx)
	{
		tx_delay++;
		if(tx_delay>=5)//50ms重发一次
		{
			tx_delay=0;
			tx_times++;
			if(tx_times<5)
			{
				Can_Send_Msg(CANSendBuff,can_tx_length);
				can_delay_cnt=0;
			}
			else
			{
				flag_can_tx=0;
				tx_times=0;
				
				if(flag_rot_apart==3 || flag_e_imbalance)
				{
					flag_rfid_comm_err=1;
					flag_card_action=0;
					flag_write_id=0;
					flag_read_id=0;
					flag_sent_key=0;
					flag_verify_key=0;
					detect_state=0;
					flag_read_ID_ok=0;
					flag_read_id_buff=0;
					
					for(ix=0;ix<CAN_QUEUE_AMOUNT;ix++)
					{
						CAN_queue[ix].buzy=0;
					}
					
					rfid_cmd=3;
					if(flag_rfid_replay)
					{
						flag_rfid_replay=0;
						ZDP_Transition(cmd_write,Z88,1);
					}
				}
			}
		}
	}
	else
	{
		tx_times=0;
		tx_delay=0;
		
		if(flag_card_enable && flag_rot_apart==3)
		{
			if(run_state==0)
			{
				if(flag_card_action)
				{
					if(flag_verify_key)
					{
						switch(flag_verify_key)
						{
							case 1:
								CAN_Transition(cmd_write,P12);//发送新密钥
								CAN_Transition(cmd_write,P13);
								second_cnt=0;
								second_delay=0;
								flag_verify_key=2;
								check_cnt=0;
								break;
							case 2:
								if(second_cnt>1)
								{
									second_cnt=0;
									
									if(check_cnt<3)
										CAN_Transition(cmd_read,P16);
									else
									{
										flag_verify_key=0;
										flag_card_action=0;
										
										rfid_cmd=3;
										if(flag_rfid_replay)
										{
											flag_rfid_replay=0;
											ZDP_Transition(cmd_write,Z88,1);
										}
									}
									check_cnt++;
								}
								break;
							default:
								break;
						}
					}
					else if(flag_write_id)
					{
						switch(flag_write_id)
						{
							case 1:
								CAN_Transition(cmd_write,P09);//发送新ID
								CAN_Transition(cmd_write,P0A);
								CAN_Transition(cmd_write,P0B);
								CAN_Transition(cmd_write,P0C);
								CAN_Transition(cmd_write,P0D);
								second_cnt=0;
								second_delay=0;
								flag_write_id=2;
								check_cnt=0;
								break;
							case 2:
								if(second_cnt>1)
								{
									second_cnt=0;
									
									if(check_cnt<3)
										CAN_Transition(cmd_read,P16);
									else
									{
										flag_write_id=0;
										flag_card_action=0;
										
										rfid_cmd=3;
										if(flag_rfid_replay)
										{
											flag_rfid_replay=0;
											ZDP_Transition(cmd_write,Z88,1);
										}
									}
									check_cnt++;
								}
								break;
							default:
								break;
						}
					}
					else if(flag_sent_key)
					{
						switch(flag_sent_key)
						{
							case 1:
								CAN_Transition(cmd_write,P14);//发送密钥
								CAN_Transition(cmd_write,P15);
								second_cnt=0;
								second_delay=0;
								if(detect_state)
								{
									flag_sent_key=2;
									flag_read_id_buff=0x02;
									flag_read_ID_ok=0x02;
								}
								else
								{
									flag_sent_key=0;
									flag_card_action=0;
								}
								break;
							case 2:
								flag_read_id=1;
								flag_sent_key=0;
								second_cnt=0;
								read_cnt=0;
								break;
							default:
								break;
						}
					}
					else if(flag_read_id)
					{
						switch(flag_read_id)
						{
							case 1:
								if(second_cnt>1)
								{
									CAN_Transition(cmd_read,P01);//读取ID
									CAN_Transition(cmd_read,P02);
									CAN_Transition(cmd_read,P03);
									CAN_Transition(cmd_read,P04);
									CAN_Transition(cmd_read,P05);
									second_cnt=0;
								}
								if(flag_read_ID_ok!=0x02 || detect_state!=1)
									flag_read_id=2;
								break;
							case 2:
								if(second_cnt)
								{
									second_cnt=0;
									second_delay=0;
									flag_read_id=0;
									flag_card_action=0;
								}
								break;
							default:
								break;
						}
					}
				}
				else
				{
					flag_write_id=0;
					flag_read_id=0;
					flag_verify_key=0;
					flag_sent_key=0;
					
					if(second_cnt>1)
					{
						CAN_Transition(cmd_read,P18);//检测IC卡片
						second_cnt=0;
					}
					
					if(detect_buff != detect_state)
					{
						detect_buff=detect_state;
						
						if(detect_state==1)//检测到IC卡后等待1S读卡信息
						{
							second_cnt=0;
							second_delay=0;
							flag_card_action=1;
							flag_sent_key=2;
							
							flag_read_id_buff=0x02;
							flag_read_ID_ok=0x02;
						}
						else
						{
							if(detect_state==2)
								flag_rfid_comm_err=2;
//								flag_error_val=32;//与ZSN芯片通信故障
							flag_read_ID_ok=0;
						}
					}
					
					if(flag_read_id_buff!=flag_read_ID_ok)
					{
						flag_read_id_buff=flag_read_ID_ok;
						ZDP_Transition(cmd_special,ZA4,1);
						
						if(flag_rfid_replay)
						{
							flag_rfid_replay=0;
							if(flag_read_ID_ok==1)
								rfid_cmd=0x02;
							else
								rfid_cmd=0x03;
							ZDP_Transition(cmd_write,Z88,1);
						}
					}
				}
			}
		}
		else
		{
			detect_state=0;
			rfid_state=0;
			detect_buff=0;
			flag_card_action=0;
		}
	}
	
	can_param.run_state=run_state;
	can_param.v_measure=v_disp_val;
	
	if(can_delay_cnt<200)
		can_delay_cnt++; 
	
	if(can_delay_cnt>=4 && !flag_can_tx)//40ms发送1帧数据
	{
		CAN_Transmit();
	}
}

void CAN_Transition(uint8_t cmd,uint8_t addr)
{
	uint8_t ix=0;
	
	for(ix=0;ix<CAN_QUEUE_AMOUNT;ix++)
	{
		if(CAN_queue[ix].buzy==0)
		{
			CAN_queue[ix].buzy=1;
			CAN_queue[ix].cmd=cmd;
			CAN_queue[ix].reg_addr=addr;
			break;
		}
	}
}

void CAN_Transmit(void)
{
	uint8_t ix,i;
	uint8_t tx_num=0;
	uint8_t reg_crc;
	uint8_t cmd,addr;
	
	for(i=0;i<CAN_QUEUE_AMOUNT;i++)
	{
		if(CAN_queue[i].buzy)
		{
			CAN_queue[i].buzy=0;
			
			cmd=CAN_queue[i].cmd;
			addr=CAN_queue[i].reg_addr;
			
			can_addr=addr;
	
			CANSendBuff[tx_num++]=SlaveCanID;
			CANSendBuff[tx_num++]=cmd;
			CANSendBuff[tx_num++]=addr;
			switch(cmd)
			{
				case cmd_read://读取数据
					break;
				case cmd_write://写单笔数据
					ix=0;
					while(can_values[ix].reg_addr)
					{
						if((can_values[ix].reg_addr)==addr)
						{
							if(can_values[ix].types==U_VALUE)
							{
								if(addr==P22)
								{
									memcpy(&CANSendBuff[tx_num],threshold_amplitude.Byte,4);
									tx_num+=4;
								}
								else if(addr==P23)
								{
									memcpy(&CANSendBuff[tx_num],threshold_frequency.Byte,4);
									tx_num+=4;
								}
								else
								{
									CANSendBuff[tx_num++]=(uint8_t)((*can_values[ix].value)>>8);
									CANSendBuff[tx_num++]=(uint8_t)(*can_values[ix].value);
								}
							}
							else //U_ASCII
							{
								if(addr==P09 || addr==P0A || addr==P0B || addr==P0C || addr==P0D)
								{
									memcpy(&CANSendBuff[tx_num],&IC_data_write.Byte[(addr-P09)<<2],4);
									tx_num+=4;
								}
								else if(addr==P12)
								{
									memcpy(&CANSendBuff[tx_num],secret_new_key,4);
									tx_num+=4;
								}
								else if(addr==P13)
								{
									memcpy(&CANSendBuff[tx_num],&secret_new_key[4],2);
									tx_num+=2;
								}
								else if(addr==P14)
								{
									memcpy(&CANSendBuff[tx_num],secret_key,4);
									tx_num+=4;
								}
								else if(addr==P15)
								{
									memcpy(&CANSendBuff[tx_num],&secret_key[4],2);
									tx_num+=2;
								}
							}
							break;
						}
						ix++;
					}
					break;
				default:
					break;
			}
			reg_crc=CRC8_Check(CANSendBuff,tx_num);
			CANSendBuff[tx_num++]=reg_crc;
			
			Can_Send_Msg(CANSendBuff,tx_num);	
			
			flag_can_tx=1;
			can_tx_length=tx_num;
			can_delay_cnt=0;
			
			break;
		}
	}
}

