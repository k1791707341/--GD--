#ifndef _PNG_FONT_H
#define _PNG_FONT_H

#include "LT768_Lib.h"

#define png_key0      0x00A211D3
#define data_size2    0x00002AF8

#define PNG_KEY_WIDTHS	110
#define PNG_KEY_HEIGHT	50

#define png_stup_E_Addr		png_key0+data_size2*0
#define png_stdn_E_Addr		png_key0+data_size2*1
#define png_stup_C_Addr 	png_key0+data_size2*2
#define png_stdn_C_Addr		png_key0+data_size2*3

#define png_spup_E_Addr 	png_key0+data_size2*4
#define png_spdn_E_Addr		png_key0+data_size2*5
#define png_spup_C_Addr		png_key0+data_size2*6
#define png_spdn_C_Addr		png_key0+data_size2*7

#define png_escup_E_Addr 	png_key0+data_size2*8
#define png_escdn_E_Addr 	png_key0+data_size2*9
#define png_escup_C_Addr	png_key0+data_size2*10
#define png_escdn_C_Addr	png_key0+data_size2*11

#define png_key1      png_key0+data_size2*12
#define data_size3    0x0000448E
#define PNG_KEY2_WIDTHS	135
#define PNG_KEY2_HEIGHT	65

#define png_stup2_E_Addr		png_key1+data_size3*0
#define png_stdn2_E_Addr		png_key1+data_size3*1
#define png_stup2_C_Addr 		png_key1+data_size3*2
#define png_stdn2_C_Addr		png_key1+data_size3*3

#define png_spup2_E_Addr 		png_key1+data_size3*4
#define png_spdn2_E_Addr		png_key1+data_size3*5
#define png_spup2_C_Addr		png_key1+data_size3*6
#define png_spdn2_C_Addr		png_key1+data_size3*7

#define data_size 0x0000189C
#define num0 0x00A0D1E7
#define num1 num0+data_size*1
#define num2 num0+data_size*2
#define num3 num0+data_size*3
#define num4 num0+data_size*4
#define num5 num0+data_size*5
#define num6 num0+data_size*6
#define num7 num0+data_size*7
#define num8 num0+data_size*8
#define num9 num0+data_size*9
#define num_space num0+data_size*10  //空格
#define num_dot   num0+data_size*11
#define num_minus num0+data_size*12  //负号

#define PNG_WIDTHS	45
#define PNG_HEIGHT	70
//PNG图片缓冲地址
#define PNG_BUFF_ADDR  (LCD_XSIZE_TFT*LCD_YSIZE_TFT*21)
//背景缓冲地址
#define BRCK_BUFF_ADDR (LCD_XSIZE_TFT*LCD_YSIZE_TFT*22+LCD_XSIZE_TFT*LCD_YSIZE_TFT/2)

extern uint32_t png_disp_addr; //显示层首地址

//X,Y 显示左上角坐标，NUM显示数据 ，integer整数位数，decimal小数位数 t： 1显示消0 0显示不消0  color文字背景色
void png_font_color_disp(uint16_t x,uint16_t y,uint16_t num,uint8_t integer,uint8_t decimal,uint8_t t,uint32_t color);

//X,Y 显示左上角坐标，NUM显示数据 ，integer整数位数，decimal小数位数 t： 1显示消0 0显示不消0  back_addr背景图片所在的地址，back_x,back_y背景图片所在的坐标，
void png_font_pic_disp(uint16_t x,uint16_t y,uint16_t num,uint8_t integer,uint8_t decimal,uint8_t t,uint32_t back_addr,uint16_t back_x,uint16_t back_y);

//X,Y 显示左上角坐标，png_addr 显示PNG图片所在FLASH地址 ，width 图片宽度，height 图片高度 color背景色
void png_color_disp(uint16_t x,uint16_t y,uint32_t png_addr,uint16_t width,uint16_t height,uint32_t color);

//X,Y 显示左上角坐标，png_addr 显示PNG图片所在FLASH地址 ，width 图片宽度，height 图片高度 back_addr背景图片所在的地址，back_x,back_y背景图片所在的坐标，
void png_pic_disp(uint16_t x,uint16_t y,uint32_t png_addr,uint16_t width,uint16_t height,uint32_t back_addr,uint16_t back_x,uint16_t back_y);

#endif
