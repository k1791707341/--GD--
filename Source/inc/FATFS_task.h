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
#ifndef __FATFS_TASK_H 
#define __FATFS_TASK_H
#include "sys.h"

#define MAX_RECORDS_PER_PAGE 25  // 每页显示记录数，可修改

extern void fat_fs_mount(void);
extern void pdf_export_task(void);
#endif /* end __UART_H */
/*****************************************************************************
**                            End Of File
******************************************************************************/
