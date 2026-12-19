#ifndef _TEMP_CTRL_H
#define _TEMP_CTRL_H

#include "stdint.h"

#define DELAY_TIME 20
//与当前方式的时间有联系，如让如500ms内那么就是500*8=4s，此4s的作用时去掉温度抖动。

unsigned char temp_ctrl(unsigned char init,int16_t t_set,unsigned char range_up,unsigned char range_down,int16_t t_mea);
//在上电时初始化一次，将init置1即可
//在500ms中放一次，init置0
//在改变参数时，也进行初始化处理

// init 是否初始化   0：正常使用，1：初始化
// t_set 设定温度    
// range_up 温度上偏差 1-4
// range_down 温度下偏差 1-4
// t_mea 测量温度
int16_t temp_disp_shied(int16_t t_meac,int16_t ctrl_a_set);
//t_meac     测量温度
//rate_buff  外部参数 0：显示设定温度 1：显示实际值 2： 显示误差/2 3:显示误差/3  4:温度值控制不会超出范围 
//ctrl_a_set 设定温度 
//range_up   设定上限 1-4
//range_down 设定下限 1-4

void temp_heat_delay(unsigned char heat_delay,int16_t t_mea);
#endif
