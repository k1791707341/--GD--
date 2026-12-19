#ifndef _TEMP_CONTROL_H
#define _TEMP_CONTROL_H

#include "stdint.h"

unsigned char temp_control(unsigned char enable,int16_t temp_meature,int16_t temp_set_val,unsigned char rang_up,unsigned char rang_down);//200ms
//t_meac     测量温度
//rate_buff  外部参数 0：显示设定温度 1：显示实际值 2： 显示误差/2 3:显示误差/3  4:温度值控制不会超出范围 
//ctrl_a_set 设定温度 
//range_up   设定上限 1-4
//range_down 设定下限 1-4

#endif