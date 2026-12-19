#ifndef __CM1310_H__
#define __CM1310_H__

/*
 * NSS---PA10---SPI1_NSS
 * SCK---PA9 ---SPI1_SCK
 * SDO---PA6 ---SPI1_MISO
 * SDI---PA7 ---SPI1_MOSI
 * RDY---PC3 ---DATA_READY
 */

#include "system_define.h"



#define CM_SSPI_NSS_PORT GPIOF
#define CM_SSPI_NSS_PIN  GPIO_PIN_1

#define CM_SSPI_SCK_PORT GPIOF
#define CM_SSPI_SCK_PIN  GPIO_PIN_0

#define CM_SSPI_SDO_PORT GPIOC
#define CM_SSPI_SDO_PIN  GPIO_PIN_13

#define CM_SSPI_SDI_PORT GPIOE
#define CM_SSPI_SDI_PIN  GPIO_PIN_6

#define CM_DATA_RDY_PORT GPIOC
#define CM_DATA_RDY_PIN  GPIO_PIN_15



// 指令
#define CM_CMD_RESET               0x06    // 复位 ADC
#define CM_CMD_START_SYNC          0x08    // 启动／停止 转换
#define CM_CMD_POWERDOWN           0x02    // 掉电
#define CM_CMD_RDATA               0x10    // 读取数据
#define CM_CMD_RREG                0x20    // 读寄存器
#define CM_CMD_WREG                0x40    // 写寄存器

// 寄存器地址
#define CM_REG_CONFIG0             0x00
#define CM_REG_CONFIG1             0x01
#define CM_REG_CONFIG2             0x02
#define CM_REG_CONFIG3             0x03

// 通道编号定义
#define CM_CHANNEL_TEMP_ADC1        0  // AIN0-AIN1
#define CM_CHANNEL_TEMP_ADC2        1  // AIN2-AIN3

// CM_SSPI_NSS
#define CM_SSPI_NSS(bit_set_val) do {\
    if (bit_set_val) {\
        gpio_bit_set(CM_SSPI_NSS_PORT, CM_SSPI_NSS_PIN);\
    } else {\
        gpio_bit_reset(CM_SSPI_NSS_PORT, CM_SSPI_NSS_PIN);\
    }\
} while (0)
// CM_SSPI_SCK
#define CM_SSPI_SCK(bit_set_val) do {\
    if (bit_set_val) {\
        gpio_bit_set(CM_SSPI_SCK_PORT, CM_SSPI_SCK_PIN);\
    } else {\
        gpio_bit_reset(CM_SSPI_SCK_PORT, CM_SSPI_SCK_PIN);\
    }\
} while (0)
// CM_SSPI_SDO
#define CM_SSPI_SDO (gpio_input_bit_get(CM_SSPI_SDO_PORT, CM_SSPI_SDO_PIN))
// CM_SSPI_SDI
#define CM_SSPI_SDI(bit_set_val) do {\
    if (bit_set_val) {\
        gpio_bit_set(CM_SSPI_SDI_PORT, CM_SSPI_SDI_PIN);\
    } else {\
        gpio_bit_reset(CM_SSPI_SDI_PORT, CM_SSPI_SDI_PIN);\
    }\
} while (0)

// CM_DATA_RDY
#define CM_DATA_RDY (gpio_input_bit_get(CM_DATA_RDY_PORT, CM_DATA_RDY_PIN))


void _delay_ms(volatile uint32_t n);
void cm1310_init(void);
void cm1310_write(uint8_t addr, uint8_t val);
uint8_t cm1310_read(uint8_t addr);
int32_t cm1310_read_channel_data(uint8_t channel, uint32_t timeout);
//int32_t cm1310_read_channel_data(uint8_t channel, uint32_t timeout ,uint8_t num);


#endif
