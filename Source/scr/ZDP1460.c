#include "ZDP1460.h"
#include "main_para.h"
#include "param_init.h"
#include "string.h"
#include "SD3078.h"
#include "do_key.h"
#include "lock.h"
#include "temp_ctrl.h"
#include "uart_print.h"
#include "temp_shaker.h"

#include <stdio.h>

extern void DRIVE_IO_INIT(void);
extern void lock_type_init(void);
extern Time_Def sysTime;
extern Time_Def time_init;

uint8_t flag_H_L_enable;

void UartTFTRecEndDeal(void);
static uint8_t UartTFTRecBuffLength=0;//串口接收数据长度
uint8_t UartTFTSendBuff[128];//串口发送缓冲区
uint8_t UartTFTRecBuff[128];//串口接收缓冲区

static uint8_t UartTFTRec5A_Flag;//串口数据接收到 5A 标志
static uint8_t UartTFTRecStart_Flag;//串口数据接收完整包头标志

static uint8_t UartTFTRecTimerOut; //串口接收超时计数器 (20mS)

uint16_t M_temp_seve_Kp,M_temp_seve_Ki,M_temp_seve_N;
uint8_t cmd_action,open_action,selfturn_action,rfid_action;//运行指令


UART_QUEUE ZDP_queue[Z_QUEUE_AMOUNT];//队列
uint8_t ZDP_delay_cnt=0;

/* ===== 真 FIFO 环形队列 ===== */
static uint8_t  z_head = 0;      /* 入队写位置 */
static uint8_t  z_tail = 0;      /* 出队读位置 */
static uint8_t  z_cnt  = 0;      /* 当前待发帧数 */
static uint16_t z_drop = 0;      /* 丢帧计数（调试观察用） */

/* 发送节奏：帧间隔 N ms，必须 > 0，为 2 的整数倍，靠空闲切帧的接收端不能是 0 */
#define Z_TX_GAP_MS   (20)


ZDP_PARAM ZDP_param;

ZDP_VALUE ZDP_values[]={
//reg_addr  *value
{Z01, &ZDP_param.v_set_max},
{Z02, &ZDP_param.v_set_val},
{Z03, &ZDP_param.temp_set_val},
{Z04, &ZDP_param.gear_ratio},
{Z05, &ZDP_param.flag_ratio},
{Z06, &ZDP_param.motor_poles},
{Z07, &ZDP_param.motor_cw},//电机方向

{Z10, &ZDP_param.acc_set_val},
{Z11, &ZDP_param.dec_set_val},
{Z12, &ZDP_param.ksp},
{Z13, &ZDP_param.ksi},
{Z14, &ZDP_param.acc_time},
{Z15, &ZDP_param.dec_time},
{Z16, &ZDP_param.star_pwm},
{Z17, &ZDP_param.freq_rata},
{Z18, &ZDP_param.brk_pwm},
{Z19, &ZDP_param.brk_time},
{Z1A, &ZDP_param.start_freq},
{Z1B, &ZDP_param.start_volt},
{Z1C, &ZDP_param.free_speed},

{Z20, &ZDP_param.comm_mode},
{Z21, &ZDP_param.vfd_model},
{Z22, &ZDP_param.cool_sel},
{Z23, &ZDP_param.lid_check},
{Z24, &ZDP_param.lid_polar},
{Z25, &ZDP_param.lock_mode},
{Z26, &ZDP_param.open_time},
{Z27, &ZDP_param.flag_rot_apart},
{Z28, &ZDP_param.start_angle},
{Z29, &ZDP_param.angle_diff},
{Z2A, &ZDP_param.H_L_mode},
{Z2B, &ZDP_param.flag_e_imbalance},
{Z2C, &ZDP_param.push_time},
{Z2D, &ZDP_param.pull_time},

{Z30, &ZDP_param.signal_polar},
{Z31, &ZDP_param.diff_high},
{Z32, &ZDP_param.diff_low},
{Z33, &ZDP_param.heat_time},
{Z34, &ZDP_param.temp_devi},
{Z35, &ZDP_param.cool_mode},
{Z36, &ZDP_param.temp_ctrl_type},
{Z37, &ZDP_param.comp_pro_dalay},
{Z38, &ZDP_param.comp_open_dalay},
{Z39, &ZDP_param.comp_close_dalay},
{Z3A, &ZDP_param.comp_standby_dalay},
{Z3B, &ZDP_param.temp_seve_Kp},
{Z3C, &ZDP_param.temp_seve_Ki},
{Z3D, &ZDP_param.temp_seve_N},
{Z3E, &ZDP_param.flag_defrost},
{Z3F, &ZDP_param.comp_state_power_on},

{Z40, &ZDP_param.temp_method},
{Z41, &ZDP_param.interface_sel},
{Z42, &ZDP_param.Imbalance_cnt},
{Z43, &ZDP_param.comp_model_sel},

/* ===== 摇床温控参数（P44~P4B，8 个连续）===== */
{Z44, &ZDP_param.shaker_t1},
{Z45, &ZDP_param.shaker_t2},
{Z46, &ZDP_param.shaker_act_low},
{Z47, &ZDP_param.shaker_act_up},
{Z48, &ZDP_param.shaker_comp_enter},
{Z49, &ZDP_param.shaker_comp_hyst},
{Z4A, &ZDP_param.shaker_circle},
{Z4B, &ZDP_param.shaker_range_t},
/* ===== 摇床新增温控参数（P76~P77，2 个连续）===== */
{Z76, &ZDP_param.shaker_comp_keep},
{Z77, &ZDP_param.shaker_comp_adv},


/* ===== 摇床 PID 组 1~6（P50~P67，24 个连续）===== */
{Z50, &ZDP_param.shaker_pid[0][0]}, {Z51, &ZDP_param.shaker_pid[0][1]}, {Z52, &ZDP_param.shaker_pid[0][2]}, {Z53, &ZDP_param.shaker_pid[0][3]},
{Z54, &ZDP_param.shaker_pid[1][0]}, {Z55, &ZDP_param.shaker_pid[1][1]}, {Z56, &ZDP_param.shaker_pid[1][2]}, {Z57, &ZDP_param.shaker_pid[1][3]},
{Z58, &ZDP_param.shaker_pid[2][0]}, {Z59, &ZDP_param.shaker_pid[2][1]}, {Z5A, &ZDP_param.shaker_pid[2][2]}, {Z5B, &ZDP_param.shaker_pid[2][3]},
{Z5C, &ZDP_param.shaker_pid[3][0]}, {Z5D, &ZDP_param.shaker_pid[3][1]}, {Z5E, &ZDP_param.shaker_pid[3][2]}, {Z5F, &ZDP_param.shaker_pid[3][3]},
{Z60, &ZDP_param.shaker_pid[4][0]}, {Z61, &ZDP_param.shaker_pid[4][1]}, {Z62, &ZDP_param.shaker_pid[4][2]}, {Z63, &ZDP_param.shaker_pid[4][3]},
{Z64, &ZDP_param.shaker_pid[5][0]}, {Z65, &ZDP_param.shaker_pid[5][1]}, {Z66, &ZDP_param.shaker_pid[5][2]}, {Z67, &ZDP_param.shaker_pid[5][3]},

{Z75, &uart_run_cmd},

	
{Z7E, &ZDP_param.ui_shaker_capsule_state}, 
{Z7F, &ZDP_param.ui_error_val},
	
{Z80, &ZDP_param.cmd_action},
{Z81, &zdp_cmd_state},
{Z82, &ZDP_param.open_action},
{Z83, &open_state},
{Z84, &ZDP_param.selfturn_action},
{Z85, &selfturn_state},
{Z86, &upgrade_state},
{Z87, &frame_num},
{Z88, &rfid_cmd},



//新增:灭菌照明,温控斜率
{Z89, &ZDP_param.flag_light},
{Z8A, &ZDP_param.flag_steril},
{Z8B, &ZDP_param.temp_rate},
{Z8C, &ZDP_param.env_temp}, 

{Z90, &ZDP_param.error_value},
{Z91, &ZDP_param.spk_state},
{Z92, &ZDP_param.v_measure},
{Z93, &ZDP_param.degree_id},
{Z94, &ZDP_param.degree_r1},
{Z95, &ZDP_param.degree_r2},
{Z96, &ZDP_param.input_state},
{Z97, &ZDP_param.output_state},
{Z98, &drive_version},
{Z99, &imbalance_version},

{ZC0, &ZDP_v_set},
{ZC1, &ZDP_param.h_set_val},
{ZC2, &ZDP_param.t_set_val},
{ZC3, &ZDP_param.sec_set_val},
{ZC4, &ZDP_temp_set},



{0,0},
};

