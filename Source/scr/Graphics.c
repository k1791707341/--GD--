#include "Graphics.h"
#include "if_port.h"

////填充圆
//extern void LT768_DrawCircle_Fill(unsigned short XCenter,unsigned short YCenter,unsigned short R,unsigned long ForegroundColor);

uint8_t PwmControl = 100;

extern uint8_t flag_page_switching; //界面切换
static uint32_t start_addr;
static uint32_t stop_addr;
static uint16_t row;
static uint8_t up_dn;

void disp_copy(uint32_t add1,uint32_t add2)
{
	LT768_BTE_Memory_Copy(add1,LCD_XSIZE_TFT,0,0,
		                    add1,LCD_XSIZE_TFT,0,0,
		                    add2,LCD_XSIZE_TFT,0,0,
											  0x0c,LCD_XSIZE_TFT,LCD_YSIZE_TFT
											 );
}
void disp_copy2(uint32_t add1,uint16_t x1,uint16_t y1,uint32_t add2,uint16_t x2,uint16_t y2,uint16_t w,uint16_t h)
{
	LT768_BTE_Memory_Copy(add1,LCD_XSIZE_TFT,x1,y1,
		                    add1,LCD_XSIZE_TFT,x1,y1,
		                    add2,LCD_XSIZE_TFT,x2,y2,
											  0x0c,w,h
											 );
}
//管理LCD重要参数
_lcd_dev lcddev;

void StartUp_picture(void)
{
	#ifdef bpp_16
	Select_Main_Window_16bpp();
	#else
	Select_Main_Window_24bpp();
	#endif
	Main_Image_Start_Address(layer1_start_addr);			//主视窗设置	
	Main_Image_Width(LCD_XSIZE_TFT);
	Main_Window_Start_XY(0,0);
	Canvas_Image_Start_address(layer1_start_addr);//底图视窗设置
	Canvas_image_width(LCD_XSIZE_TFT);
  Active_Window_XY(0,0);										//工作视窗设置
	Active_Window_WH(LCD_XSIZE_TFT,LCD_YSIZE_TFT);	
	//LT768_DMA_24bit_Block(1,0,0,0,LCD_XSIZE_TFT,LCD_YSIZE_TFT,LCD_XSIZE_TFT,Picture_1_Addr);

}
void set_page_switching(uint32_t Start_addr,uint32_t Stop_addr,uint16_t Row)//使能页面滑动切换
{			
	if(Start_addr==Stop_addr)
		return;
	flag_page_switching=1;
	start_addr=Start_addr;
	stop_addr=Stop_addr;
	row=Row;
	if(Start_addr>Stop_addr)
		up_dn=0;
	else
		up_dn=1;
}
void page_switching(void)//实现页面滑动切换
{
	if(flag_page_switching)
	{
		if(up_dn)
		{
			start_addr+=row*LCD_XSIZE_TFT*3*5;
			if(start_addr>=stop_addr)
			{
				start_addr=stop_addr;
				flag_page_switching=0;
			}
		}
		else
		{
			if(start_addr>(row*LCD_XSIZE_TFT*3*5))
				start_addr-=row*LCD_XSIZE_TFT*3*5;
			else
			{
				start_addr=0;
			}
			if(start_addr<=stop_addr)
			{
				start_addr=stop_addr;
				flag_page_switching=0;
			}
		}
		Main_Image_Start_Address(start_addr);
	}
}
void set_sram_page(uint8_t page)
{
	#ifdef bpp_16
	Select_Main_Window_16bpp();
	#else
	Select_Main_Window_24bpp();
	#endif
	if(page==0)
	{
		Main_Image_Start_Address(0);	//主视窗设置	
	}		
	else
	{
		Main_Image_Start_Address(layer2_start_addr);
	}
	Main_Image_Width(LCD_XSIZE_TFT);
	Main_Window_Start_XY(0,0);
	if(page==0)
	{
		Canvas_Image_Start_address(0);//底图视窗设置
	}
	else
	{
		Canvas_Image_Start_address(layer2_start_addr);
	}
	Canvas_image_width(LCD_XSIZE_TFT);
  Active_Window_XY(0,0);										//工作视窗设置
	Active_Window_WH(LCD_XSIZE_TFT,LCD_YSIZE_TFT);	
}

void TFTLCD_Init(void)
{
	Parallel_Init();
	LT768_Init();            // LT768初始化
	Select_SFI_Dual_Mode0(); // 使用快速读FLASH命令（3Bh）：参看W25Q128的读取数据指令3Bh
	StartUp_picture();       // 装载第一张显示图片
	LT768_PWM0_Init(1,0,200,100,0);
	LT768_PWM1_Init(1,0,50,100,PwmControl);
	Display_ON();  // 开启显示
	Disable_PIP2();	
	Disable_PIP1();	
	lcddev.width=LCD_XSIZE_TFT;
	lcddev.height=LCD_YSIZE_TFT;
	lcddev.wramcmd=0x04;	
}
void TFTLCD_Brightness(uint8_t level)
{
	Set_Timer1_Compare_Buffer(level); 
}
//设置光标位置
void LCD_SetCursor(uint16_t xpos,uint16_t ypos)
{
	LCD_RegisterWrite(0x5F,xpos);
	LCD_RegisterWrite(0x60,xpos>>8);
	
	LCD_RegisterWrite(0x61,ypos);
	LCD_RegisterWrite(0x62,ypos>>8);
}

