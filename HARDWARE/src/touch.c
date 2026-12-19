#include "touch.h"
#include "main_para.h"
extern void delay_us(uint32_t nus);

//SPI写数据
//向触摸屏IC写入1byte数据    
//num:要写入的数据
uint16_t TP_Write_Byte(uint8_t num)    
{
	while (RESET == spi_i2s_flag_get(SPI0,SPI_FLAG_TBE));
	spi_i2s_data_transmit(SPI0,num);
	while(RESET == spi_i2s_flag_get(SPI0,SPI_FLAG_RBNE));
	return(spi_i2s_data_receive(SPI0));		
}

//SPI读数据 
//从触摸屏IC读取adc值
//CMD:指令
//返回值:读到的数据	   
uint16_t TP_Read_AD(uint8_t CMD)	  
{ 	 
	uint16_t x=0,y=0;
	
	Touch_CS(0);
	TP_Write_Byte(CMD);//发送命令字
	delay_us(6);//ADS7846的转换时间最长为6us
	x=TP_Write_Byte(0x00);
  y=TP_Write_Byte(0x00);
	x=(x<<8)|y;
	Touch_CS(1); 
	x = x>>3;

	return (x);
}

//读取一个坐标值(x或者y)
//连续读取READ_TIMES次数据,对这些数据升序排列,
//然后去掉最低和最高LOST_VAL个数,取平均值 
//xy:指令（CMD_RDX/CMD_RDY）
//返回值:读到的数据
#define READ_TIMES 10 	//读取次数
#define LOST_VAL 3	  	//丢弃值

uint16_t TP_Read_XOY(uint8_t xy)
{
	uint16_t i, j;
	uint16_t buf[READ_TIMES];
	uint16_t sum=0;
	uint16_t temp;
	for(i=0;i<READ_TIMES;i++)buf[i]=4095-TP_Read_AD(xy);		 		    
	for(i=0;i<READ_TIMES-1; i++)//排序
	{
		for(j=i+1;j<READ_TIMES;j++)
		{
			if(buf[i]>buf[j])//升序排列
			{
				temp=buf[i];
				buf[i]=buf[j];
				buf[j]=temp;
			}
		}
	}	  
	sum=0;
	for(i=LOST_VAL;i<READ_TIMES-LOST_VAL;i++)sum+=buf[i];
	temp=sum/(READ_TIMES-2*LOST_VAL);
	return temp;   
} 

//触摸屏初始化
//返回值:0,没有进行校准
//			 1,进行过校准
uint8_t TP_Init(void)
{
	spi_parameter_struct spi_init_struct;
	
	rcu_periph_clock_enable(RCU_GPIOA);
	rcu_periph_clock_enable(RCU_GPIOC);
	rcu_periph_clock_enable(RCU_SPI0);
	
	/* SPI0_SCK(PA5), SPI0_MISO(PA6) and SPI0_MOSI(PA7) GPIO pin configuration */
	gpio_init(GPIOA, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_5 | GPIO_PIN_6 |GPIO_PIN_7);
	gpio_bit_set(GPIOA, GPIO_PIN_5  | GPIO_PIN_6 |  GPIO_PIN_7);
	//gpio_init(GPIOA, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_6);
    /* SPI0_CS(PA4) GPIO pin configuration */
	gpio_init(GPIOA, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_4);
	
	/* chip select invalid*/
	gpio_bit_set(GPIOA, GPIO_PIN_4);
	
	gpio_init(GPIOC, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_4);

	 /* SPI0 parameter config */
	spi_init_struct.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
	spi_init_struct.device_mode          = SPI_MASTER;
	spi_init_struct.frame_size           = SPI_FRAMESIZE_8BIT;
	spi_init_struct.clock_polarity_phase = SPI_CK_PL_LOW_PH_1EDGE;
	spi_init_struct.nss                  = SPI_NSS_SOFT;
	spi_init_struct.prescale             = SPI_PSC_256 ;
	spi_init_struct.endian               = SPI_ENDIAN_MSB;
	spi_init(SPI0, &spi_init_struct);

    /* set crc polynomial */
	spi_crc_polynomial_set(SPI0,7);
    /* enable SPI0 */
	spi_enable(SPI0);
	
	return 1;
}
void get_touch_pos(void)
{
	int16_t z1_ad,z2_ad;

	z1_ad=TP_Read_XOY(0xB3);
	z2_ad=TP_Read_XOY(0xC3);
	disp_y_AD=TP_Read_XOY(0XD3);
	disp_x_AD=TP_Read_XOY(0X93);
	//未按下时z1_ad=4095，z2_ad=0，按下后 z1_ad逐步减小，z2_ad逐步增大
	if(z1_ad<=4060&&z2_ad>=80)
	{
		X_AD_val=disp_x_AD;
		Y_AD_val=disp_y_AD;
		flag_touch=1;
	}
	else
	{
		X_AD_val=0;
		Y_AD_val=0;
		flag_touch=0;
	}
}