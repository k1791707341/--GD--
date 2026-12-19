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
#ifndef __UART_PRINT_H 
#define __UART_PRINT_H
#include "sys.h"
#include "uart.h"
#include <stdio.h>

// 寄存器地址
enum M_REG_ADDR{
	M0001=0x0001,M0002,M0003,M0004,M0005,M0006,M0007,M0008,M0009,M000A,M000B,M000C,M000D,M000E,M000F,
	
	M0100=0x0100,M0101,M0102,M0103,M0104,M0105,M0106,M0107,M0108,M0109,M010A,M010B,M010C,M010D,M010E,M010F,
	
	M0200=0x0200,M0201,M0202,M0203,M0204,M0205,M0206,M0207,M0208,M0209,M020A,M020B,M020C,M020D,M020E,M020F,
	
	M0300=0x0300,M0301,M0302,M0303,M0304,M0305,M0306,M0307,M0308,M0309,M030A,M030B,M030C,M030D,M030E,M030F,
	
	M0800=0x0800,M0801,
};

typedef struct{
	uint16_t M_spd_s,
	M_hour_s,
	M_min_s,
	M_sec_s,
	M_temp_s,
	flag_light,
	flag_steril;
	uint16_t M_state_m,
	M_speed_m,
	M_temp_m,
	M_hour_run,
	M_min_run,
	M_sec_run,
	temp_rate,
	M_error,
	M_lock_state,
	M_temp_state;
	
	uint16_t M_run_cmd;
}UART_PARAM;

extern void UART3_INIT(void);
extern void dispatch_m_init(UART_DISPATCH *dispatch);
extern void UART_M_Manage(UART_DISPATCH *dispatch);
extern UART_PARAM uart_param;
int fputc(int ch, FILE *f);
int fgetc(FILE *f);

#endif /* end __UART_H */
/*****************************************************************************
**                            End Of File
******************************************************************************/
