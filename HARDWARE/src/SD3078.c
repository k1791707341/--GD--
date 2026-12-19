#include "SD3078.h"
#include "24cxx.h"
/*********************************************
 * 函数名：IIC_Init
 * 描  述：I2C端口初始化
 * 输  入：无
 * 输  出：无
 ********************************************/
void SD3078_Init(void)
{
	    /* enable GPIO clock */
	rcu_periph_clock_enable(RCU_GPIOB);

    /* enable I2C0 clock */
	rcu_periph_clock_enable(RCU_I2C0);

	gpio_init(GPIOB, GPIO_MODE_AF_OD, GPIO_OSPEED_50MHZ,GPIO_PIN_6 | GPIO_PIN_7);
	
	/* reset I2C */
	i2c_deinit(I2C0);
	/* configure I2C clock */
	i2c_clock_config(I2C0, 100000, I2C_DTCY_2);
	/* configure I2C address */
	i2c_mode_addr_config(I2C0, I2C_I2CMODE_ENABLE, I2C_ADDFORMAT_7BITS, 0x82);
		/* enable I2C */
	i2c_enable(I2C0);
	/* whether or not to send an ACK */
	i2c_ack_config(I2C0, I2C_ACK_ENABLE);
	/* configure I2C POAP position */
	i2c_ackpos_config(I2C0, I2C_ACKPOS_CURRENT);
	

}

/*********************************************
 * 函数名：I2CStart
 * 描  述：开启I2C总线
 * 输  入：无
 * 输  出：TRUE:操作成功，FALSE:操作失败
 ********************************************/
static void I2CStart(void)
{
  /* generate a START condition on I2C bus */
	i2c_start_on_bus(I2C0);
	/* wait until SBSEND bit is set */
	while(!i2c_flag_get(I2C0, I2C_FLAG_SBSEND));
}

/*********************************************
 * 函数名：I2CStop
 * 描  述：释放I2C总线
 * 输  入：无
 * 输  出：无
 ********************************************/
static void I2CStop(void)
{
/* generate a STOP condition on I2C bus */
	i2c_stop_on_bus(I2C0);
	while(I2C_CTL0(I2C0)&0x0200);
}

/*********************************************
 * 函数名：I2CAck
 * 描  述：接受字节后自动发送ASK
 * 输  入：无
 * 输  出：无
 ********************************************/
static void I2CAck(void)
{
  i2c_ack_config(I2C0, I2C_ACK_ENABLE);
}

/*********************************************
 * 函数名：I2CNoAck
 * 描  述：在下一个接受字节完成后发送NOASK.
 * 输  入：无
 * 输  出：无
 ********************************************/
static void I2CNoAck(void)
{
	/* whether or not to send an ACK */
	while(!i2c_flag_get(I2C0, I2C_FLAG_BTC));
	i2c_ack_config(I2C0, I2C_ACK_DISABLE);
}
/*********************************************
 * 函数名：I2CSend_addr
 * 描  述：MCU发送从机地址
 * 输  入：无
 * 输  出：无
 ********************************************/
static void I2CSend_addr(uint8_t addr,uint8_t R_W) //读取少于3个字节属于特殊情况，该函数不能使用
{
		if(R_W==R)
		{
			/* send slave address to I2C bus */
			i2c_master_addressing(I2C0, addr, I2C_RECEIVER);
		}
		else
		{
			/* send slave address to I2C bus */
			i2c_master_addressing(I2C0, addr, I2C_TRANSMITTER);
		}
		while(!i2c_flag_get(I2C0, I2C_FLAG_ADDSEND));
		/* clear ADDSEND bit */
			i2c_flag_clear(I2C0, I2C_FLAG_ADDSEND);
}


/*********************************************
 * 函数名：I2CSendByte
 * 描  述：MCU发送一个字节
 * 输  入：无
 * 输  出：无
 ********************************************/
static void I2CSendByte(uint8_t SendByte) 
{
	while(!i2c_flag_get(I2C0, I2C_FLAG_TBE));
	/* I2C transmit data function */
	i2c_data_transmit(I2C0, SendByte);
}

/*********************************************
 * 函数名：I2CReceiveByte
 * 描  述：MCU读入一个字节
 * 输  入：无
 * 输  出：ReceiveByte
 ********************************************/
static uint8_t I2CReceiveByte(void)
{
		while(!i2c_flag_get(I2C0, I2C_FLAG_RBNE));
    return i2c_data_receive(I2C0);   
}


/*********************************************
 * 函数名     ：I2CReadSerial
 * 描  述     ：I2C在指定地址读一字节数据
 * Device_Addr：I2C设备地址
 * Address    ：内部地址
 * length     ：字节长度
 * ps         ：缓存区指针
 * 输出       ：TRUE 成功，FALSE 失败
 ********************************************/	
