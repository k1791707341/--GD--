#include "SPI_AT25128.h"

void SpiDelay(unsigned int DelayCnt)
{
 unsigned int i;
 for(i=0;i<DelayCnt;i++);
}

void AT25128_GPIO_Init(void)
{
	rcu_periph_clock_enable(RCU_GPIOB);
	rcu_periph_clock_enable(RCU_SPI1);
	
	/* SPI2_SCK(PB13), SPI2_MISO(PB14) and SPI2_MOSI(PB15) GPIO pin configuration */
	gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_13 | GPIO_PIN_14 |GPIO_PIN_15);
	gpio_bit_set(GPIOB, GPIO_PIN_13  | GPIO_PIN_14 |  GPIO_PIN_15);

	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_12);
	/* chip select invalid*/
	gpio_bit_set(GPIOB, GPIO_PIN_12);
}

void AT25128_Init(void) 
{ 
	spi_parameter_struct spi_init_struct;
	
  AT25128_GPIO_Init();

	 /* SPI0 parameter config */
	spi_init_struct.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
	spi_init_struct.device_mode          = SPI_MASTER;
	spi_init_struct.frame_size           = SPI_FRAMESIZE_8BIT;
	spi_init_struct.clock_polarity_phase = SPI_CK_PL_LOW_PH_1EDGE;
	spi_init_struct.nss                  = SPI_NSS_SOFT;
	spi_init_struct.prescale             = SPI_PSC_256 ;
	spi_init_struct.endian               = SPI_ENDIAN_MSB;
	spi_init(SPI1, &spi_init_struct);

    /* set crc polynomial */
	spi_crc_polynomial_set(SPI1,7);
    /* enable SPI0 */
	spi_enable(SPI1);
}

unsigned char SPI1_WriteByte(unsigned char data) 
{ 
	unsigned char Data = 0; 

   //Wait until the transmit buffer is empty 
	while(spi_i2s_flag_get(SPI1,SPI_FLAG_TBE)==RESET); 
  // Send the byte  
	spi_i2s_data_transmit(SPI1,data); 

   //Wait until a data is received 
	while(spi_i2s_flag_get(SPI1,SPI_FLAG_RBNE)==RESET); 
  // Get the received data 
	Data = spi_i2s_data_receive(SPI1); 

  // Return the shifted data 
  return Data; 
}

 /*
uint8_t SPI1_WriteByte(char byte)
{
	uint8_t i; 
	uint8_t Temp=0x00;
    
	for (i = 0; i < 8; i++)
	{
       	EEPOM_CK(0);//sclk = 0;//先将时钟拉低
        if (byte&0x80)      
        {
          	EEPOM_MOSI(1); //    //mosi=1 
        }
        else
        {
           	EEPOM_MOSI(0);//     //smosi=0
        }
				
				SpiDelay(5);
        byte <<= 1;  
        EEPOM_CK(1);//sclk = 1; 拉高时钟

        Temp <<=1;    
        if(EEPOM_MISO)//读到1时
        {
            Temp++;  //置1  即向右移动一位同时加1   因上边有<<=1
        }
        EEPOM_CK(0);//sclk = 0;//   拉低时钟 
 	}
 
    return Temp;  
}  
*/

uint8_t spi_eeprom_readstatus(void)
{
	uint8_t status;

	EEPOM_CS(0);

	SPI1_WriteByte(0x05);
	status=SPI1_WriteByte(0xff);

	EEPOM_CS(1);

 	SpiDelay(10);
	return(status);
} 

void spi_eeprom_read(uint8_t* pBuffer,uint16_t addr,uint8_t num)
{
	uint8_t i;
	uint8_t page,offaddr,left_num;

	page=addr/64;
	offaddr=addr%64;
	left_num=64-offaddr;

	while((spi_eeprom_readstatus()&0x01));
 	
	if(num<=left_num)
	{
		EEPOM_CS(0);
	
		SPI1_WriteByte(0x03);
		SPI1_WriteByte(addr>>8);
		SPI1_WriteByte(addr&0xff);
	
		for(i=0;i<num;i++)
		{
			*pBuffer=SPI1_WriteByte(0xff);
			pBuffer++;
		}
	
		EEPOM_CS(1); 
		SpiDelay(10);
	}
	 else
	 {
	 	EEPOM_CS(0);
	
		SPI1_WriteByte(0x03);
		SPI1_WriteByte(addr>>8);
		SPI1_WriteByte(addr&0xff);
	
		for(i=0;i<left_num;i++)
		{
		   *pBuffer=SPI1_WriteByte(0xff);
			pBuffer++;
		}
	
	    EEPOM_CS(1); 
		SpiDelay(10);

	 	addr=(page+1)*64;

		EEPOM_CS(0);
	
		SPI1_WriteByte(0x03);
		SPI1_WriteByte(addr>>8);
		SPI1_WriteByte(addr&0xff);
	
		for(i=0;i<(num-left_num);i++)
		{
			*pBuffer=SPI1_WriteByte(0xff);
			pBuffer++;	
		}
	
	    EEPOM_CS(1); 
		SpiDelay(10);	 
	 }
}

void spi_eeprom_write(uint8_t* pBuffer,uint16_t addr,uint8_t num)
{
	uint8_t i;

	uint8_t page,offaddr,left_num;

	page=addr/64;
	offaddr=addr%64;
	left_num=64-offaddr;

	if(num<=left_num)
	{
	  	while((spi_eeprom_readstatus()&0x01));

		EEPOM_CS(0);
		SPI1_WriteByte(0x06);
	    EEPOM_CS(1);
		 
	 	SpiDelay(10);
	
		EEPOM_CS(0);
	
		SPI1_WriteByte(0x02);
		SPI1_WriteByte(addr>>8);
		SPI1_WriteByte(addr&0xff);
	
		for(i=0;i<num;i++)
		{
			SPI1_WriteByte(*pBuffer);
			pBuffer++;	
		}
	
	    EEPOM_CS(1);
		SpiDelay(10);
	}
	else
	{
		while((spi_eeprom_readstatus()&0x01));

		EEPOM_CS(0);
		SPI1_WriteByte(0x06);
	    EEPOM_CS(1);
		 
	 	SpiDelay(10);
	
		EEPOM_CS(0);
	
		SPI1_WriteByte(0x02);
		SPI1_WriteByte(addr>>8);
		SPI1_WriteByte(addr&0xff);
	
		for(i=0;i<left_num;i++)
		{
			SPI1_WriteByte(*pBuffer);
			pBuffer++;	
		}
	
	    EEPOM_CS(1);
		SpiDelay(10);
		
		addr=(page+1)*64;
		
		while((spi_eeprom_readstatus()&0x01));

		EEPOM_CS(0);
		SPI1_WriteByte(0x06);
	    EEPOM_CS(1);
		 
	 	SpiDelay(10);
	
		EEPOM_CS(0);
	
		SPI1_WriteByte(0x02);																
		SPI1_WriteByte(addr>>8);
		SPI1_WriteByte(addr&0xff);
	
		for(i=0;i<(num-left_num);i++)
		{
			SPI1_WriteByte(*pBuffer);
			pBuffer++;	
		}
	
	    EEPOM_CS(1);
		SpiDelay(10);	
	} 
}
