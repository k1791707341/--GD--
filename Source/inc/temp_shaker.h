#ifndef __TEMP_SHAKER_H
#define __TEMP_SHAKER_H

#include <stdint.h>
#include "MyPID.h"

// ============ 引脚定义============

//泄压阀	4																			
#define ctrl_valve(bit_set_val)   			if(bit_set_val) gpio_bit_set(GPIOB,GPIO_PIN_1);\
																				else  gpio_bit_reset(GPIOB,GPIO_PIN_1)	
//风机	3																			
#define ctrl_fan(bit_set_val)   				if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_10);\
																				else  gpio_bit_reset(GPIOF,GPIO_PIN_10)
// 灭菌控制
#define ctrl_steril(bit_set_val)				if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_8);\
																				else  gpio_bit_reset(GPIOF,GPIO_PIN_8)																	
// 照明控制
#define ctrl_light(bit_set_val)					if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_6);\
																				else  gpio_bit_reset(GPIOF,GPIO_PIN_6)		

//加热									
#define ctrl_heat_shaker(bit_set_val)   if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_4);\
																				else  gpio_bit_reset(GPIOF,GPIO_PIN_4)
//压缩机
#define ctrl_comp_shaker(bit_set_val)   if(bit_set_val) gpio_bit_set(GPIOF,GPIO_PIN_5);\
																				else  gpio_bit_reset(GPIOF,GPIO_PIN_5)				
/* ============ PID 双态切换阈值（单位 ℃，方便现场调试） ============
 * 比率态：偏差大时用保守参数（弱积分），温和升温防过冲
 * 稳态  ：偏差小时用完整参数（强积分），消除静差
 * 滞回：进入阈值 < 退出阈值，避免临界点反复横跳
 */
//#define PID_ENTER_STABLE_DIFF   3.0   /* |偏差| < 3℃ → 切稳态 */
//#define PID_EXIT_STABLE_DIFF    5.0   /* |偏差| >= 5℃ → 退回比率态 */

																				

/* 摇床胶囊状态（与 label_state 显示一一对应，供 IoT 上报） */
typedef enum {
    CAPSULE_STOPPED  = 0,   /* 已停止 */
    CAPSULE_RUNNING  = 1,   /* 运行中（温度未达标 */
    CAPSULE_HOLDING  = 2,   /* 恒温中（温度达标） */
    CAPSULE_PAUSE    = 3,   /* 暂停（门盖打开） */
    CAPSULE_STOPPING = 4,   /* 停止中 */
} Shaker_Capsule_State;																

/* ============ FLAG_PWM：PWM 状态位 ============ */
typedef union {
    uint16_t Word;
    struct {
        unsigned POutPolar       : 1;   // bit0 PID 作用方向（0=正作用，1=反作用）
        unsigned FlagNewTemp     : 1;   // bit1 新设定温度标志
        unsigned IOState         : 1;   // bit2 当前输出电平（1=加热管开，0=关）
        unsigned EnablePWM       : 1;   // bit3 PWM 使能（1=正常 PID，0=停止）
        unsigned SelfAdjust      : 1;   // bit4 自整定模式（1=自整定中）
        unsigned SelfInit        : 1;   // bit5 自整定初始化（写入 1 后由 Control 清除）
        unsigned DiffState       : 1;   // bit6 偏差方向（0=低于设定，1=高于设定）
        unsigned DiffStateUpdata : 1;   // bit7 偏差方向更新
        unsigned PWMUpdata       : 1;   // bit8 PWM 参数已更新
    } Bit;
} FLAG_PWM;

/* ============ PWM_PARA：PWM 参数 ============ */
typedef struct {
    uint16_t Count;          // 当前 tick 计数（每 2ms +1）
    uint16_t PeriodSet;      // 周期（tick 数），= Period × 1000 / PIDTask_TimeBase
    uint16_t PeriodBuf;      // 周期缓存
    uint16_t DutySet;        // 占空比（tick 数），= OutVal × PeriodBuf
    uint16_t DutyBuf;        // 占空比缓存
    uint8_t  Flag_P_Change;  // PID 参数切换状态：1=切换中 2=过渡中 3=稳态
}PWM_PARA;