//读取个某点的颜色值	 
//x,y:坐标
//返回值:此点的颜色
uint32_t LCD_ReadPoint(uint16_t x,uint16_t y)
{
	uint32_t i,j;
	//uint32_t j;
	if(x>=lcddev.width||y>=lcddev.height)//超过了范围,直接返回	
		return 0;	
	
	LCD_SetCursor(x,y);
	LCD_CmdWrite(0x04);
	LCD_DataRead();
//	Delay_us(5);
	Check_Mem_RD_FIFO_not_Empty();
	//每次读1byte，先读低位，后读高位
	i = LCD_DataRead();
	Check_Mem_RD_FIFO_not_Empty();
//	Delay_us(5);
	j = LCD_DataRead();
	
	i = (j<<16) | i;
//	Check_Mem_WR_FIFO_not_Full();
	return i;
}

//快速画点
void LCD_Fast_DrawPoint(uint16_t xpos,uint16_t ypos,uint32_t color)
{	
	LCD_RegisterWrite(0x5F,xpos);
	LCD_RegisterWrite(0x60,xpos>>8);
	
	LCD_RegisterWrite(0x61,ypos);
	LCD_RegisterWrite(0x62,ypos>>8);
	LCD_CmdWrite(0x04);

	LCD_DataWrite_Pixel(color);
	LCD_DataWrite_Pixel(color>>16);
//	Check_Mem_WR_FIFO_not_Full();
}

void Lcd_DrawLine (uint16_t usX0, uint16_t usY0, uint16_t usX1, uint16_t usY1,uint32_t color)
{
	LT768_DrawLine(usX0,usY0,usX1,usY1,color);
}

//画矩形
void LCD_PrintRec(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint32_t color)
{
	LT768_DrawSquare(x1,y1,x2,y2,color); 
}
//填充圆，
//(xc,yc):圆心坐标，r:半径
void LCD_FillCircle(uint16_t xc,uint16_t yc,uint16_t r,uint32_t c)
{
	LT768_DrawCircle_Fill(xc,yc,r,c);
}

//在指定区域内填充指定颜色
void LCD_Fill(uint16_t sx,uint16_t sy,uint16_t ex,uint16_t ey,uint32_t color)
{  
	LT768_DrawSquare_Fill(sx,sy,ex,ey,color);
}  
void LCD_FillEx(uint16_t sx,uint16_t sy,uint16_t ex,uint16_t ey,uint32_t color)
{
	LT768_DrawSquare_Fill(sx,sy,ex,ey,color);
}

void LCD_FillRec_Radius(uint16_t X1,uint16_t Y1,uint16_t X2,uint16_t Y2,uint16_t X_R,uint16_t Y_R,uint32_t color)
{
	LT768_DrawCircleSquare_Fill(X1,Y1,X2,Y2,X_R,Y_R,color);
}
void LCD_DrawCircleSquare_Width(uint16_t X1,uint16_t Y1,uint16_t X2,uint16_t Y2,uint16_t X_R,uint16_t Y_R,uint32_t CircleSquareColor,uint32_t color,uint16_t Width)
{
	LT768_DrawCircleSquare_Width(X1,Y1,X2,Y2,X_R,Y_R,CircleSquareColor,color,Width);
}
void LCD_Clear(uint32_t Color)
{
	LT768_DrawSquare_Fill(0,0,LCD_XSIZE_TFT,LCD_YSIZE_TFT,Color);
}

void LCD_DrawPoint(uint16_t xpos,uint16_t ypos,uint32_t color)
{
	LCD_RegisterWrite(0x5F,xpos);
	LCD_RegisterWrite(0x60,xpos>>8);
	
	LCD_RegisterWrite(0x61,ypos);
	LCD_RegisterWrite(0x62,ypos>>8);
	LCD_CmdWrite(0x04);

	LCD_DataWrite_Pixel(color);
	LCD_DataWrite_Pixel(color>>16);
//	Check_Mem_WR_FIFO_not_Full();
}
//画横线
//(x,y)起点坐标, x1:终点横坐标, color:颜色, 
//
void LcdPrintHorz(uint16_t x, uint16_t y, uint16_t width, uint32_t color)
{
	LT768_DrawLine(x,y,x+width-1,y,color);
}
//画竖线
void LcdPrintVert(uint16_t x, uint16_t y, uint16_t height, uint32_t color)
{
	LT768_DrawLine(x,y,x,y+height-1,color);
}

void DisplayButtonUp(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2)
{
	LcdPrintHorz(x1,  y1,  x2 - x1+1, 0xe8e8e8);
	LcdPrintVert(x1,  y1,  y2 - y1+1, 0xe8e8e8);
	
	LcdPrintHorz(x1+1,y2-1,x2 - x1-1, GRAY1);
	LcdPrintHorz(x1,  y2,  x2 - x1+1, GRAY2);
	LcdPrintVert(x2-1,y1+1,y2 - y1-1, GRAY1);
  LcdPrintVert(x2  ,y1  ,y2 - y1+1, GRAY2);
}

void DisplayButtonDown(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2)
{
	LcdPrintHorz(x1,  y1,  x2 - x1+1, GRAY2);
	LcdPrintHorz(x1+1,y1+1,x2 - x1-1, GRAY1);
	LcdPrintVert(x1,  y1,  y2 - y1+1, GRAY2);
	LcdPrintVert(x1+1,y1+1,y2 - y1-1, GRAY1);
	LcdPrintHorz(x1,  y2,  x2 - x1+1, 0xe8e8e8);
	LcdPrintVert(x2,  y1,  y2 - y1+1, 0xe8e8e8);
}