void USART1_INIT(void)
{
    /* enable GPIO clock */
	rcu_periph_clock_enable(RCU_GPIOA);

    /* enable USART clock */
	rcu_periph_clock_enable(RCU_USART1);

    /* connect port to USARTx_Tx */
	gpio_init(GPIOA, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_2);

    /* connect port to USARTx_Rx */
	gpio_init(GPIOA, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_3);
	
	gpio_init(GPIOA, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
	gpio_init(GPIOA, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_1);

    /* USART configure */
	usart_deinit(USART1);
	
	usart_baudrate_set(USART1, 115200U);
	usart_parity_config(USART1,USART_PM_NONE);//无校验
	usart_word_length_set(USART1, USART_WL_8BIT);//8 位数据
	usart_stop_bit_set(USART1, USART_STB_1BIT);//1位停止位
	usart_hardware_flow_rts_config(USART1, USART_RTS_ENABLE);
  usart_hardware_flow_cts_config(USART1, USART_CTS_ENABLE);
	usart_receive_config(USART1, USART_RECEIVE_ENABLE);
	usart_transmit_config(USART1, USART_TRANSMIT_ENABLE);
	usart_enable(USART1);
	
	/* clear the USART1 data register */
  usart_data_receive(USART1);
	/* enable USART0 receive interrupt */
	usart_interrupt_enable(USART1, USART_INT_RBNE);
	
	nvic_irq_enable(USART1_IRQn, 1, 2);
	/* enable USART0 receive interrupt */
	
}

void USART1_IRQHandler(void)
{
	uint8_t recvbyte;
	
	if(RESET != usart_interrupt_flag_get(USART1, USART_INT_FLAG_RBNE))
	{
		/* read one byte from the receive data register */
		recvbyte = (uint8_t)usart_data_receive(USART1);
		usart_interrupt_flag_clear(USART1, USART_INT_FLAG_RBNE);
		
		UartTFTRecTimerOut=10;  

	  if(UartTFTRecStart_Flag)//如果接收到完整包头标志
	  {
			UartTFTRecBuff[UartTFTRecBuffLength]=recvbyte;
			UartTFTRecBuffLength++;
			if(UartTFTRecBuffLength>=UartTFTRecBuff[0])//数据接收完毕
			{
				UartTFTRecStart_Flag=0;
				UartTFTRecBuffLength=0;
				UartTFTRecTimerOut=0;
				
				UartTFTRecEndDeal();
			}
			if(UartTFTRecBuffLength>=sizeof(UartTFTRecBuff))//如果串口接收数据数组溢出,则接收长度为0
				UartTFTRecBuffLength=0;
		}
	  else if(UartTFTRec5A_Flag)
	  {
			if(recvbyte==0x5A)//接收到 0x5A 标志
			{
				UartTFTRec5A_Flag=0;
				UartTFTRecStart_Flag=1;
				UartTFTRecBuffLength=0; 
			} 
	  } 
	  else if(recvbyte==0xA5)
	  {
			UartTFTRec5A_Flag=1;//接收0x5A包头标志
			UartTFTRecStart_Flag=0;
			UartTFTRecBuffLength=0;  
		}    
	}
}

void USART1SendByte(uint8_t ch )
{
	usart_data_transmit(USART1, ch);
  while(RESET == usart_flag_get(USART1, USART_FLAG_TBE));
}

void USART1Send(uint8_t *BufferPtr, uint32_t Length )
{
	while ( Length != 0 )
  {
		USART1SendByte(*BufferPtr);
	  BufferPtr++;
	  Length--;
	}
}


//FIFO 发送
void ZDP_Transition(uint8_t cmd, uint8_t addr, uint8_t amount)
{
    uint8_t i, idx = z_tail;

    /* 同一 cmd+addr 已在队列中，跳过；发送时读最新值，不丢数据 */
    for (i = 0; i < z_cnt; i++) {
        if ((ZDP_queue[idx].cmd == cmd) && (ZDP_queue[idx].reg_addr == addr))
            return;
        idx++;
        if (idx >= Z_QUEUE_AMOUNT) idx = 0; 
    }

    if (z_cnt >= Z_QUEUE_AMOUNT) {
        if (z_drop < 0xFFFF) z_drop++;
        return;
    }

    ZDP_queue[z_head].buzy        = 1;
    ZDP_queue[z_head].cmd         = cmd;
    ZDP_queue[z_head].reg_addr    = addr;
    ZDP_queue[z_head].data_amount = amount;
    z_head++;
    if (z_head >= Z_QUEUE_AMOUNT) z_head = 0;
    z_cnt++;
}




void ZDP_Transmit(void)//取帧发送
{
	uint8_t ix=0,jx=0;
	uint8_t cmd,addr,amount;
	uint16_t tx_num=0;

	/* ============ 取队首，无条件发送 ============ */
	if(z_cnt == 0) return;

	cmd    = ZDP_queue[z_tail].cmd;
	addr   = ZDP_queue[z_tail].reg_addr;
	amount = ZDP_queue[z_tail].data_amount;

	ZDP_queue[z_tail].buzy = 0;

	z_tail++;
	if(z_tail >= Z_QUEUE_AMOUNT) z_tail = 0;
	z_cnt--;
	/* ============================================ */

	UartTFTSendBuff[tx_num++]=0xA5;
	UartTFTSendBuff[tx_num++]=0x5A;
	UartTFTSendBuff[tx_num++]=0x00;//数据长度
	UartTFTSendBuff[tx_num++]=cmd;
	UartTFTSendBuff[tx_num++]=addr;
	switch(cmd)
	{
		case cmd_write:
			ix=0;
			while(ZDP_values[ix].reg_addr)
			{
				if(ZDP_values[ix].reg_addr==addr)
				{
					UartTFTSendBuff[tx_num++]=(uint8_t)((*ZDP_values[ix].value)>>8);
					UartTFTSendBuff[tx_num++]=(uint8_t)(*ZDP_values[ix].value);
					break;
				}
				ix++;
			}
			break;

		case cmd_w_datas:
			ix=0;
			while(ZDP_values[ix].reg_addr)
			{
				if(ZDP_values[ix].reg_addr==addr)
				{
					for(jx=0;jx<amount;jx++)
					{
						/*越界保护，防止跨过表尾 {0,0} 解引用空指针 */
						if(ZDP_values[ix+jx].reg_addr==0) break;

						UartTFTSendBuff[tx_num++]=(uint8_t)((*ZDP_values[ix+jx].value)>>8);
						UartTFTSendBuff[tx_num++]=(uint8_t)(*ZDP_values[ix+jx].value);
					}
					break;
				}
				ix++;
			}
			break;

		case cmd_special:
			switch(addr)
			{
				case ZA0:
					UartTFTSendBuff[tx_num++]=v_measure>>8;
					UartTFTSendBuff[tx_num++]=v_measure;
					UartTFTSendBuff[tx_num++]=temp_measure>>8;
					UartTFTSendBuff[tx_num++]=temp_measure;
					UartTFTSendBuff[tx_num++]=(flag_rfid_comm_err<<5) | (flag_temp_error << 4) | (flag_move << 3) | (flag_fc << 2) | (flag_balance << 1) | flag_error_door;
					UartTFTSendBuff[tx_num++]=flag_error_val;
					UartTFTSendBuff[tx_num++]=(comp_out_state<<1) | valve_state;
					break;

				case ZA1:
					UartTFTSendBuff[tx_num++]=(uint16_t)(temp_seve_Kp*1000)>>8;
					UartTFTSendBuff[tx_num++]=(uint16_t)(temp_seve_Kp*1000);
					UartTFTSendBuff[tx_num++]=(uint16_t)(temp_seve_Ki*1000)>>8;
					UartTFTSendBuff[tx_num++]=(uint16_t)(temp_seve_Ki*1000);
					UartTFTSendBuff[tx_num++]=(uint16_t)(temp_seve_N*1000)>>8;
					UartTFTSendBuff[tx_num++]=(uint16_t)(temp_seve_N*1000);
					break;

				case ZA2:
					UartTFTSendBuff[tx_num++]=sysTime.year;
					UartTFTSendBuff[tx_num++]=sysTime.month;
					UartTFTSendBuff[tx_num++]=sysTime.day;
					UartTFTSendBuff[tx_num++]=sysTime.hour;
					UartTFTSendBuff[tx_num++]=sysTime.minute;
					UartTFTSendBuff[tx_num++]=sysTime.sec;
					UartTFTSendBuff[tx_num++]=sysTime.week;
					UartTFTSendBuff[tx_num++]=p_version>>8;
					UartTFTSendBuff[tx_num++]=p_version;
					break;

				case ZA3:
					UartTFTSendBuff[tx_num++]=degree_id;
					UartTFTSendBuff[tx_num++]=degree_r1;
					UartTFTSendBuff[tx_num++]=degree_r2;
					break;

				case ZA4:
					if(flag_read_ID_ok==1 && flag_idle_card)//识别到空白卡
						UartTFTSendBuff[tx_num++]=0x02;
					else if(detect_state && flag_read_ID_ok==3)//读卡失败
						UartTFTSendBuff[tx_num++]=0x03;
					else
						UartTFTSendBuff[tx_num++]=flag_read_ID_ok;//1:读卡成功，0:卡移除
					memcpy(&UartTFTSendBuff[tx_num],IC_read_data.Byte,20);
					tx_num+=20;
					break;

				case ZA5:
					memcpy(&UartTFTSendBuff[tx_num],amplitude_factor.Byte,4);
					tx_num+=4;
					memcpy(&UartTFTSendBuff[tx_num],frequency_factor.Byte,4);
					tx_num+=4;
					memcpy(&UartTFTSendBuff[tx_num],acceleration_radial.Byte,4);
					tx_num+=4;
					memcpy(&UartTFTSendBuff[tx_num],acceleration_axial.Byte,4);
					tx_num+=4;
					memcpy(&UartTFTSendBuff[tx_num],angle_X.Byte,4);
					tx_num+=4;
					memcpy(&UartTFTSendBuff[tx_num],angle_Y.Byte,4);
					tx_num+=4;
					memcpy(&UartTFTSendBuff[tx_num],angle_Z.Byte,4);
					tx_num+=4;
					break;

				case ZA6:
					memcpy(&UartTFTSendBuff[tx_num],record_time.Byte,Sizeofrec);
					tx_num+=Sizeofrec;
					break;

				case ZA7:
					memcpy(&UartTFTSendBuff[tx_num],&err_record,sizeof(err_record));
					tx_num+=sizeof(err_record);
					break;

				case ZA8:
					UartTFTSendBuff[tx_num++]=drive_data_en;
					UartTFTSendBuff[tx_num++]=drv_record_num;
					memcpy(&UartTFTSendBuff[tx_num],&read_record,sizeof(read_record));
					tx_num+=sizeof(read_record);
					break;

				case ZA9:
					/* 摇床自整定结果：组号(1) + Kp(2) + Ti(2) + Td(2) + Ratio(2) + Temp(2) + Speed(2) = 13 字节 */
					UartTFTSendBuff[tx_num++] = shaker_st_result_group;
					UartTFTSendBuff[tx_num++] = shaker_st_result_kp >> 8;
					UartTFTSendBuff[tx_num++] = shaker_st_result_kp;
					UartTFTSendBuff[tx_num++] = shaker_st_result_ti >> 8;
					UartTFTSendBuff[tx_num++] = shaker_st_result_ti;
					UartTFTSendBuff[tx_num++] = shaker_st_result_td >> 8;
					UartTFTSendBuff[tx_num++] = shaker_st_result_td;
					UartTFTSendBuff[tx_num++] = shaker_st_result_ratio >> 8;
					UartTFTSendBuff[tx_num++] = shaker_st_result_ratio;
					UartTFTSendBuff[tx_num++] = (uint16_t)shaker_st_result_temp >> 8;
					UartTFTSendBuff[tx_num++] = (uint16_t)shaker_st_result_temp;
					UartTFTSendBuff[tx_num++] = shaker_st_result_speed >> 8;
					UartTFTSendBuff[tx_num++] = shaker_st_result_speed;
					break;

				case ZAA:
					/* 直接把整个结构体的内存拷贝到发送缓冲区，用 sizeof 自动计算长度 */
					memcpy(&UartTFTSendBuff[tx_num], &g_debug_info, sizeof(g_debug_info));
					tx_num += sizeof(g_debug_info);
					break;

				default:
					break;
			}
			break;

		default:
			break;
	}

	UartTFTSendBuff[2]=tx_num;//数据长度
	UartTFTSendBuff[tx_num++]=0x0D;
	UartTFTSendBuff[tx_num++]=0x0A;
	

	USART1Send(UartTFTSendBuff,tx_num);
}

//void ZDP_Transmit(void)//取帧
//{
//	uint8_t ix=0,jx=0,i;
//	uint8_t cmd,addr,amount;
//	uint16_t tx_num=0;
//	
//	for(i=0;i<Z_QUEUE_AMOUNT;i++)
//	{
//		if(ZDP_queue[i].buzy)
//		{
//			ZDP_queue[i].buzy=0;
//			
//			cmd=ZDP_queue[i].cmd;
//			addr=ZDP_queue[i].reg_addr;
//			amount=ZDP_queue[i].data_amount;
//			
//			UartTFTSendBuff[tx_num++]=0xA5;
//			UartTFTSendBuff[tx_num++]=0x5A;
//			UartTFTSendBuff[tx_num++]=0x00;//数据长度
//			UartTFTSendBuff[tx_num++]=cmd;
//			UartTFTSendBuff[tx_num++]=addr;
//			
//			switch(cmd)
//			{
//				case cmd_write:
//					ix=0;
//					while(ZDP_values[ix].reg_addr)
//					{
//						if(ZDP_values[ix].reg_addr==addr)
//						{
//							UartTFTSendBuff[tx_num++]=(uint8_t)((*ZDP_values[ix].value)>>8);
//							UartTFTSendBuff[tx_num++]=(uint8_t)(*ZDP_values[ix].value);
//							break;
//						}
//						ix++;
//					}
//					break;
//				case cmd_w_datas:
//					ix=0;
//					while(ZDP_values[ix].reg_addr)
//					{
//						if(ZDP_values[ix].reg_addr==addr)
//						{
//							for(jx=0;jx<amount;jx++)
//							{
//								UartTFTSendBuff[tx_num++]=(uint8_t)((*ZDP_values[ix+jx].value)>>8);
//								UartTFTSendBuff[tx_num++]=(uint8_t)(*ZDP_values[ix+jx].value);
//							}
//							break;
//						}
//						ix++;
//					}
//					break;
//				case cmd_special:
//					switch(addr)
//					{
//						case ZA0:
//							UartTFTSendBuff[tx_num++]=v_measure>>8;
//							UartTFTSendBuff[tx_num++]=v_measure;
//							UartTFTSendBuff[tx_num++]=temp_measure>>8;
//							UartTFTSendBuff[tx_num++]=temp_measure;
//							UartTFTSendBuff[tx_num++]=(flag_rfid_comm_err<<5) | (flag_temp_error << 4) | (flag_move << 3) | (flag_fc << 2) | (flag_balance << 1) | flag_error_door;
//							UartTFTSendBuff[tx_num++]=flag_error_val;
//							UartTFTSendBuff[tx_num++]=(comp_out_state<<1) | valve_state;
//							break;
//						case ZA1:
//							UartTFTSendBuff[tx_num++]=(uint16_t)(temp_seve_Kp*1000)>>8;
//							UartTFTSendBuff[tx_num++]=(uint16_t)(temp_seve_Kp*1000);
//							UartTFTSendBuff[tx_num++]=(uint16_t)(temp_seve_Ki*1000)>>8;
//							UartTFTSendBuff[tx_num++]=(uint16_t)(temp_seve_Ki*1000);
//							UartTFTSendBuff[tx_num++]=(uint16_t)(temp_seve_N*1000)>>8;
//							UartTFTSendBuff[tx_num++]=(uint16_t)(temp_seve_N*1000);
//							break;
//						case ZA2:
//							UartTFTSendBuff[tx_num++]=sysTime.year;
//							UartTFTSendBuff[tx_num++]=sysTime.month;
//							UartTFTSendBuff[tx_num++]=sysTime.day;
//							UartTFTSendBuff[tx_num++]=sysTime.hour;
//							UartTFTSendBuff[tx_num++]=sysTime.minute;
//							UartTFTSendBuff[tx_num++]=sysTime.sec;
//							UartTFTSendBuff[tx_num++]=sysTime.week;
//							UartTFTSendBuff[tx_num++]=p_version>>8;
//							UartTFTSendBuff[tx_num++]=p_version;
//							break;
//						case ZA3:
//							UartTFTSendBuff[tx_num++]=degree_id;
//							UartTFTSendBuff[tx_num++]=degree_r1;
//							UartTFTSendBuff[tx_num++]=degree_r2;
//							break;
//						case ZA4:
//							if(flag_read_ID_ok==1 && flag_idle_card)//识别到空白卡
//								UartTFTSendBuff[tx_num++]=0x02;
//							else if(detect_state && flag_read_ID_ok==3)//读卡失败
//								UartTFTSendBuff[tx_num++]=0x03;
//							else
//								UartTFTSendBuff[tx_num++]=flag_read_ID_ok;//1:读卡成功，0:卡移除
//							memcpy(&UartTFTSendBuff[tx_num],IC_read_data.Byte,20);
//							tx_num+=20;
//							break;
//						case ZA5:
//							memcpy(&UartTFTSendBuff[tx_num],amplitude_factor.Byte,4);
//							tx_num+=4;
//							memcpy(&UartTFTSendBuff[tx_num],frequency_factor.Byte,4);
//							tx_num+=4;
//							memcpy(&UartTFTSendBuff[tx_num],acceleration_radial.Byte,4);
//							tx_num+=4;
//							memcpy(&UartTFTSendBuff[tx_num],acceleration_axial.Byte,4);
//							tx_num+=4;
//							memcpy(&UartTFTSendBuff[tx_num],angle_X.Byte,4);
//							tx_num+=4;
//							memcpy(&UartTFTSendBuff[tx_num],angle_Y.Byte,4);
//							tx_num+=4;
//							memcpy(&UartTFTSendBuff[tx_num],angle_Z.Byte,4);
//							tx_num+=4;
//							break;
//						case ZA6:
//							memcpy(&UartTFTSendBuff[tx_num],record_time.Byte,Sizeofrec);
//							tx_num+=Sizeofrec;
//							break;
//						case ZA7:
//							memcpy(&UartTFTSendBuff[tx_num],&err_record,sizeof(err_record));
//							tx_num+=sizeof(err_record);
//							break;
//						case ZA8:
//							UartTFTSendBuff[tx_num++]=drive_data_en;
//							UartTFTSendBuff[tx_num++]=drv_record_num;
//							memcpy(&UartTFTSendBuff[tx_num],&read_record,sizeof(read_record));
//							tx_num+=sizeof(read_record);
//							break;
//						case ZA9:
//							/* 摇床自整定结果：组号(1) + Kp(2) + Ti(2) + Td(2) + Ratio(2) + Temp(2) + Speed(2) = 13 字节 */
//							UartTFTSendBuff[tx_num++] = shaker_st_result_group;
//							UartTFTSendBuff[tx_num++] = shaker_st_result_kp >> 8;
//							UartTFTSendBuff[tx_num++] = shaker_st_result_kp;
//							UartTFTSendBuff[tx_num++] = shaker_st_result_ti >> 8;
//							UartTFTSendBuff[tx_num++] = shaker_st_result_ti;
//							UartTFTSendBuff[tx_num++] = shaker_st_result_td >> 8;
//							UartTFTSendBuff[tx_num++] = shaker_st_result_td;
//							UartTFTSendBuff[tx_num++] = shaker_st_result_ratio >> 8;
//							UartTFTSendBuff[tx_num++] = shaker_st_result_ratio;
//							UartTFTSendBuff[tx_num++] = (uint16_t)shaker_st_result_temp >> 8;
//							UartTFTSendBuff[tx_num++] = (uint16_t)shaker_st_result_temp;
//							UartTFTSendBuff[tx_num++] = shaker_st_result_speed >> 8;
//							UartTFTSendBuff[tx_num++] = shaker_st_result_speed;
//							break;
//						case ZAA:
//							/*直接把整个结构体的内存拷贝到发送缓冲区，用 sizeof 自动计算长度 */
//							memcpy(&UartTFTSendBuff[tx_num], &g_debug_info, sizeof(g_debug_info));
//							tx_num += sizeof(g_debug_info);
//							break;
//						default:
//							break;
//					}
//					break;
//				default:
//					break;
//			}
//			UartTFTSendBuff[2]=tx_num;//数据长度
//			UartTFTSendBuff[tx_num++]=0x0D;
//			UartTFTSendBuff[tx_num++]=0x0A;
//			
//			USART1Send(UartTFTSendBuff,tx_num);
//			
//			ZDP_delay_cnt=0;
//			
//			break;
//		}
//	}
//}

void ZDP_param_init(void)
{
	ZDP_param.v_set_max=v_set_max;
	ZDP_param.v_set_val=v_set_val;
	ZDP_param.temp_set_val=temp_set_val;
	ZDP_param.gear_ratio=gear_ratio;
	ZDP_param.flag_ratio=flag_ratio;
	ZDP_param.motor_poles=motor_poles;
	ZDP_param.motor_cw=motor_cw;

	
	ZDP_param.acc_set_val=acc_set_val;
	ZDP_param.dec_set_val=dec_set_val;
	ZDP_param.ksp=ksp;
	ZDP_param.ksi=ksi;
	ZDP_param.acc_time=acc_time;
	ZDP_param.dec_time=dec_time;
	ZDP_param.speed_ref=speed_ref;
	ZDP_param.star_pwm=star_pwm;
	ZDP_param.freq_rata=freq_rata;
	ZDP_param.brk_pwm=brk_pwm;
	ZDP_param.brk_time=brk_time;
	ZDP_param.start_freq=start_freq;
	ZDP_param.start_volt=start_volt;
	ZDP_param.free_speed=free_speed;
	
	ZDP_param.comm_mode=comm_mode;
	ZDP_param.vfd_model=vfd_model;
	ZDP_param.cool_sel=cool_sel;
	ZDP_param.lid_check=lid_check;
	ZDP_param.lid_polar=lid_polar;
	ZDP_param.lock_mode=lock_mode;
	ZDP_param.open_time=open_time;
	ZDP_param.flag_rot_apart=flag_rot_apart;
	ZDP_param.start_angle=start_angle;
	ZDP_param.angle_diff=angle_diff;
	ZDP_param.H_L_mode=HL_switch_sel;
	ZDP_param.flag_e_imbalance=flag_e_imbalance;
	ZDP_param.push_time=push_time;
	ZDP_param.pull_time=pull_time;
	
	ZDP_param.signal_polar=signal_polar;
	ZDP_param.diff_high=diff_high;
	ZDP_param.diff_low=diff_low;
	ZDP_param.heat_time=heat_time;
	ZDP_param.temp_devi=temp_devi;
	ZDP_param.cool_mode=cool_mode;
	ZDP_param.temp_ctrl_type=temp_ctrl_type;
	ZDP_param.comp_pro_dalay=comp_pro_dalay;
	ZDP_param.comp_open_dalay=comp_open_dalay;
	ZDP_param.comp_close_dalay=comp_close_dalay;
	ZDP_param.comp_standby_dalay=comp_standby_dalay;
	ZDP_param.temp_seve_Kp=temp_seve_Kp;
	ZDP_param.temp_seve_Ki=temp_seve_Ki;
	ZDP_param.temp_seve_N=temp_seve_N;
	ZDP_param.comp_state_power_on=comp_state_power_on;
	
	ZDP_param.temp_method=temp_method;
	ZDP_param.interface_sel=interface_sel;
	ZDP_param.Imbalance_cnt=Imbalance_cnt;
	ZDP_param.comp_model_sel=comp_model_sel;
	
	ZDP_param.error_value=0;
	ZDP_param.spk_state=0;
	
	ZDP_param.flag_light = 0;
	ZDP_param.flag_steril = 0;
	ZDP_param.env_temp = 0; 
	ZDP_param.ui_shaker_capsule_state = 0;
	ZDP_param.ui_shaker_capsule_state = 0;
	ZDP_param.ui_error_val            = 0;
	
	/* ===== 摇床边界参数：全局变量 → 影子寄存器 ===== */
	ZDP_param.shaker_t1       = (uint16_t)t1_set_val;
	ZDP_param.shaker_t2       = (uint16_t)t2_set_val;
	ZDP_param.shaker_act_low  = (uint16_t)shaker_act_low_limit;
	ZDP_param.shaker_act_up   = (uint16_t)shaker_act_up_limit;
	ZDP_param.shaker_comp_enter = (uint16_t)comp_enter_diff;
	ZDP_param.shaker_comp_hyst  = (uint16_t)comp_hyst;
	ZDP_param.shaker_circle   = (uint16_t)shaker_temp_circle;
	ZDP_param.shaker_range_t  = (uint16_t)shaker_range_t_val;
	ZDP_param.shaker_comp_keep = (uint16_t)comp_keep_diff;
	ZDP_param.shaker_comp_adv  = (uint16_t)comp_advance;

	/* ===== 摇床 PID 组：pid_param[] → 影子寄存器 ===== */
	for (int i = 0; i < 6; i++) {
			ZDP_param.shaker_pid[i][0] = pid_param[i].heat_p;
			ZDP_param.shaker_pid[i][1] = pid_param[i].heat_i;
			ZDP_param.shaker_pid[i][2] = pid_param[i].heat_d;
			ZDP_param.shaker_pid[i][3] = pid_param[i].Ratio_Kp;
	}

	/* ===== 摇床斜率：shaker_temp_rate_x10 → 影子寄存器 =====
	 * 开机时 shaker_temp_rate_x10 = temp_shaker.c 里的默认 20；
	 * 等 UI 下发 P8B 后由 param_reflash 更新 */
	ZDP_param.temp_rate = shaker_temp_rate_x10;
	
}

static void state_reflash(void)//状态更新
{
	cmd_action=0;
	ZDP_param.cmd_action=cmd_action;
	
	open_action=0;
	ZDP_param.open_action=open_action;
	
	selfturn_action=0;
	ZDP_param.selfturn_action=selfturn_action;
	
	error_value=0;
	ZDP_param.error_value=error_value;
	
	spk_state=0;
	ZDP_param.spk_state=spk_state;
	
	/*环境温度变化时主动上报 */
	if (ZDP_param.env_temp != (uint16_t)env_temp_measure) {
			ZDP_param.env_temp = (uint16_t)env_temp_measure;
			ZDP_Transition(cmd_write, Z8C, 1);
	}
	
}

static void param_reflash(void)//接收控制响应
{
	uint8_t flag_drv_sent=0;
	
	if(v_set_max!=ZDP_param.v_set_max)
	{
		v_set_max=ZDP_param.v_set_max;
		speed_ref=v_set_max;
		if(run_state||flag_start)
		{
			if(comm_mode==1)
			{
				uart_tran.cmd=cmd_write;
				uart_tran.reg_addr=P0003;
				uart_tran.data_amount=1;
				UART_Transition(uart_tran,&uart_dispatch);
			}
		}
	}
	/* 电机方向：只更新本侧缓存，不在"数值变化"时转发驱动板。
	 * 原因：待机（未启动）时 UI 切方向同样会发 P07，若此处即时发 P0004，
	 * 驱动板未接或未就绪时无应答，GD 会置"通信错误"。
	 * 方向统一由启动流程下发：start() 与 start_motor_only() 内均会在发完
	 * P0000 后紧接 P0004，运行中换向（0x40 → P07 → 0x80）因此也能拿到新方向。 */
	if(motor_cw!=ZDP_param.motor_cw)
	{
		motor_cw=ZDP_param.motor_cw;
	}
	if(v_set_val!=ZDP_param.v_set_val)
	{
		v_set_val=ZDP_param.v_set_val;
		if(run_state||flag_start)
		{
			flag_v_adjust=1;
			send_delay=0;
		}
	}

	if(temp_set_val!=ZDP_param.temp_set_val)
	{
		temp_set_val=ZDP_param.temp_set_val;
		flag_para_save=1;
	}
	
	if(acc_set_val!=ZDP_param.acc_set_val)
	{
		acc_set_val=ZDP_param.acc_set_val;
		if(comm_mode==0&&(run_state||flag_start))
			flag_drv_sent=1;
//			flag_send=1;
	}
	if(dec_set_val!=ZDP_param.dec_set_val)
	{
		dec_set_val=ZDP_param.dec_set_val;
		if((comm_mode==0 || comm_mode==2) && (run_state||flag_start))
			flag_drv_sent=1;
//			flag_send=1;
		else if(comm_mode==3 && (vfd_model==VFD_MS300) && (run_state||flag_start))
			uart_bit.sent_free=1;
		
		if(run_state==2 && dec_set_val==0 && comm_mode<=1)//转换为自由停车
		{
			key_brk(1);
		}
	}
	if(ksp!=ZDP_param.ksp)
	{
		ksp=ZDP_param.ksp;
		if(comm_mode==0 && (run_state||flag_start))
			flag_send=1;
	}
	if(ksi!=ZDP_param.ksi)
	{
		ksi=ZDP_param.ksi;
		if(comm_mode==0 && (run_state||flag_start))
			flag_send=1;
	}
	if(acc_time!=ZDP_param.acc_time)
	{
		acc_time=ZDP_param.acc_time;
		if(run_state||flag_start)
		{
			if(comm_mode==3)
				uart_bit.sent_acc=1; 
			else
			{
//				flag_send=1;
				flag_drv_sent=1;
				if(comm_mode==1)
				{
					uart_tran.cmd=cmd_write;
					uart_tran.reg_addr=P0001;
					uart_tran.data_amount=1;
					UART_Transition(uart_tran,&uart_dispatch);
				}
			}
		}
	}
	if(dec_time!=ZDP_param.dec_time)
	{
		dec_time=ZDP_param.dec_time;
		if(run_state||flag_start)
		{
			if(comm_mode==3)
				uart_bit.sent_dec=1; 
			else
			{
//				flag_send=1;
				flag_drv_sent=1;
				if(comm_mode==1)
				{
					uart_tran.cmd=cmd_write;
					uart_tran.reg_addr=P0002;
					uart_tran.data_amount=1;
					UART_Transition(uart_tran,&uart_dispatch);
				}
			}
		}
	}
	
	star_pwm=ZDP_param.star_pwm;
	
	if(comm_mode!=ZDP_param.comm_mode)
	{
		comm_mode=ZDP_param.comm_mode;
		DRIVE_IO_INIT();
		flag_para_save=1;
	}
	if(vfd_model!=ZDP_param.vfd_model)
	{
		vfd_model=ZDP_param.vfd_model;
		DRIVE_IO_INIT();
		flag_para_save=1;
	}
	if(lid_check!=ZDP_param.lid_check)
	{
		lid_check=ZDP_param.lid_check;
		flag_para_save=1;
	}
	if(lid_polar!=ZDP_param.lid_polar)
	{
		lid_polar=ZDP_param.lid_polar;
		flag_para_save=1;
	}
	if(lock_mode!=ZDP_param.lock_mode)
	{
		lock_mode=ZDP_param.lock_mode;
		lock_type_init();
		flag_para_save=1;
	}
	if(open_time!=ZDP_param.open_time)
	{
		open_time=ZDP_param.open_time;
		flag_para_save=1;
	}
	
	if(HL_switch_sel!=ZDP_param.H_L_mode)
	{
		HL_switch_sel=ZDP_param.H_L_mode;
		if(HL_switch_sel==0)
		{
			ctrl_H_L(0);
		}
	}
	
	flag_e_imbalance=ZDP_param.flag_e_imbalance;
	
	if(M_temp_seve_Kp!=ZDP_param.temp_seve_Kp)
	{
		M_temp_seve_Kp=ZDP_param.temp_seve_Kp;
		temp_seve_Kp=(double)M_temp_seve_Kp/1000;
	}
	if(M_temp_seve_Ki!=ZDP_param.temp_seve_Ki)
	{
		M_temp_seve_Ki=ZDP_param.temp_seve_Ki;
		temp_seve_Ki=(double)M_temp_seve_Ki/1000;
	}
	if(M_temp_seve_N!=ZDP_param.temp_seve_N)
	{
		M_temp_seve_N=ZDP_param.temp_seve_N;
		temp_seve_N=(double)M_temp_seve_N/1000;
	}
	
	if(temp_method!=ZDP_param.temp_method)
	{
		temp_method=ZDP_param.temp_method;
		flag_para_save=1;
	}
	if(interface_sel!=ZDP_param.interface_sel)
	{
		interface_sel=ZDP_param.interface_sel;
		if(interface_sel == 1)
		Interface_init();
		flag_para_save=1;
	}
	Imbalance_cnt=ZDP_param.Imbalance_cnt;
	if(comp_model_sel!=ZDP_param.comp_model_sel)
	{
		comp_model_sel=ZDP_param.comp_model_sel;
		flag_para_save=1;
	}
	
	if(cmd_action!=ZDP_param.cmd_action)
	{
		cmd_action=ZDP_param.cmd_action;
		
		flag_rot_adj_C=0;
		/* ---- 新增：门盖暂停 / 恢复电机（bit6=暂停，bit7=恢复）---- */
		if(cmd_action & (0x01<<6))   // 0x40：门开，暂停电机
		{
				stop_motor_only();
		}
		if(cmd_action & (0x01<<7))   // 0x80：门关，恢复电机
		{
				start_motor_only();
		}
		
		if(cmd_action & (0x01<<3))//进行转子识别
		{
			flag_rot_adj_C=1;
			degree_id=0;
			flag_H_L_enable=1;
		}
		
		if(cmd_action & (0x01<<4))//结束转子识别,高低速切换
		{
			if(run_state==1 && comm_mode<3 && HL_switch_sel && flag_H_L_enable)
			{
				flag_H_L_enable=0;
				
				flag_H_L=!flag_H_L;
				flag_HL_switch=1;
				HL_switch_cnt=0;
				
				key_en(1);
				key_brk(1);
			}
		}
		if(cmd_action & (0x01<<5))//结束转子识别,升速
		{
			flag_rot_adjust=0;
			flag_v_adjust=1;
		}
		
		if(cmd_action & 0x01)//启动
		{
			if(!run_state && !flag_start && v_measure<100)
			{
				if(PID_init==0)
					flag_PID_run=1;
				start();
			}
		}
		if(cmd_action & (0x01<<1))//停止
		{
			stop();
		}
		if(cmd_action & (0x01<<2))//消错
		{
			flag_error_val=0;
			rec_error_val=0;
		}
	}
	
	if(open_action!=ZDP_param.open_action)
	{
		open_action=ZDP_param.open_action;
		switch(open_action)
		{
			case 1:
				if(run_state==0 && !flag_start && v_measure<100)
				{
					lock_open();
				}
				break;
			case 0x05://关闭紫外灯
				flag_UV_lamp_on=0;
				ctrl_L_UV(0);
				break;
			case 0x06://开启紫外灯
				if(flag_error_door)//门盖盖上
				{
					flag_UV_lamp_on=1;
					ctrl_L_UV(1);
				}
				break;
			
			default:
				break;
		}
	}
	if(selfturn_action!=ZDP_param.selfturn_action)
	{
		selfturn_action=ZDP_param.selfturn_action;
		switch(selfturn_action)
		{
			case 1://开始自整定
				if (cool_sel == 4) {
						FlagPWM_TempHeat.Bit.SelfAdjust = 1;
						FlagPWM_TempHeat.Bit.SelfInit   = 1;
						selfturn_state = 1;
				} else {
						temp_ctrl(1,temp_set_val,diff_high,diff_low,temp_measure);
						PID_init = 0;
				}
				break;
			case 2://停止自整定
				if (cool_sel == 4) {
						FlagPWM_TempHeat.Bit.SelfAdjust = 0;
						Shaker_Temp_Stop();
				} else {
						temp_ctrl(1,temp_set_val,diff_high,diff_low,temp_measure);
						PID_init = 1;
				}
				break;
			case 0x20://清除运行记录
				for(int i=0;i<=Sizeofrec;i++)
				{
					record_time.Byte[i]=0;
				}
				flag_save_rec=1;
				break;
			case 0x08:
				flag_reserve_cool=1;
				break;
			default:
				break;
		}
	}
	static uint16_t last_temp_rate = 0xFFFF;
  if (last_temp_rate != ZDP_param.temp_rate) {
        last_temp_rate = ZDP_param.temp_rate;
        shaker_temp_rate_x10 = ZDP_param.temp_rate;
    }	
	if(rfid_action!=rfid_cmd)
	{
		switch(rfid_cmd)
		{
			case 1://读卡指令
				flag_sent_key=1;
				flag_card_action=1;
			
				flag_read_id_buff=0;
				flag_read_ID_ok=0;
				flag_rfid_replay=1;
				break;
			default:
				break;
		}
		rfid_cmd=0;
		rfid_action=rfid_cmd;
	}
	
	if(upgrade_cmd)
	{
		USB_UPDATA(1);
	}
	
	gear_ratio=ZDP_param.gear_ratio;
	flag_ratio=ZDP_param.flag_ratio;
	if(ZDP_param.motor_poles)
		motor_poles=ZDP_param.motor_poles;
		
	freq_rata=ZDP_param.freq_rata;
	brk_pwm=ZDP_param.brk_pwm;
	brk_time=ZDP_param.brk_time;
	start_freq=ZDP_param.start_freq;
	start_volt=ZDP_param.start_volt;
	free_speed=ZDP_param.free_speed;
	
	lid_check=ZDP_param.lid_check;
	flag_rot_apart=ZDP_param.flag_rot_apart;
	start_angle=ZDP_param.start_angle;
	angle_diff=ZDP_param.angle_diff;
	push_time=ZDP_param.push_time;
	pull_time=ZDP_param.pull_time;
	
	if(cool_sel!=ZDP_param.cool_sel)
	{
		cool_sel=ZDP_param.cool_sel;
		flag_para_save=1;
	}
	if(cool_mode!=ZDP_param.cool_mode)
	{
		cool_mode=ZDP_param.cool_mode;
		temp_ctrl(1,temp_set_val,diff_high,diff_low,temp_measure);
		flag_para_save=1;
	}
	if(temp_ctrl_type!=ZDP_param.temp_ctrl_type)
	{
		temp_ctrl_type=ZDP_param.temp_ctrl_type;
		flag_para_save=1;
	}
	if(comp_state_power_on!=ZDP_param.comp_state_power_on)
	{
		comp_state_power_on=ZDP_param.comp_state_power_on;
		flag_para_save=1;
	}
	if(signal_polar!=ZDP_param.signal_polar)
	{
		signal_polar=ZDP_param.signal_polar;
		flag_para_save=1;
	}
	diff_high=ZDP_param.diff_high;
	diff_low=ZDP_param.diff_low;
	
	if(heat_time!=ZDP_param.heat_time)
	{
		heat_time=ZDP_param.heat_time;
		temp_scale=heat_time;
		if(temp_scale>20 || temp_scale==0)
			temp_scale=6;
	}
	temp_devi=ZDP_param.temp_devi;
	
	comp_pro_dalay=ZDP_param.comp_pro_dalay;
	comp_open_dalay=ZDP_param.comp_open_dalay;
	comp_close_dalay=ZDP_param.comp_close_dalay;
	comp_standby_dalay=ZDP_param.comp_standby_dalay;
	
	if(error_value!=ZDP_param.error_value)
	{
		error_value=ZDP_param.error_value;
		rec_error_val=error_value;
	}
	if(spk_state!=ZDP_param.spk_state)
	{
		spk_state=ZDP_param.spk_state;
		spk_num=spk_state>>8;
		fast_spk_num=spk_state*2;
	}
	
	ZDP_param.v_measure=v_measure;
	ZDP_param.degree_id=degree_id;
	ZDP_param.degree_r1=degree_r1;
	ZDP_param.degree_r2=degree_r2;
	ZDP_param.input_state=input_state;
	ZDP_param.output_state=output_state;
	
// ================= 新增：照明与灭菌控制 =================
	if(ZDP_param.flag_light != flag_light)
	{
			flag_light = ZDP_param.flag_light;
			if(flag_light) {
					ctrl_light(1);   // 开照明
			} else {
					ctrl_light(0);   // 关照明
			}
	}
	if(ZDP_param.flag_steril != flag_steril)
	{
			flag_steril = ZDP_param.flag_steril;
			if(flag_steril) {
					ctrl_steril(1);  // 开灭菌
			} else {
					ctrl_steril(0);  // 关灭菌
			}
	}
//-------------------------------------		
/* ===== 摇床参数同步：影子寄存器 → 运行变量 ===== */
{
		uint8_t changed = 0;

		if (t1_set_val           != (int16_t)ZDP_param.shaker_t1)       { t1_set_val           = (int16_t)ZDP_param.shaker_t1;       changed = 1; }
		if (t2_set_val           != (int16_t)ZDP_param.shaker_t2)       { t2_set_val           = (int16_t)ZDP_param.shaker_t2;       changed = 1; }
		if (shaker_act_low_limit != (int16_t)ZDP_param.shaker_act_low)  { shaker_act_low_limit = (int16_t)ZDP_param.shaker_act_low;  changed = 1; }
		if (shaker_act_up_limit  != (int16_t)ZDP_param.shaker_act_up)   { shaker_act_up_limit  = (int16_t)ZDP_param.shaker_act_up;   changed = 1; }
		if (comp_enter_diff      != (int16_t)ZDP_param.shaker_comp_enter) { comp_enter_diff      = (int16_t)ZDP_param.shaker_comp_enter; changed = 1; }
		if (comp_hyst            != (int16_t)ZDP_param.shaker_comp_hyst)  { comp_hyst            = (int16_t)ZDP_param.shaker_comp_hyst;  changed = 1; }
		if (comp_keep_diff       != (int16_t)ZDP_param.shaker_comp_keep)  { comp_keep_diff       = (int16_t)ZDP_param.shaker_comp_keep;  changed = 1; }
		if (comp_advance         != (int16_t)ZDP_param.shaker_comp_adv)   { comp_advance         = (int16_t)ZDP_param.shaker_comp_adv;   changed = 1; }
		if (shaker_temp_circle   != (uint8_t)ZDP_param.shaker_circle)   { shaker_temp_circle   = (uint8_t)ZDP_param.shaker_circle;   changed = 1; }
		if (shaker_range_t_val   != (uint8_t)ZDP_param.shaker_range_t)  { shaker_range_t_val   = (uint8_t)ZDP_param.shaker_range_t;  changed = 1; }

		for (int i = 0; i < 6; i++) {
				if (pid_param[i].heat_p   != ZDP_param.shaker_pid[i][0]) { pid_param[i].heat_p   = ZDP_param.shaker_pid[i][0]; changed = 1; }
				if (pid_param[i].heat_i   != ZDP_param.shaker_pid[i][1]) { pid_param[i].heat_i   = ZDP_param.shaker_pid[i][1]; changed = 1; }
				if (pid_param[i].heat_d   != ZDP_param.shaker_pid[i][2]) { pid_param[i].heat_d   = ZDP_param.shaker_pid[i][2]; changed = 1; }
				if (pid_param[i].Ratio_Kp != ZDP_param.shaker_pid[i][3]) { pid_param[i].Ratio_Kp = (uint8_t)ZDP_param.shaker_pid[i][3]; changed = 1; }
		}

		if (changed) flag_para_save = 1;   // 由 main.c 的 ms200 调用触发 set_param 统一写 flash
}	
	if(h_set_val!=ZDP_param.h_set_val || t_set_val!=ZDP_param.t_set_val || sec_set_val!=ZDP_param.sec_set_val)
	{
		h_set_val=ZDP_param.h_set_val;
		t_set_val=ZDP_param.t_set_val;
		sec_set_val=ZDP_param.sec_set_val;
		
		h_disp_val=h_set_val;
		t_disp_val=t_set_val;
		sec_disp_val=sec_set_val;
	}
	if(flag_drv_sent && send_delay==0)
		send_delay=1;
}

void UartTFTRecEndDeal(void)
{
	uint8_t cmd,address,date_location,date_amount;
	uint8_t ix=0,jx=0;
	char *result;

	cmd=UartTFTRecBuff[1];
	address=UartTFTRecBuff[2];
	date_location=3;
	
	flag_zdp4600_init=1;//ZDP4600 初始化完成
	
	switch(cmd)
	{
		case cmd_read:
			ix=0;
			while(ZDP_values[ix].reg_addr)
			{
				if(ZDP_values[ix].reg_addr==address)
				{
					if(address==Z98)//读取版本号
					{
						if(comm_mode==1)
						{
							uart_tran.cmd=cmd_read;
							uart_tran.reg_addr=P0203;
							uart_tran.data_amount=1;
							UART_Transition(uart_tran,&uart_dispatch);
							flag_read_drive_ver=1;
							drive_version=0;
						}
					}
					else if(address==Z99)
					{
						//UART_M_Transition(cmd_read,M0010,&uart_M_dispatch);
						flag_read_drive_ver=2;
						imbalance_version=0;
					}
					break;
				}
				ix++;
			}
			break;
		case cmd_write:
			ix=0;
			while(ZDP_values[ix].reg_addr)
			{
				if(ZDP_values[ix].reg_addr==address)
				{
					*ZDP_values[ix].value=((uint16_t)(UartTFTRecBuff[date_location])<<8) | UartTFTRecBuff[date_location+1];
					break;
				}
				ix++;
			}
			break;
		case cmd_w_datas:
			if(UartTFTRecBuff[0]>=6)
			{
				date_amount=(UartTFTRecBuff[0]-4)/2;
				ix=0;
				while(ZDP_values[ix].reg_addr)
				{
					if(ZDP_values[ix].reg_addr==address)
					{
						jx=0;
						while(date_amount--)
						{
							*ZDP_values[ix+jx].value=((uint16_t)(UartTFTRecBuff[date_location])<<8) | UartTFTRecBuff[date_location+1];
							date_location+=2;
							jx++;
						}
						break;
					}
					ix++;
				}
			}
			break;
		case cmd_special:
			switch(address)
			{
				case ZB0://发送密钥
					memcpy(secret_key,&UartTFTRecBuff[date_location],6);
					flag_card_enable=1;
					flag_sent_key=1;
					flag_card_action=1;
					flag_read_id_buff=0;
					flag_read_ID_ok=0;
					break;
				case ZB1://写入ID
					memcpy(IC_data_write.Byte,&UartTFTRecBuff[date_location],20);
					flag_write_id=1;
					flag_card_action=1;
					flag_rfid_replay=1;
					break;
				case ZB3://设置密钥
					memcpy(secret_new_key,&UartTFTRecBuff[date_location],6);
					flag_verify_key=1;
					flag_card_action=1;
					flag_rfid_replay=1;
					break;
				case ZB2:
					time_init.year=UartTFTRecBuff[date_location];
					time_init.month=UartTFTRecBuff[date_location+1];
					time_init.day=UartTFTRecBuff[date_location+2];
					time_init.hour=UartTFTRecBuff[date_location+3];
					time_init.minute=UartTFTRecBuff[date_location+4];
					time_init.sec=0;
					time_init.week=CaculateWeekDay(time_init.year,time_init.month,time_init.day);
					RTC_WriteDate(&time_init);
					RTC_ReadDate(&sysTime);
					break;
				case ZB4:
					memcpy(threshold_amplitude.Byte,&UartTFTRecBuff[date_location],4);
					date_location+=4;
					memcpy(threshold_frequency.Byte,&UartTFTRecBuff[date_location],4);
					//if(flag_e_imbalance)//更新不平衡阈值
						//UART_M_Transition(cmd_write,M0022,&uart_M_dispatch);
					break;
				case ZB5:
					if(comm_mode==1)
					{
						drv_record_ID=UartTFTRecBuff[date_location];
						
						flag_drive_updata=0;
						drive_data_en=1;
						
						uart_tran.cmd=cmd_write;
						uart_tran.reg_addr=P0300;
						uart_tran.data_amount=1;
						UART_Transition(uart_tran,&uart_dispatch);
						
						uart_tran.cmd=cmd_read;
						uart_tran.reg_addr=P0300;
						uart_tran.data_amount=26;
						UART_Transition(uart_tran,&uart_dispatch);
						
						flag_res_ZA8=1;
					}
					break;
				case ZB6:
					UartTFTRecBuff[0]=0x16;
					UartTFTRecBuff[2]='=';
					//解析数据并发送
					result = strtok((char *)UartTFTRecBuff,"=");//分隔出无效信息
					result = strtok(NULL,",");
					strcpy(serial_number,result);
					result = strtok(NULL,",");
					strcpy(UI_version,result);
					result = strtok(NULL,",");
					strcpy(firm_version,result);
					result = strtok(NULL,",");
					strcpy(model_name,result);
					break;
				case ZB7:
					temp_lower_limit=((int16_t)(UartTFTRecBuff[date_location])<<8) | UartTFTRecBuff[date_location+1];
					date_location+=2;
					temp_upper_limit=((int16_t)(UartTFTRecBuff[date_location])<<8) | UartTFTRecBuff[date_location+1];
					date_location+=2;
					break;
				case ZB8:
					M_v_disp=((uint16_t)(UartTFTRecBuff[date_location])<<8) | UartTFTRecBuff[date_location+1];
					date_location+=2;					
					M_temp_disp=((int16_t)(UartTFTRecBuff[date_location])<<8) | UartTFTRecBuff[date_location+1];
					date_location+=2;
					h_disp_val=UartTFTRecBuff[date_location++];
					t_disp_val=UartTFTRecBuff[date_location++];
					sec_disp_val=UartTFTRecBuff[date_location++];
					break;
				default:
					break;
			}
			break;
		case 0x18:
			upgrade_cmd=1;
			break;
		default:
			break;
	}
	param_reflash();
}

void UartTFTRecTimeout(void)
{
	if(UartTFTRecTimerOut)
  {
		if(--UartTFTRecTimerOut==0x00)//接收超时
		{
			UartTFTRecBuffLength=0;
			UartTFTRecStart_Flag=0;
		}
	}
}

void ZDP_Manage(void)
{
	/* 自整定阶段变化检测：切换那一刻的帧可能因队列去重或队列满被丢掉，
	 * 这里每 2ms 比对一次，和上次发出去的不一样就补发，避免 UI 停在旧阶段 */
	static uint16_t st_phase_sent = 0xFFFF;

	UartTFTRecTimeout();
	
	if(ZDP_delay_cnt<200)
		ZDP_delay_cnt++; 
	
	if(ZDP_delay_cnt>=Z_TX_GAP_MS/2)//计满 Z_TX_GAP_MS/2 个 2ms 节拍（即 20ms）发送 1 帧，构成发送周期
	{
		ZDP_delay_cnt = 0;
		state_reflash();

		if (st_phase_sent != selfturn_state) {
			st_phase_sent = selfturn_state;
			ZDP_Transition(cmd_write, Z85, 1);
		}

		ZDP_Transmit();
	}
	
	if(send_delay)
	{
		send_delay++;
		if(send_delay>=50)//100ms
		{
			send_delay=0;
			flag_send=1;
		}
	}
}
