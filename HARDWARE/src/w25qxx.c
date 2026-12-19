#include "w25qxx.h" 
extern void Delay_us(uint16_t time_us);
uint8_t id1=0, id2=0, id3=0;
uint16_t W25QXX_TYPE = W25Q64;	//默认是W25Q64

//4Kbytes为一个Sector
//16个扇区为1个Block
//W25Q128
//容量为16M字节,共有128个Block,4096个Sector 
//W25Q64
//容量为8M字节,每页256个字节，分2048个扇区，128个块，扇区大小4KB
//初始化SPI FLASH的IO口
void W25QXX_Init(void)
{
  spi_parameter_struct spi_init_struct;
	
	rcu_periph_clock_enable(RCU_GPIOB);
	rcu_periph_clock_enable(RCU_SPI1);
	
	// SCK (PB13) and MOSI (PB15) as AF push-pull:
	gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);
	// MISO (PB14) as input floating:
	//gpio_init(GPIOB, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_14);
	/* SPI1_SCK(PB13), SPI1_MISO(PB14) and SPI1_MOSI(PB15) GPIO pin configuration */
	//gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_13 | GPIO_PIN_14 |GPIO_PIN_15);
	gpio_bit_set(GPIOB, GPIO_PIN_13  | GPIO_PIN_14 |  GPIO_PIN_15);
	
	//gpio_init(GPIOA, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_6);
    /* SPI1_CS(PB12) GPIO pin configuration */
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_12);
	/* chip select invalid*/
	gpio_bit_set(GPIOB, GPIO_PIN_12);
	
	/* SPI1 parameter config */
	spi_init_struct.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
	spi_init_struct.device_mode          = SPI_MASTER;
	spi_init_struct.frame_size           = SPI_FRAMESIZE_8BIT;
	spi_init_struct.clock_polarity_phase = SPI_CK_PL_LOW_PH_1EDGE;
	spi_init_struct.nss                  = SPI_NSS_SOFT;
	spi_init_struct.prescale             = SPI_PSC_4 ;
	spi_init_struct.endian               = SPI_ENDIAN_MSB;
	spi_init(SPI1, &spi_init_struct);

    /* set crc polynomial */
	spi_crc_polynomial_set(SPI1,7);
    /* enable SPI0 */
	spi_enable(SPI1);
	
	//W25QXX_TYPE=W25QXX_ReadID();	//读取FLASH ID.
}
//SPI写数据
//向flash写入1byte数据    
//num:要写入的数据
uint16_t SPI1_ReadWriteByte(uint8_t num)    
{
	while (RESET == spi_i2s_flag_get(SPI1,SPI_FLAG_TBE));
	spi_i2s_data_transmit(SPI1,num);
	while(RESET == spi_i2s_flag_get(SPI1,SPI_FLAG_RBNE));
	return(spi_i2s_data_receive(SPI1));		
}

//读取W25QXX的状态寄存器
//BIT7  6   5   4   3   2   1   0
//SPR   RV  TB BP2 BP1 BP0 WEL BUSY
//SPR:默认0,状态寄存器保护位,配合WP使用
//TB,BP2,BP1,BP0:FLASH区域写保护设置
//WEL:写使能锁定
//BUSY:忙标记位(1,忙;0,空闲)
//默认:0x00
uint8_t W25QXX_ReadSR(void)   
{  
	uint8_t byte=0; 
  
	W25QXX_CS(0);                            //使能器件   
	SPI1_ReadWriteByte(W25X_ReadStatusReg);    //发送读取状态寄存器命令    
	byte=SPI1_ReadWriteByte(0Xff);             //读取一个字节  
	W25QXX_CS(1);                            //取消片选     
	return byte;   
} 
//写W25QXX状态寄存器
//只有SPR,TB,BP2,BP1,BP0(bit 7,5,4,3,2)可以写!!!
void W25QXX_Write_SR(uint8_t sr)   
{   
	W25QXX_CS(0);                            //使能器件   
	SPI1_ReadWriteByte(W25X_WriteStatusReg);   //发送写取状态寄存器命令    
	SPI1_ReadWriteByte(sr);               //写入一个字节  
	W25QXX_CS(1);                            //取消片选     	      
}   
//W25QXX写使能	
//将WEL置位   
void W25QXX_Write_Enable(void)   
{
	W25QXX_CS(0);                            //使能器件   
	SPI1_ReadWriteByte(W25X_WriteEnable);      //发送写使能  
	W25QXX_CS(1);                            //取消片选     	      
} 
//W25QXX写禁止	
//将WEL清零  
void W25QXX_Write_Disable(void)   
{  
	W25QXX_CS(0);                            //使能器件   
	SPI1_ReadWriteByte(W25X_WriteDisable);     //发送写禁止指令    
	W25QXX_CS(1);                            //取消片选     	      
} 		

