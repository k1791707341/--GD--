#ifndef __GRAPHICS_H__
#define __GRAPHICS_H__

#include "sys.h"	 
#include "stdlib.h"
#include "LT768_Lib.h"

//LCD重要参数集
typedef struct  
{										    
	uint16_t width;			//LCD 宽度
	uint16_t height;			//LCD 高度
	uint16_t	wramcmd;		//开始写gram指令	
}_lcd_dev; 	 

//LCD参数
extern _lcd_dev lcddev;	//管理LCD重要参数

//-----------------LCD端口定义----------------  
#define ctrl_disp_on(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOB,GPIO_PIN_13);\
								else  gpio_bit_reset(GPIOB,GPIO_PIN_13)
#define ctrl_lcd_back(bit_set_val)	if(bit_set_val) gpio_bit_set(GPIOB,GPIO_PIN_12);\
								else  gpio_bit_reset(GPIOB,GPIO_PIN_12)		

#define   GRAY1    0x808080      	//灰色1      10000000 10000000 10000000//1/2
#define   GRAY2    0x404040      	//灰色2      01000000 01000000 01000000	//1/4
								
#define layer1_start_addr 0                                //  图层在显存的位置
#define layer2_start_addr LCD_XSIZE_TFT*LCD_YSIZE_TFT*3    //
#define layer3_start_addr LCD_XSIZE_TFT*LCD_YSIZE_TFT*6    //					
#define layer4_start_addr LCD_XSIZE_TFT*LCD_YSIZE_TFT*9    //
#define layer5_start_addr LCD_XSIZE_TFT*LCD_YSIZE_TFT*12   //		
#define layer6_start_addr LCD_XSIZE_TFT*LCD_YSIZE_TFT*15   //
#define layer7_start_addr LCD_XSIZE_TFT*LCD_YSIZE_TFT*18   //		
#define layer8_start_addr LCD_XSIZE_TFT*LCD_YSIZE_TFT*21   //		24位色1024*600最大8个						
		
void set_page_switching(uint32_t Start_addr,uint32_t Stop_addr,uint16_t Row);//使能页面滑动切换
void page_switching(void);//实现页面滑动切换
	
void set_sram_page(uint8_t page);
void LCD_SetCursor(uint16_t x,uint16_t y);
uint32_t LCD_ReadPoint(uint16_t x,uint16_t y);
void LCD_Fast_DrawPoint(uint16_t x,uint16_t y,uint32_t color);				//快速画点	
void Lcd_DrawLine (uint16_t usX0, uint16_t usY0, uint16_t usX1, uint16_t usY1,uint32_t color);	
								
void LCD_PrintRec(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint32_t color);	

void LCD_FillCircle(uint16_t xc,uint16_t yc,uint16_t r,uint32_t c);							
								
void LCD_Fill(uint16_t sx,uint16_t sy,uint16_t ex,uint16_t ey,uint32_t color);	//填充单色
void LCD_FillEx(uint16_t sx,uint16_t sy,uint16_t ex,uint16_t ey,uint32_t color);
void LCD_FillRec_Radius(uint16_t X1,uint16_t Y1,uint16_t X2,uint16_t Y2,uint16_t X_R,uint16_t Y_R,uint32_t color);								
void LCD_Clear(uint32_t Color);				//清屏
void TFTLCD_Init(void);						//初始化
void TFTLCD_Brightness(uint8_t level);//设置屏幕亮度 0-100
void LCD_DrawPoint(uint16_t xpos,uint16_t ypos,uint32_t color);
void LCD_Draw_Circle(uint16_t x0,uint16_t y0,uint8_t r,uint32_t color);
void LCD_DrawCircleSquare_Width(uint16_t X1,uint16_t Y1,uint16_t X2,uint16_t Y2,uint16_t X_R,uint16_t Y_R,uint32_t CircleSquareColor,uint32_t color,uint16_t Width);

void DisplayButtonUp(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2);
void DisplayButtonDown(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2);

void disp_copy(uint32_t add1,uint32_t add2);
void disp_copy2(uint32_t add1,uint16_t x1,uint16_t y1,uint32_t add2,uint16_t x2,uint16_t y2,uint16_t w,uint16_t h);
#endif
