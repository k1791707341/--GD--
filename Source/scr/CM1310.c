#include "CM1310.h"

static void _delay(volatile uint32_t n);
static void _delay_us(volatile uint32_t n);
static void _delay_ms(volatile uint32_t n);
static uint8_t sspi_send_recv(uint8_t data);
volatile uint8_t test_data;

static void sspi_init(void)
{
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_GPIOE);
    rcu_periph_clock_enable(RCU_GPIOF);
    gpio_init(CM_SSPI_NSS_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, CM_SSPI_NSS_PIN);
    gpio_init(CM_SSPI_SCK_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, CM_SSPI_SCK_PIN);
    gpio_init(CM_SSPI_SDI_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, CM_SSPI_SDI_PIN);
    gpio_init(CM_SSPI_SDO_PORT, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, CM_SSPI_SDO_PIN);
    gpio_init(CM_DATA_RDY_PORT, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, CM_DATA_RDY_PIN);

    // CD405
    gpio_init(CTRL_PT1_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, CTRL_PT1_PIN);
    gpio_init(CTRL_PT2_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, CTRL_PT2_PIN);

    CM_SSPI_NSS(SET);
    CM_SSPI_SCK(RESET); // SPI_MODE_1 CPOL=0 CPHA=1
    _delay_ms(1);
    CM_SSPI_NSS(RESET);
    _delay_ms(1);
    sspi_send_recv(CM_CMD_RESET);
    _delay_ms(2);
    CM_SSPI_NSS(SET);
    _delay_ms(1);
    //    cm1310_write(CM_REG_CONFIG1, 0x04); // 20SPS(50ms)
    //    cm1310_write(CM_REG_CONFIG1, 0x24); // 45SPS(22ms)
    cm1310_write(CM_REG_CONFIG1, 0xC0); // 100SPS  单次模式
    test_data = cm1310_read(CM_REG_CONFIG1);
    cm1310_write(CM_REG_CONFIG2, 0x00);
}

static void _delay(volatile uint32_t n)
{
    while (n--)
    {
        __asm volatile("");
    }
}

static void _delay_us(volatile uint32_t n)
{
    while (n--)
    {
        _delay(56);
    }
}

void _delay_ms(volatile uint32_t n)
{
    while (n--)
    {
        _delay(56000);
    }
}

static uint8_t sspi_send_recv(uint8_t data)
{
    uint8_t recv = 0;

    for (int i = 0; i < 8; ++i)
    {
        if (data & 0x80)
        {
            CM_SSPI_SDI(SET);
        }
        else
        {
            CM_SSPI_SDI(RESET);
        }

        data <<= 1;
        _delay(100);
        CM_SSPI_SCK(SET);
        _delay_us(4);
        recv <<= 1;

        if (CM_SSPI_SDO)
        {
            recv |= 0x01;
        }

        CM_SSPI_SCK(RESET);
        _delay_us(4);
    }

    return recv;
}

void cm1310_init()
{
    sspi_init();
}

void cm1310_write(uint8_t addr, uint8_t val)
{
    CM_SSPI_NSS(RESET);
    sspi_send_recv(CM_CMD_WREG | (addr << 2));
    sspi_send_recv(val);
    CM_SSPI_NSS(SET);
}

uint8_t cm1310_read(uint8_t addr)
{
    uint8_t val;
    CM_SSPI_NSS(RESET);
    sspi_send_recv(CM_CMD_RREG | (addr << 2));
    val = sspi_send_recv(0xFF);
    CM_SSPI_NSS(SET);
    return val;
}

int32_t cm1310_read_channel_data(uint8_t channel, uint32_t timeout)
{
    uint8_t config0_val = 0;
    int32_t raw_data = 0;
    uint8_t data_bytes[3] = {0};

    if (channel == CM_CHANNEL_TEMP_ADC1)
    {
        // AINP=AIN0, AINN=AIN1, Gain=1, PGA Bypassed
        config0_val = 0x01; // MUX=0000, GAIN=000, PGA_BYPASS=1
    }
    else // CM_CHANNEL_TEMP_ADC2
    {
        // AINP=AIN2, AINN=AVSS, Gain=1, PGA Bypassed
        config0_val = 0x51; // MUX=0101, GAIN=000, PGA_BYPASS=1

        // if (num == 1)
        //     config0_val = 0x01; // MUX=0000, GAIN=000, PGA_BYPASS=1
    }

    cm1310_write(CM_REG_CONFIG0, config0_val);
    _delay_ms(1); // 等待配置写入（非必要）
    // 启动单次转换
    CM_SSPI_NSS(RESET);
    sspi_send_recv(CM_CMD_START_SYNC);
    CM_SSPI_NSS(SET);

    _delay_ms(1);

    // 等待数据就绪 (_DRDY引脚变低)
    uint32_t wait_count = 0;
    while (CM_DATA_RDY)
    {
        _delay_us(10); // 每次循环延时 10us，避免死循环空跑
        wait_count++;
        if (wait_count > timeout)
        {
            return 0xFFFFFFFF; // 超时退出
        }
    }

    // 读取数据
    CM_SSPI_NSS(RESET);
    // 在提供SCLK接收数据前，先发送 RDATA 命令
    sspi_send_recv(CM_CMD_RDATA);
    _delay_us(5);
    // 接收24位数据
    data_bytes[0] = sspi_send_recv(0xFF); // MSB
    data_bytes[1] = sspi_send_recv(0xFF); // MID
    data_bytes[2] = sspi_send_recv(0xFF); // LSB
    CM_SSPI_NSS(SET);
    // 组合数据为32位有符号数
    raw_data = (int32_t)data_bytes[0] << 24 | (int32_t)data_bytes[1] << 16 | (int32_t)data_bytes[2] << 8;
    raw_data /= 256; // 算术右移，保持符号位
    return raw_data;
}