//等待空闲
void W25QXX_Wait_Busy(void)   
{   
	while((W25QXX_ReadSR()&0x01)==0x01);   // 等待BUSY位清空
}  

//读取芯片ID
//返回值如下:				   
//0XEF13,表示芯片型号为W25Q80  
//0XEF14,表示芯片型号为W25Q16    
//0XEF15,表示芯片型号为W25Q32  
//0XEF16,表示芯片型号为W25Q64 
//0XEF17,表示芯片型号为W25Q128 	  
uint16_t W25QXX_ReadID(void)
{
//	uint16_t Temp = 0;	  
//	
//	W25QXX_CS(0);				    
//	SPI1_ReadWriteByte(0x90);//发送读取ID命令	    
//	SPI1_ReadWriteByte(0x00); 	    
//	SPI1_ReadWriteByte(0x00); 	    
//	SPI1_ReadWriteByte(0x00); 	 			   
//	Temp|=SPI1_ReadWriteByte(0xFF)<<8;  
//	Temp|=SPI1_ReadWriteByte(0xFF);	 
//	W25QXX_CS(1);				    
//	return Temp;
	//uint8_t id1=0, id2=0, id3=0;

    W25QXX_CS(0);
    SPI1_ReadWriteByte(0x9F); // JEDEC ID
    id1 = SPI1_ReadWriteByte(0xFF); // Manufacturer, e.g. 0xEF
    id2 = SPI1_ReadWriteByte(0xFF); // Memory type, e.g. 0x40
    id3 = SPI1_ReadWriteByte(0xFF); // Capacity, e.g. 0x17
    W25QXX_CS(1);

    // 你可以返回16位组合或者仅返回低16位；但打印时请用十六进制逐字节打印。
    // 例如返回 (id2<<8)|id3 以兼容旧代码:
    return (uint16_t)((id2<<8) | id3);
}   		    
//读取SPI FLASH  
//在指定地址开始读取指定长度的数据
//pBuffer:数据存储区
//ReadAddr:开始读取的地址(24bit)
//NumByteToRead:要读取的字节数(最大65535)
void W25QXX_Read(uint8_t* pBuffer,uint32_t ReadAddr,uint16_t NumByteToRead)   
{
 	uint16_t i;   										    
	W25QXX_CS(0);                            //使能器件   
	SPI1_ReadWriteByte(W25X_ReadData);         //发送读取命令   
	SPI1_ReadWriteByte((uint8_t)((ReadAddr)>>16));  //发送24bit地址    
	SPI1_ReadWriteByte((uint8_t)((ReadAddr)>>8));   
	SPI1_ReadWriteByte((uint8_t)ReadAddr);   
	for(i=0;i<NumByteToRead;i++)
	{ 
		pBuffer[i]=SPI1_ReadWriteByte(0XFF);   //循环读数  
	}
	W25QXX_CS(1);  				    	      
}
//SPI在一页(0~65535)内写入少于256个字节的数据
//在指定地址开始写入最大256字节的数据
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)
//NumByteToWrite:要写入的字节数(最大256),该数不应该超过该页的剩余字节数!!!	 
void W25QXX_Write_Page(uint8_t* pBuffer,uint32_t WriteAddr,uint16_t NumByteToWrite)
{
 	uint16_t i;  
	
	W25QXX_Write_Enable();                  //SET WEL 
	W25QXX_CS(0);                            //使能器件   
	SPI1_ReadWriteByte(W25X_PageProgram);      //发送写页命令   
  SPI1_ReadWriteByte((uint8_t)((WriteAddr)>>16)); //发送24bit地址    
  SPI1_ReadWriteByte((uint8_t)((WriteAddr)>>8));   
  SPI1_ReadWriteByte((uint8_t)WriteAddr);   
  for(i=0;i<NumByteToWrite;i++)
	{
		SPI1_ReadWriteByte(pBuffer[i]);//循环写数 
	}		
	W25QXX_CS(1);                            //取消片选 
	W25QXX_Wait_Busy();					   //等待写入结束
} 
//无检验写SPI FLASH 
//必须确保所写的地址范围内的数据全部为0XFF,否则在非0XFF处写入的数据将失败!
//具有自动换页功能 
//在指定地址开始写入指定长度的数据,但是要确保地址不越界!
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)
//NumByteToWrite:要写入的字节数(最大65535)
//CHECK OK
void W25QXX_Write_NoCheck(uint8_t* pBuffer,uint32_t WriteAddr,uint16_t NumByteToWrite)   
{ 			 		 
	uint16_t pageremain;	   
	pageremain=256-WriteAddr%256; //单页剩余的字节数		 	    
	if(NumByteToWrite<=pageremain)pageremain=NumByteToWrite;//不大于256个字节
	while(1)
	{	   
		W25QXX_Write_Page(pBuffer,WriteAddr,pageremain);
		if(NumByteToWrite==pageremain)break;//写入结束了
	 	else //NumByteToWrite>pageremain
		{
			pBuffer+=pageremain;
			WriteAddr+=pageremain;	

			NumByteToWrite-=pageremain;			  //减去已经写入了的字节数
			if(NumByteToWrite>256)pageremain=256; //一次可以写入256个字节
			else pageremain=NumByteToWrite; 	  //不够256个字节了
		}
	};	    
} 
//写SPI FLASH  
//在指定地址开始写入指定长度的数据
//该函数带擦除操作!
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)						
//NumByteToWrite:要写入的字节数(最大65535)    
uint8_t  W25QXX_BUF[4096];
void W25QXX_Write(uint8_t* pBuffer,uint32_t WriteAddr,uint16_t NumByteToWrite)   
{
	          
	uint32_t secpos;                    /* 扇区地址 */
	uint16_t secoff;                    /* 扇区内部偏移 */
	uint16_t secremain;                 /* 扇区剩余空间 */
	uint16_t i;

	secpos   = WriteAddr / 4096;        /* 4 kB 一扇区 */
	secoff   = WriteAddr % 4096;
	secremain= 4096 - secoff;

	if(NumByteToWrite <= secremain)
		secremain = NumByteToWrite;     /* 一次就能写完 */

	while(1)
	{
		/* 1. 先把整扇区读出来 */
		W25QXX_Read(W25QXX_BUF, secpos * 4096, 4096);

		/* 2. 校验是否全是 0xFF（决定是否必须擦除） */
		for(i = 0; i < secremain; i++)
		{
			if(W25QXX_BUF[secoff + i] != 0xFF)
				break;                  /* 需要擦除 */
		}

		if(i < secremain)               /* 需要擦除 */
		{
			W25QXX_Erase_Sector(secpos);/* 整扇区擦除成 0xFF */
			/* 把新数据合并到缓冲 */
			for(i = 0; i < secremain; i++)
				W25QXX_BUF[secoff + i] = pBuffer[i];
			/* 整扇区写回 */
			W25QXX_Write_NoCheck(W25QXX_BUF, secpos * 4096, 4096);
		}
		else                            /* 目标区域已经是 0xFF，直接写 */
		{
			W25QXX_Write_NoCheck(pBuffer, WriteAddr, secremain);
		}

		if(NumByteToWrite == secremain) /* 全部写完 */
			break;

		/* 未写完，准备下一个扇区 */
		secpos++;
		secoff    = 0;
		pBuffer  += secremain;
		WriteAddr+= secremain;
		NumByteToWrite -= secremain;
		if(NumByteToWrite > 4096)
			secremain = 4096;
		else
			secremain = NumByteToWrite;
	}
}
//擦除整个芯片		  
//等待时间超长...
void W25QXX_Erase_Chip(void)   
{                                   
	W25QXX_Write_Enable();                  //SET WEL 
	W25QXX_Wait_Busy();   
	W25QXX_CS(0);                            //使能器件   
	SPI1_ReadWriteByte(W25X_ChipErase);        //发送片擦除命令  
	W25QXX_CS(1);                            //取消片选     	      
	W25QXX_Wait_Busy();   				   //等待芯片擦除结束
}   
//擦除一个扇区
//Dst_Addr:扇区地址 根据实际容量设置
//擦除一个山区的最少时间:150ms
void W25QXX_Erase_Sector(uint32_t Dst_Addr)   
{
	//监视falsh擦除情况,测试用   
 //	printf("fe:%x\r\n",Dst_Addr);	  
	Dst_Addr*=4096;
	W25QXX_Write_Enable();                  //SET WEL 	 
	W25QXX_Wait_Busy();   
	W25QXX_CS(0);                            //使能器件   
	SPI1_ReadWriteByte(W25X_SectorErase);      //发送扇区擦除指令 
	SPI1_ReadWriteByte((uint8_t)((Dst_Addr)>>16));  //发送24bit地址    
	SPI1_ReadWriteByte((uint8_t)((Dst_Addr)>>8));   
	SPI1_ReadWriteByte((uint8_t)Dst_Addr);  
	W25QXX_CS(1);                            //取消片选     	      
	W25QXX_Wait_Busy();   				   //等待擦除完成
}

//进入掉电模式
void W25QXX_PowerDown(void)   
{
	W25QXX_CS(0);                            //使能器件   
	SPI1_ReadWriteByte(W25X_PowerDown);        //发送掉电命令  
	W25QXX_CS(1);                            //取消片选     	      
	Delay_us(3);                               //等待TPD  
}   
//唤醒
void W25QXX_WAKEUP(void)   
{
	W25QXX_CS(0);                            //使能器件   
	SPI1_ReadWriteByte(W25X_ReleasePowerDown);   //  send W25X_PowerDown command 0xAB    
	W25QXX_CS(1);                            //取消片选     	      
	Delay_us(3);                               //等待TRES1
}
