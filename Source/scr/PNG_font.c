#include "PNG_font.h"

uint32_t png_disp_addr; //显示层首地址

//#define data_size 0x000057E4
//#define num0 0x001DC5E0
//#define num1 num0+data_size*1
//#define num2 num0+data_size*2
//#define num3 num0+data_size*3
//#define num4 num0+data_size*4
//#define num5 num0+data_size*5
//#define num6 num0+data_size*6
//#define num7 num0+data_size*7
//#define num8 num0+data_size*8
//#define num9 num0+data_size*9
//#define num_space num0+data_size*10  //空格
//#define num_dot   num0+data_size*11
//#define num_minus num0+data_size*12  //负号
uint32_t num_add[13]={
num0,
num1,
num2,
num3,
num4,
num5,
num6,
num7,
num8,
num9,
num_space,
num_dot,
num_minus
};
uint32_t POW_10[10]=
{
	1,
	10,
	100,
	1000,
	10000,
	100000,
	1000000,
	10000000,
	100000000,
	1000000000,
};
//纯色背景显示
void png_font_color_disp(uint16_t x,uint16_t y,uint16_t num,uint8_t integer,uint8_t decimal,uint8_t t,uint32_t color)
{
	uint8_t i;
	uint8_t space_num=0;
	uint16_t disp_width,disp_height;
	if(decimal==0)
	{
		disp_width=integer*PNG_WIDTHS;
	}
	else
	{
		disp_width=(integer+decimal+1)*PNG_WIDTHS;
	}
	disp_height=PNG_HEIGHT;
	if(disp_width>LCD_XSIZE_TFT||disp_height>LCD_YSIZE_TFT||(integer+decimal==0))
	{
		return ;
	}
	if(integer>1&&t)
	{
		for(i=0;i<integer-1;i++)
		{
			if(((num/POW_10[integer+decimal-1-i])%10)==0)
			{
				space_num++;
			}
			else
			{
				break;
			}
		}
	}
	Canvas_Image_Start_address(PNG_BUFF_ADDR);
	Canvas_image_width(LCD_XSIZE_TFT);
	Memory_16bpp_Mode();
	for(i=0;i<integer;i++)
	{
		if(i<space_num)
		{
			LT768_DMA_24bit_Block(1,0,i*PNG_WIDTHS,0,PNG_WIDTHS,PNG_HEIGHT,PNG_WIDTHS,num_add[10]);
		}
		else
		{
			LT768_DMA_24bit_Block(1,0,i*PNG_WIDTHS,0,PNG_WIDTHS,PNG_HEIGHT,PNG_WIDTHS,num_add[num/POW_10[integer+decimal-1-i]%10]);
		}
	}
	if(decimal)
	{
		LT768_DMA_24bit_Block(1,0,integer*PNG_WIDTHS,0,PNG_WIDTHS,PNG_HEIGHT,PNG_WIDTHS,num_add[11]);
		for(i=integer+1;i<integer+decimal+1;i++)
		{
			LT768_DMA_24bit_Block(1,0,i*PNG_WIDTHS,0,PNG_WIDTHS,PNG_HEIGHT,PNG_WIDTHS,num_add[num/POW_10[integer+decimal-i]%10]);
		}
	}
	#ifdef bpp_16
		Memory_16bpp_Mode();
	#else 
		Memory_24bpp_Mode();
	#endif
	Canvas_Image_Start_address(BRCK_BUFF_ADDR);
	LT768_DrawSquare_Fill(0,0,disp_width-1,disp_height-1,color);
	BTE_Pixel_16bpp_Alpha_Blending(BRCK_BUFF_ADDR,LCD_XSIZE_TFT,0,0,		//png底图位置（可以是其他图层的图片，也可以是显示位置的图片）
								 PNG_BUFF_ADDR,LCD_XSIZE_TFT,0,0,					//png图片位置
							 png_disp_addr,LCD_XSIZE_TFT,x,y,		//显示位置
								 disp_width,disp_height										//大小
							);
	Canvas_Image_Start_address(png_disp_addr);
}
//图片背景显示
void png_font_pic_disp(uint16_t x,uint16_t y,uint16_t num,uint8_t integer,uint8_t decimal,uint8_t t,uint32_t back_addr,uint16_t back_x,uint16_t back_y)
{
	uint8_t i;
	uint8_t space_num=0;
	uint16_t disp_width,disp_height;
	if(decimal==0)
	{
		disp_width=integer*PNG_WIDTHS;
	}
	else
	{
		disp_width=(integer+decimal+1)*PNG_WIDTHS;
	}
	disp_height=PNG_HEIGHT;
	if(disp_width>LCD_XSIZE_TFT||disp_height>LCD_YSIZE_TFT)
	{
		return ;
	}
	if(integer>1&&t)
	{
		for(i=0;i<integer-1;i++)
		{
			if(((num/POW_10[integer+decimal-1-i])%10)==0)
			{
				space_num++;
			}
			else
			{
				break;
			}
		}
	}
	Canvas_Image_Start_address(PNG_BUFF_ADDR);
	Canvas_image_width(LCD_XSIZE_TFT);
	Memory_16bpp_Mode();
	for(i=0;i<integer;i++)
	{
		if(i<space_num)
		{
			LT768_DMA_24bit_Block(1,0,i*PNG_WIDTHS,0,PNG_WIDTHS,PNG_HEIGHT,PNG_WIDTHS,num_add[10]);
		}
		else
		{
			LT768_DMA_24bit_Block(1,0,i*PNG_WIDTHS,0,PNG_WIDTHS,PNG_HEIGHT,PNG_WIDTHS,num_add[num/POW_10[integer+decimal-1-i]%10]);
		}
	}
	if(decimal)
	{
		LT768_DMA_24bit_Block(1,0,integer*PNG_WIDTHS,0,PNG_WIDTHS,PNG_HEIGHT,PNG_WIDTHS,num_add[11]);
		for(i=integer+1;i<integer+decimal+1;i++)
		{
			LT768_DMA_24bit_Block(1,0,i*PNG_WIDTHS,0,PNG_WIDTHS,PNG_HEIGHT,PNG_WIDTHS,num_add[num/POW_10[integer+decimal-i]%10]);
		}
	}
	#ifdef bpp_16
		Memory_16bpp_Mode();
	#else 
		Memory_24bpp_Mode();
	#endif
	BTE_Pixel_16bpp_Alpha_Blending(back_addr,LCD_XSIZE_TFT,back_x,back_y,		//png底图位置（可以是其他图层的图片，也可以是显示位置的图片）
								 PNG_BUFF_ADDR,LCD_XSIZE_TFT,0,0,					//png图片位置
							 png_disp_addr,LCD_XSIZE_TFT,x,y,		//显示位置
								 disp_width,disp_height										//大小
							);
	Canvas_Image_Start_address(png_disp_addr);
}

