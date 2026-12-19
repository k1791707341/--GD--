/****************************************************************************
 *   $Id:: uart.h 5782 2010-12-02 00:40:22Z usb00423                        $
 *   Project: NXP LPC17xx UART example
 *
 *   Description:
 *     This file contains UART code header definition.
 *
 ****************************************************************************
 * Software that is described herein is for illustrative purposes only
 * which provides customers with programming information regarding the
 * products. This software is supplied "AS IS" without any warranties.
 * NXP Semiconductors assumes no responsibility or liability for the
 * use of the software, conveys no license or title under any patent,
 * copyright, or mask work right to the product. NXP Semiconductors
 * reserves the right to make changes in the software without
 * notification. NXP Semiconductors also make no representation or
 * warranty that such application will be suitable for the specified
 * use without further testing or modification.
****************************************************************************/
#ifndef __UART_H 
#define __UART_H
#include "sys.h"

#define VDF_NUM 4

#define VFD_B			0 //台达B系列
#define VFD_MS300	1 //台达MS系列
#define VFD_E550	2	//四方变频器
#define HLP_C100  3	//HLP-100变频器

enum REG_NUM
{
	P0000=0x0000,P0001,P0002,P0003,P0004,

	P0100=0x0100,P0101,P0102,P0103,

	P0200=0x0200,P0201,P0202,P0203,

	P0300=0X0300,P0301,P0302,P0303,P0304,P0305,P0306,P0307,P0308,P0309,P030A,P030B,P030C,P030D,P030E,P030F,
	P0310=0X0310,P0311,P0312,P0313,P0314,P0315,P0316,P0317,P0318,P0319,
};

#define MAX_DATA_NUM		(32)//**********最多接收和发送数据笔数
#define MAX_TX_BYTE_NUM	(MAX_DATA_NUM*2+8)//最多发送字节数
#define MAX_RX_BYTE_NUM	(MAX_DATA_NUM*2+4)//最多接收字节数

typedef struct{
	unsigned flag_rx:1;//串口接收标志
	unsigned flag_tx:1;//串口发送标志
	unsigned flag_err:1;
}UART_BIT;//标志位

typedef enum{
	cmd_read=0x03,
	cmd_write=0x06,
	cmd_w_datas=0x10,
	cmd_special=0x16,//特殊协议
	cmd_bulk_trans=0x26,//批量传输
}UART_CMD;//功能码

typedef enum{  
	r_o = 0,//只读
	w_r = 1,//可读写
	w_o = 2,//只写
}WR_RIGHT;//读写权限

typedef struct{
	uint16_t reg_addr;		//从机寄存器地址
	WR_RIGHT wr_right;	//读写权限
	uint16_t *value;		//值
	uint16_t min_val;		//
	uint16_t max_val;	  //
}SET_VALUE;

#define QUEUE_AMOUNT	(10)//**********调度队列数

typedef struct{
	uint8_t buzy;//忙标志
	uint8_t cmd;//命令
	uint16_t reg_addr;//寄存器地址
	uint8_t data_amount;//数据个数
}UART_QUEUE;//串口队列

typedef struct{
	uint8_t machine_address;//机器地址
	uint8_t num_send;//当前发送队列号
	uint8_t num_push;//当前入栈队列号
	uint8_t buzy_num;//忙队列个数
	UART_QUEUE uart_queue[QUEUE_AMOUNT];//队列
	const SET_VALUE *uart_array;
	uint8_t *data_rx;
	uint8_t *data_tx;
	uint16_t delay_cnt;//两帧数据之间的延时次数，每次2ms
	uint8_t tx_cnt; //记录一个序列发送次数，若发送5次还没通信成功则报故障
	uint8_t rx_time_cnt; //当连续rx_time_cnt个2ms未接收到数据则认为当前帧接收完成
	uint8_t tx_length;//当前数据帧字节数
	uint8_t RxCounter;//接收到的数据字节数
	uint8_t TxCounter; //记录发送的字节数，用来判断当前帧是否发送完成
	UART_BIT flag_uart;
}UART_DISPATCH;//串口队列调度

typedef struct{
	uint8_t cmd;//命令
	uint16_t reg_addr;//寄存器地址
	uint8_t data_amount;//数据个数
}UART_TRAN;//串口队列调度

typedef struct{
	unsigned sent_v:	1;
	unsigned sent_acc:	1;
	unsigned sent_dec:	1;
	unsigned sent_start:	1;
	unsigned sent_stop:	1;
	unsigned sent_max_v:	1;
	unsigned sent_unit:		1;
	unsigned sent_free:		1;
	unsigned uart_error:	1;
}UART2_BIT;

extern UART2_BIT uart_bit;
extern uint8_t flag_stat_send;

extern void USART0_INIT(uint32_t stblen);
extern void UART4_INIT(uint32_t stblen);
extern void USART2_INIT(void);

extern void dispatch_init(UART_DISPATCH *dispatch);
//将发送任务排入队列，返回1表示成功加入队列，返回0表示加入队列失败
extern uint8_t UART_Transition(UART_TRAN Uart_trans,UART_DISPATCH *dispatch);
extern void UART_Manage(UART_DISPATCH *dispatch);

extern void Serial_sent(uint8_t cmd,uint16_t addr,uint16_t data);
extern void UART2_Manage(void);

#endif /* end __UART_H */
/*****************************************************************************
**                            End Of File
******************************************************************************/
