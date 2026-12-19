#ifndef __GD_CAN_0
#define __GD_CAN_0

#include "stdint.h"
#include "gd32f30x.h"

#define MasterCanID		0x01
#define SlaveCanID		0xB1
#define SlavePT100ID		0xB4

/* select CAN baudrate */
/* 1MBps */
//#define CAN_BAUDRATE  1000
/* 500kBps */
 #define CAN_BAUDRATE  500  
/* 250kBps */
/* #define CAN_BAUDRATE  250 */
/* 125kBps */
/* #define CAN_BAUDRATE  125 */
/* 100kBps */ 
/* #define CAN_BAUDRATE  100 */
/* 50kBps */ 
/* #define CAN_BAUDRATE  50 */
/* 20kBps */ 
/* #define CAN_BAUDRATE  20 */

#define P01	(0x01)
#define P02	(0x02)
#define P03	(0x03)
#define P04	(0x04)
#define P05	(0x05)

#define P09	(0x09)
#define P0A	(0x0A)
#define P0B	(0x0B)
#define P0C	(0x0C)
#define P0D	(0x0D)

#define P12	(0x12)
#define P13	(0x13)
#define P14	(0x14)
#define P15	(0x15)
#define P16	(0x16)
#define P17	(0x17)
#define P18	(0x18)

#define P1F	(0x1F)

#define P20	(0x20)
#define P21	(0x21)
#define P22	(0x22)
#define P23	(0x23)
#define P24	(0x24)
#define P25	(0x25)
#define P26	(0x26)
#define P27	(0x27)
#define P28	(0x28)
#define P29	(0x29)
#define P2A	(0x2A)


typedef enum{  
	U_VALUE = 0,	//数值型
	U_ASCII = 1,	//字符型
}VAL_TYPE;//数据类型

typedef struct{
	uint8_t reg_addr;	//从机寄存器地址
	VAL_TYPE types;		//类型，0：数值型，1：字符型
	uint16_t *value;	//数值型
	uint8_t byte_num;//占用字节数
}CAN_VALUE;

typedef struct{
	uint16_t ic_state;//写卡状态
	uint16_t run_state;
	uint16_t detect_state;//检测卡片状态
	
	uint16_t balance_state;
	uint16_t v_measure;
}CAN_PARAM;

extern void CAN0_config(void);//CAN初始化
extern uint8_t Can_Send_Msg(uint8_t *msg,uint8_t Length);                   //发送数据
extern void CAN_Transition(uint8_t cmd,uint8_t addr);
extern void CAN_Transmit(void);
extern void CAN0_PROC(void);

#endif