void I2CReadSerial(uint8_t DeviceAddress, uint8_t Address, uint8_t length, uint8_t *ps)
{
		if(length==2)
		{
			/* send a NACK for the next data byte which will be received into the shift register */
			i2c_ackpos_config(I2C0, I2C_ACKPOS_NEXT);
		}
		 /* wait until I2C bus is idle */
    while(i2c_flag_get(I2C0, I2C_FLAG_I2CBSY));
		I2CStart();
		I2CSend_addr(DeviceAddress,W);
		I2CSendByte(Address);
		while(!i2c_flag_get(I2C0, I2C_FLAG_BTC));
		I2CStart();
		 /* send slave address to I2C bus */
    i2c_master_addressing(I2C0, DeviceAddress, I2C_RECEIVER);
		if(length<3)
		{
			 /* disable ACK before clearing ADDSEND bit */
			i2c_ack_config(I2C0, I2C_ACK_DISABLE);
		}
		/* wait until ADDSEND bit is set */
    while(!i2c_flag_get(I2C0, I2C_FLAG_ADDSEND));
    /* clear ADDSEND bit */
    i2c_flag_clear(I2C0, I2C_FLAG_ADDSEND);
		while(length)
		{
			if(length==3)
			{
				I2CNoAck();
			}
			*ps = I2CReceiveByte();
			ps++;
			length--;
		}
		I2CStop();
		i2c_ackpos_config(I2C0, I2C_ACKPOS_CURRENT);
    /* enable acknowledge */
    i2c_ack_config(I2C0, I2C_ACK_ENABLE);

}

/*********************************************
 * 函数名：WriteRTC_Enable
 * 描  述：RTC写允许程序
 * 输  入：无
 * 输  出：TRUE:操作成功，FALSE:操作失败
 ********************************************/
void WriteRTC_Enable(void)
{
    I2CStart();
    I2CSend_addr(RTC_Address,W);
    I2CSendByte(CTR2);      
    I2CSendByte(0x80);//置WRTC1=1  
		while(!i2c_flag_get(I2C0, I2C_FLAG_BTC));
    I2CStop(); 
										
    I2CStart();
    I2CSend_addr(RTC_Address,W);
    I2CSendByte(CTR1);
    I2CSendByte(0x84);//置WRTC2,WRTC3=1    
		while(!i2c_flag_get(I2C0, I2C_FLAG_BTC));
    I2CStop(); 
}

/*********************************************
 * 函数名：WriteRTC_Disable
 * 描  述：RTC写禁止程序
 * 输  入：无
 * 输  出：TRUE:操作成功，FALSE:操作失败
 ********************************************/
void WriteRTC_Disable(void)
{
    I2CStart();
    I2CSend_addr(RTC_Address,W);
    I2CSendByte(CTR1);//设置写地址0FH      
    I2CSendByte(0x0) ;//置WRTC2,WRTC3=0      
    I2CSendByte(0x0) ;//置WRTC1=0(10H地址)      
    while(!i2c_flag_get(I2C0, I2C_FLAG_BTC));
    I2CStop(); 
}

//十进制转BCD码
unsigned char HEX16toBCD(unsigned char data) 
{
	unsigned char dat1,dat2;
		
	dat1=data;
	dat2=dat1/10;//数据进制转换
	dat1=dat1%10;//十六进制转十进制
	dat1=dat1+dat2*16;
	return (dat1);
}

//BCD码转十进制
unsigned char BCDtoHEX16(unsigned char data) 
{
	unsigned char dat1,dat2;
		
	dat1=data;
	dat2=dat1/16;//数据进制转换
	dat1=dat1%16;//十六进制转十进制
	dat1=dat1+dat2*10;
		
	return(dat1);
}

/*********************************************
 * 函数名：RTC_WriteDate
 * 描  述：写RTC实时数据寄存器
 * 输  入：时间结构体指针
 * 输  出：TRUE:操作成功，FALSE:操作失败
 ********************************************/
void RTC_WriteDate(Time_Def	*psRTC)	//写时间操作要求一次对实时时间寄存器(00H~06H)依次写入，
{                               //不可以单独对7个时间数据中的某一位进行写操作,否则可能会引起时间数据的错误进位. 
                                //要修改其中某一个数据 , 应一次性写入全部 7 个实时时钟数据.
		/* wait until I2C bus is idle */
    while(i2c_flag_get(I2C0, I2C_FLAG_I2CBSY));
	
		WriteRTC_Enable();				//使能，开锁
		I2CStart();
		I2CSend_addr(RTC_Address,W);
		I2CSendByte(0);			//设置写起始地址      

		I2CSendByte(HEX16toBCD(psRTC->sec));		//second     

		I2CSendByte(HEX16toBCD(psRTC->minute));		//minute      

		I2CSendByte(HEX16toBCD(psRTC->hour)|0x80);//hour ,同时设置小时寄存器最高位（0：为12小时制，1：为24小时制）

		I2CSendByte(HEX16toBCD(psRTC->week));		//week      

		I2CSendByte(HEX16toBCD(psRTC->day));		//day      

		I2CSendByte(HEX16toBCD(psRTC->month));		//month      

		I2CSendByte(HEX16toBCD(psRTC->year));		//year      
		 while(!i2c_flag_get(I2C0, I2C_FLAG_BTC));
		I2CStop();
		WriteRTC_Disable();				//关锁
}

