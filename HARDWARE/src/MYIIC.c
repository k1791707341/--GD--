#include "gd32f30x.h"
#include "MYIIC.h"
//////////////////////////////////////////////////////////////////////////////////	 
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//ALIENTEK STM32F407开发板
//24CXX 驱动代码	   
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
//创建日期:2014/7/16
//版本：V1.0
//版权所有，盗版必究。
//Copyright(C) 广州市星翼电子科技有限公司 2014-2024
//All rights reserved									  
////////////////////////////////////////////////////////////////////////////////// 	

//初始化IIC接口
void IIC_Init(uint32_t i2c_periph)
{
		/* reset I2C */
	i2c_deinit(i2c_periph);
	/* configure I2C clock */
	i2c_clock_config(i2c_periph, 100000, I2C_DTCY_2);
	/* configure I2C address */
	i2c_mode_addr_config(i2c_periph, I2C_I2CMODE_ENABLE, I2C_ADDFORMAT_7BITS, 0x82);
		/* enable I2C */
	i2c_enable(i2c_periph);
	/* whether or not to send an ACK */
	i2c_ack_config(i2c_periph, I2C_ACK_ENABLE);
	/* configure I2C POAP position */
	i2c_ackpos_config(i2c_periph, I2C_ACKPOS_CURRENT);
}

void I2CStart(uint32_t i2c_periph)
{
  /* generate a START condition on I2C bus */
	i2c_start_on_bus(i2c_periph);
	/* wait until SBSEND bit is set */
	while(!i2c_flag_get(i2c_periph, I2C_FLAG_SBSEND));
}

void I2CStop(uint32_t i2c_periph)
{
/* generate a STOP condition on I2C bus */
	i2c_stop_on_bus(i2c_periph);
	while(I2C_CTL0(i2c_periph)&0x0200);
}

void I2CAck(uint32_t i2c_periph)
{
  i2c_ack_config(i2c_periph, I2C_ACK_ENABLE);
}

void I2CNoAck(uint32_t i2c_periph)
{
	/* whether or not to send an ACK */
	while(!i2c_flag_get(i2c_periph, I2C_FLAG_BTC));
	i2c_ack_config(i2c_periph, I2C_ACK_DISABLE);
}

void I2CSend_addr(uint32_t i2c_periph,uint8_t addr,uint8_t R_W) 
{
	if(R_W==R)
	{
			/* send slave address to I2C bus */
		i2c_master_addressing(i2c_periph, addr, I2C_RECEIVER);
	}
	else
	{
			/* send slave address to I2C bus */
		i2c_master_addressing(i2c_periph, addr, I2C_TRANSMITTER);
	}
	while(!i2c_flag_get(i2c_periph, I2C_FLAG_ADDSEND));
		/* clear ADDSEND bit */
	i2c_flag_clear(i2c_periph, I2C_FLAG_ADDSEND);
}

void I2CSendByte(uint32_t i2c_periph,uint8_t SendByte) 
{
	while(!i2c_flag_get(i2c_periph, I2C_FLAG_TBE));
	/* I2C transmit data function */
	i2c_data_transmit(i2c_periph, SendByte);
}

uint8_t I2CReceiveByte(uint32_t i2c_periph)
{
		while(!i2c_flag_get(i2c_periph, I2C_FLAG_RBNE));
    return i2c_data_receive(i2c_periph);   
}

void I2CReadSerial(uint32_t i2c_periph,uint8_t DeviceAddress, uint8_t Address, uint8_t length, uint8_t *ps)
{
		if(length==2)
		{
			/* send a NACK for the next data byte which will be received into the shift register */
			i2c_ackpos_config(i2c_periph, I2C_ACKPOS_NEXT);
		}
		 /* wait until I2C bus is idle */
    while(i2c_flag_get(i2c_periph, I2C_FLAG_I2CBSY));
		I2CStart(i2c_periph);
		I2CSend_addr(i2c_periph,DeviceAddress,W);
		I2CSendByte(i2c_periph,Address);
		while(!i2c_flag_get(i2c_periph, I2C_FLAG_BTC));
		I2CStart(i2c_periph);
		 /* send slave address to I2C bus */
    i2c_master_addressing(i2c_periph, DeviceAddress, I2C_RECEIVER);
		if(length<3)
		{
			 /* disable ACK before clearing ADDSEND bit */
			i2c_ack_config(i2c_periph, I2C_ACK_DISABLE);
		}
		/* wait until ADDSEND bit is set */
    while(!i2c_flag_get(i2c_periph, I2C_FLAG_ADDSEND));
    /* clear ADDSEND bit */
    i2c_flag_clear(i2c_periph, I2C_FLAG_ADDSEND);
		while(length)
		{
			if(length==3)
			{
				I2CNoAck(i2c_periph);
			}
			*ps = I2CReceiveByte(i2c_periph);
			ps++;
			length--;
		}
		I2CStop(i2c_periph);
		i2c_ackpos_config(i2c_periph, I2C_ACKPOS_CURRENT);
    /* enable acknowledge */
    i2c_ack_config(i2c_periph, I2C_ACK_ENABLE);
}







