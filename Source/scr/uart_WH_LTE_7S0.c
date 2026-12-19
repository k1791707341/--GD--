#include "uart_WH_LTE_7S0.h"
#include "main_para.h"
#include "param_init.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

char print_4G_buff[100];
char rec_4G_buff[100];
static uint8_t rec_cnt=0;

void UART4_INIT(void)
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
	
	usart_baudrate_set(UART4, 115200);//303ZE
	usart_parity_config(UART4,USART_PM_NONE);//无校验
	usart_word_length_set(UART4, USART_WL_8BIT);//8位数据
	usart_stop_bit_set(UART4, USART_STB_1BIT);//1位停止位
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
	uint8_t recvbyte;
	
	if(RESET != usart_interrupt_flag_get(UART4, USART_INT_FLAG_RBNE))
	{
		/* read one byte from the receive data register */
		recvbyte = (uint8_t)usart_data_receive(UART4);
		usart_interrupt_flag_clear(UART4, USART_INT_FLAG_RBNE);
		
		rec_4G_buff[rec_cnt]=recvbyte; 
		rec_cnt++;
	}
}


/*****************************************************************************
** Function name:		UARTSend
**
** Descriptions:		Send a block of data to the UART 0 port based
**						on the data length
**
** parameters:			portNum, buffer pointer, and data length
** Returned value:		None
** 
*****************************************************************************/
void UART4SendByte(uint8_t ch )
{
	usart_data_transmit(UART4, ch);
  while(RESET == usart_flag_get(UART4, USART_FLAG_TBE));
}

void UART4Send(uint8_t *BufferPtr, uint32_t Length )
{
	while ( Length != 0 )
  {
		UART4SendByte(*BufferPtr);
	  BufferPtr++;
	  Length--;
	}
}

void uart_4G_print(char *s)
{
	uint8_t delayx=0;

	while (*s) 
	{
		UART4SendByte(*s++);
	}
}


/******************************************************************************
**                            End Of File
******************************************************************************/
