#ifndef __MY_IIC__
#define __MY_IIC__

#include "stdint.h"

#define		R              1
#define		W              0

void IIC_Init(uint32_t i2c_periph);
void I2CStart(uint32_t i2c_periph);
void I2CStop(uint32_t i2c_periph);
void I2CAck(uint32_t i2c_periph);
void I2CNoAck(uint32_t i2c_periph);
void I2CSend_addr(uint32_t i2c_periph,uint8_t addr,uint8_t R_W) ;
void I2CSendByte(uint32_t i2c_periph,uint8_t SendByte) ;
uint8_t I2CReceiveByte(uint32_t i2c_periph);
void I2CReadSerial(uint32_t i2c_periph,uint8_t DeviceAddress, uint8_t Address, uint8_t length, uint8_t *ps);

#endif /* __RTC_H */