/* ============ HEAT_PID：PID 参数（与恒温箱结构一致） ============ */
typedef struct {
    uint16_t heat_p;         // 比例系数 ×1000
    uint16_t heat_i;         // 积分时间 ×10
    uint16_t heat_d;         // 微分时间 ×10
    uint16_t humi_p;         // 湿度参数（摇床未用）
    uint16_t humi_i;         // 湿度参数（摇床未用）
    uint16_t humi_d;         // 湿度参数（摇床未用）
    uint8_t  Ratio_Kp;       // 比例修正因子（1~99）
    uint8_t  Ratio_Kp_H;     // 湿度用（摇床未用）
} HEAT_PID;

/* ============ 全局变量 ============ */
extern HEAT_PID  pid_param[6];        // 6 组 PID：组1~3=压关工况，组4~6=压开工况
/* ============ 摇床 PID 分区阈值（0.1℃） ============ */
extern int16_t t1_set_val;    // 低温段上限（≤此值用 pid_param[0]）
extern int16_t t2_set_val;    // 中温段上限（≤此值用 pid_param[1]）
extern FLAG_PWM  FlagPWM_TempHeat;    // PWM 状态位
extern PWM_PARA  PWMPara_TempHeat;    // PWM 参数
extern FLAG_PID  FlagPID_TempHeat;    // PID 状态（MyPID.h）
extern PID_PARA  PIDPara_TempHeat;    // PID 参数结构（MyPID.h）
extern uint16_t  UserDuty;            // 当前占空比 0~100（供 UI 显示）
extern uint16_t  pid_use_num;         // 当前使用的 PID 组号 1~6

/* ============ 外部依赖 ============ */
extern int16_t temp_set_val;     // UI 设定温度（0.1℃）
extern int16_t temp_measure;     // NTC 实测温度（0.1℃）
extern uint8_t run_state;        // 运行状态：1=运行中
extern uint8_t flag_temp_error;  // 测温故障标志
extern uint8_t flag_para_save;   // 参数保存请求

/* ============ 摇床温控参数 ============ */
extern int16_t shaker_act_low_limit;    // 低温保护下限℃（低于此值强制关，防结冰）
extern int16_t shaker_act_up_limit;     // 高温强制关℃（高于此值强制关压缩机）
extern int16_t comp_enter_diff;         // 工况判决值 0.1℃
extern int16_t comp_hyst;               // 工况回差 0.1℃
extern int16_t comp_keep_diff;          // 压缩机保持温差 0.1℃
extern int16_t comp_advance;            // 升温过程压缩机开启提前量 0.1℃
extern uint8_t  shaker_temp_circle;     // 加热 PWM 周期（秒），默认 5
extern uint8_t  comp_cool_mode;         /* 压缩机工况：1=制冷，0=制热 */
extern uint8_t  shaker_range_t_val;     // PID 输出上限 0~100
extern uint16_t shaker_temp_rate_x10;   // 温度斜坡速率（0.1℃/min）
extern double   shaker_temp_current;    // 温度斜坡当前值（℃）

/* ============ 接口 ============ */
void Shaker_Temp_Init(void);       // 上电初始化（调用一次）
void Shaker_Temp_Start(void);      // start() 时调用：初始化 PID，选组
void Shaker_Temp_Stop(void);       // stop() 时调用：关闭硬件

void Shaker_Temp_Control(void);    // 50ms：PID 参数装载/自整定
void Shaker_Comp_Control(void);    // 1000ms：压缩机启停判定
void Shaker_PWM_Task(void);        // 2ms：PID_Control + 加热 PWM 输出
void Shaker_Temp_Slope_Calc(void); // 1000ms：温度斜坡推进

/* ===== 摇床自整定结果快照（供 ZA9 上报）===== */
extern uint8_t  shaker_st_result_group;   /* 0~5，对应 pid_param[0~5] */
extern uint16_t shaker_st_result_kp;      /* ×1000 */
extern uint16_t shaker_st_result_ti;      /* ×10 */
extern uint16_t shaker_st_result_td;      /* ×10 */
extern uint16_t shaker_st_result_ratio;   /* 1~99 */
extern int16_t  shaker_st_result_temp;    /* ×0.1℃ */
extern uint16_t shaker_st_result_speed;   /* rpm */

extern uint8_t flag_motor_paused;

void PID_Control(PWM_PARA*, FLAG_PWM*, PID_PARA*, FLAG_PID*);

#endif