void png_color_disp(uint16_t x,uint16_t y,uint32_t png_addr,uint16_t width,uint16_t height,uint32_t color)
{
	Canvas_Image_Start_address(PNG_BUFF_ADDR);
	Canvas_image_width(LCD_XSIZE_TFT);
	Memory_16bpp_Mode();
	LT768_DMA_24bit_Block(1,0,0,0,width,height,width,png_addr);
	#ifdef bpp_16
		Memory_16bpp_Mode();
	#else 
		Memory_24bpp_Mode();
	#endif
	Canvas_Image_Start_address(BRCK_BUFF_ADDR);
	LT768_DrawSquare_Fill(0,0,width-1,height-1,color);
		BTE_Pixel_16bpp_Alpha_Blending(BRCK_BUFF_ADDR,LCD_XSIZE_TFT,0,0,		//png底图位置（可以是其他图层的图片，也可以是显示位置的图片）
									 PNG_BUFF_ADDR,LCD_XSIZE_TFT,0,0,					//png图片位置
								 png_disp_addr,LCD_XSIZE_TFT,x,y,		//显示位置
									 width,height										//大小
								);
	Canvas_Image_Start_address(png_disp_addr);
}
void png_pic_disp(uint16_t x,uint16_t y,uint32_t png_addr,uint16_t width,uint16_t height,uint32_t back_addr,uint16_t back_x,uint16_t back_y)
{
	Canvas_Image_Start_address(PNG_BUFF_ADDR);
	Canvas_image_width(LCD_XSIZE_TFT);
	Memory_16bpp_Mode();
	LT768_DMA_24bit_Block(1,0,0,0,width,height,width,png_addr);
	#ifdef bpp_16
		Memory_16bpp_Mode();
	#else 
		Memory_24bpp_Mode();
	#endif
		BTE_Pixel_16bpp_Alpha_Blending(back_addr,LCD_XSIZE_TFT,back_x,back_y,		//png底图位置（可以是其他图层的图片，也可以是显示位置的图片）
									 PNG_BUFF_ADDR,LCD_XSIZE_TFT,0,0,					//png图片位置
								 png_disp_addr,LCD_XSIZE_TFT,x,y,		//显示位置
									 width,height										//大小
								);
	Canvas_Image_Start_address(png_disp_addr);
}