/*********************************************
 * 函数名：RTC_ReadDate
 * 描  述：读RTC实时数据寄存器
 * 输  入：时间结构体指针
 * 输  出：TRUE:操作成功，FALSE:操作失败
 ********************************************/
void RTC_ReadDate(Time_Def	*psRTC)
{
		AT24CXX_Init();
	  /* wait until I2C bus is idle */
    while(i2c_flag_get(I2C0, I2C_FLAG_I2CBSY));
		I2CStart();
		I2CSend_addr(RTC_Address,W);
		I2CSendByte(0);
		while(!i2c_flag_get(I2C0, I2C_FLAG_BTC));
		I2CStart();	
		I2CSend_addr(RTC_Address,R);
		psRTC->sec=BCDtoHEX16(I2CReceiveByte());
		
		psRTC->minute=BCDtoHEX16(I2CReceiveByte());

		psRTC->hour=BCDtoHEX16(I2CReceiveByte() & 0x7F);

		psRTC->week=BCDtoHEX16(I2CReceiveByte());
		I2CNoAck();
		psRTC->day=BCDtoHEX16(I2CReceiveByte());

		psRTC->month=BCDtoHEX16(I2CReceiveByte());

		psRTC->year=BCDtoHEX16(I2CReceiveByte());		
		I2CStop();
		I2CAck();
		
		psRTC->week=CaculateWeekDay(psRTC->year,psRTC->month,psRTC->day);//星期重新计算
}

//根据年月日计算星期
//y 年，m 月，d 日
//返回值0：周天，
//6：周日
uint8_t CaculateWeekDay(int y, int m, int d)
{
	uint8_t week;
		
	if (m == 1) { m = 13; y--; }
  else if (m == 2) { m = 14; y--; }
  week = (d + 2 * m + 3 * (m + 1) / 5 + y + y / 4 - y / 100 + y / 400) % 7;
	return (week+1)%7;
}
//是否是润年
uint8_t Is_Leap_Year(uint16_t year)
{                     
	if(year%4==0) //必须能被4整除
	{ 
		if(year%100==0) 
		{ 
			if(year%400==0)
				return 1;//如果以00结尾,还要能被400整除          
			else 
				return 0;   
		}
		else 
			return 1;   
	}
	else 
		return 0; 
}
//天数
unsigned char get_max_data(uint16_t x_year,uint8_t x_month)
{
	unsigned char mona;
	mona=x_month;
	if((mona==1)||(mona==3)||(mona==5)||(mona==7)||(mona==8)||(mona==10)||(mona==12))
		return(31);
	else if((mona==4)||(mona==6)||(mona==9)||(mona==11))
		return(30);
	else
	{
		if(Is_Leap_Year(x_year))
			return(29);
		else
			return(28); 
	}
}
Time_Diff day_diff(Time_Def time_start,Time_Def time_end)
{
	Time_Diff time_diff;
	uint16_t y2, m2, d2;
	uint16_t y1, m1, d1;
	uint32_t sec1,sec2;
 
	m1 = (time_start.month + 9) % 12;
	y1 = time_start.year - m1/10;
	d1 = 365*y1 + y1/4 - y1/100 + y1/400 + (m1*306 + 5)/10 + (time_start.day - 1);

	m2 = (time_end.month + 9) % 12;
	y2 = time_end.year - m2/10;
	d2 = 365*y2 + y2/4 - y2/100 + y2/400 + (m2*306 + 5)/10 + (time_end.day - 1);
	if(d2>=d1)
		time_diff.day=d2-d1;
	else
	{
		time_diff.day=0;
		time_diff.hour=0;
		time_diff.minute=0;
		time_diff.sec=0;
		return(time_diff); 
	}
	sec1=(time_start.hour*60+time_start.minute)*60+time_start.sec;
	sec2=(time_end.hour*60+time_end.minute)*60+time_end.sec;
	if(sec1>sec2)
	{
		if(time_diff.day)
		{
			sec1=86400UL-(sec1-sec2);
			time_diff.day--;
		}
		else
		{
			time_diff.day=0;
			time_diff.hour=0;
			time_diff.minute=0;
			time_diff.sec=0;
			return(time_diff); 
		}
	}
	else if(sec1==sec2)
	{
		time_diff.hour=0;
		time_diff.minute=0;
		time_diff.sec=0;
		return(time_diff); 
	}
	else 
	{
		sec1=sec2-sec1;
	}
	time_diff.hour=sec1/3600;
	sec1=sec1%3600;
	time_diff.minute=sec1/60;
	time_diff.sec=sec1%60;
	return(time_diff); 
}
