#ifndef __MAIN_PARA_H
#define __MAIN_PARA_H

#include "stdint.h"
#include "system_define.h"
#include "param_init.h"
#include "uart.h"

#ifdef PARA_GLOBALS
#define PARA_EXT
#else
#define PARA_EXT extern
#endif

PARA_EXT volatile uint16_t mscounter;

PARA_EXT uint16_t zdp_cmd_state,open_state,selfturn_state;

//通信
PARA_EXT uint8_t comm_mode;//通信模式
PARA_EXT uint8_t flag_send,send_delay;//变频驱动梯度离心会出现转速不下发问题，升降速时间变化延时50ms再下发。

PARA_EXT uint16_t Kp_spd,Ki_spd;//速度环KP，KI
PARA_EXT uint16_t star_pwm;//启动PWM

PARA_EXT UART_TRAN uart_tran;
PARA_EXT UART_DISPATCH uart_dispatch;//串口队列调度
PARA_EXT uint16_t speed_ref;//升降速时间参考转速

PARA_EXT uint16_t acc_time_sent,dec_time_sent;
PARA_EXT uint16_t acc_time,dec_time;//升速时间，降速时间
PARA_EXT uint16_t Errors;//驱动故障
PARA_EXT uint16_t current,Voltage;//电流，电压
PARA_EXT uint16_t drive_version;//驱动版本
PARA_EXT uint16_t imbalance_version;//不平衡板版本号

PARA_EXT uint8_t ksp;	  
PARA_EXT uint8_t ksi;
PARA_EXT uint8_t acc_set_val;//升速档
PARA_EXT uint8_t dec_set_val;//降速档

PARA_EXT uint16_t freq_rata;//基频
PARA_EXT uint8_t brk_pwm;//制动量
PARA_EXT uint8_t brk_time;//制动时间
PARA_EXT uint8_t start_freq;//启动频率
PARA_EXT uint8_t start_volt;//启动电压

PARA_EXT uint16_t free_speed;
PARA_EXT uint8_t flag_speed_free;

PARA_EXT uint8_t vfd_model;//变频器种类

PARA_EXT uint16_t gear_ratio,flag_ratio;//传动比
PARA_EXT uint16_t speed_ratio_ref;//升降速时间参考转速
PARA_EXT uint16_t v_sent_ratio_val;
PARA_EXT uint16_t motor_cw;//电机方向：0正转，1反转（对应驱动板 P0004 寄存器）

PARA_EXT uint8_t flag_error7,flag_error_check;

//转速
PARA_EXT uint16_t v_set_val,v_hope_val,v_disp_val,v_sent_val,v_buff_val;
PARA_EXT volatile uint16_t v_measure;
PARA_EXT uint8_t flag_v_adjust;//转速已修改，需要重新发送到驱动板。
PARA_EXT uint16_t v_max_buff; //转速最大值判断
PARA_EXT uint16_t v_set_max;
PARA_EXT uint16_t v_error_max;

//温度 
PARA_EXT int16_t temp_set_val,temp_measure,temp_disp_val;//设定温度
PARA_EXT uint8_t flag_temp_error;//温度故障标志

PARA_EXT uint8_t cool_sel;//0:常温机型，1：显示常温，2：冷冻机型，3：加热机型
PARA_EXT uint8_t cool_mode;//温控类型  1 PID控温   2 温度点控制

PARA_EXT uint8_t comp_state_power_on;//开机压缩机状态 0：关闭，1：开启
PARA_EXT uint8_t temp_ctrl_type;//温控方式 0：电磁阀，1：压缩
PARA_EXT uint8_t signal_polar;//电磁阀极性 0：常开，1：常闭  常开为有输出为加热

PARA_EXT uint8_t diff_high,diff_low;//上偏差,下偏差
PARA_EXT uint8_t rate_disp;//显示倍率
PARA_EXT uint8_t heat_time;//加热时间
PARA_EXT int16_t temp_devi;//温度校准

PARA_EXT uint8_t lid_check,lid_polar;//门盖保护信号
PARA_EXT uint8_t lock_mode;//门锁类型,0:时间控制，1：反馈锁，2：开门板，3：吸合式-单向，4：吸合式-双向
PARA_EXT uint16_t open_time;//开锁时间

PARA_EXT uint16_t p_version;


//状态相关
PARA_EXT uint8_t run_state;
PARA_EXT uint8_t stable_state;
PARA_EXT uint8_t flag_start;
PARA_EXT uint8_t clamp_cnt;

PARA_EXT uint8_t flag_error_val;
PARA_EXT uint8_t flag_erreb;
PARA_EXT uint16_t errb_cnt;

PARA_EXT uint8_t flag_error_door;
PARA_EXT uint8_t flag_lock;
PARA_EXT uint8_t flag_balance;

PARA_EXT uint8_t flag_fc;//变频器保护
PARA_EXT uint8_t flag_move;//传动保护
PARA_EXT uint8_t flag_ptc;//ptc过温保护

PARA_EXT uint8_t flag_close_ok,flag_open_ok;

PARA_EXT uint16_t input_state,output_state;

//开锁相关
PARA_EXT uint8_t flag_open_door;
PARA_EXT uint16_t Open_Door_Cnt;
PARA_EXT uint8_t flag_door_up;

PARA_EXT uint8_t flag_count;
PARA_EXT uint8_t flag_rotorid;

PARA_EXT uint8_t flag_rot_apart; //转子识别
PARA_EXT uint8_t start_angle;//起始角度
PARA_EXT uint8_t angle_diff;//角度差值

//转子识别相关
PARA_EXT uint8_t flag_rot_adjust,flag_rot_adj_C;
PARA_EXT uint8_t Rotor_Cnt,rotorid_cnt;
PARA_EXT uint8_t flag_r_degree;
PARA_EXT uint8_t flag_hall_check;
PARA_EXT uint8_t flag_get_degree;
PARA_EXT uint16_t degree_id,degree_r1,degree_r2;  //转子识别相关
PARA_EXT uint8_t get_message;
PARA_EXT uint8_t degree_already;

PARA_EXT uint8_t flag_para_save;

PARA_EXT uint8_t PID_init;
PARA_EXT uint8_t flag_PID_run;

PARA_EXT double temp_seve_Kp;//
PARA_EXT double temp_seve_Ki;//
PARA_EXT double temp_seve_N;//

PARA_EXT uint8_t flag_comp_pro;//压缩机保护
PARA_EXT uint16_t comp_pro_cnt;
PARA_EXT uint16_t comp_pro_cnt2;

PARA_EXT uint16_t comp_pro_dalay;//保护延时 从关闭到下次开启的时间
PARA_EXT uint16_t comp_open_dalay;//开启延时
PARA_EXT uint16_t comp_close_dalay;//关闭延时

PARA_EXT uint8_t flag_standby_pro;//压缩机待机保护
PARA_EXT uint16_t comp_standby_dalay;//待机延时
PARA_EXT uint16_t comp_standby_cnt;

PARA_EXT uint8_t temp_method;//测温方式，0：NTC,1:PT100
PARA_EXT uint8_t interface_sel;//接口板选择，0：无,1:白洋BL16R

PARA_EXT uint8_t flag_temp_reflash;
PARA_EXT uint16_t v_m_buff;
PARA_EXT int16_t temp_m_buff;

PARA_EXT uint8_t HL_switch_sel;//高低速切换开关 0关闭 1开（IO输出控制） 2开（通讯控制）
PARA_EXT uint16_t flag_H_L;//高低速状态
PARA_EXT uint8_t flag_HL_switch;//高低速切换
PARA_EXT uint8_t HL_switch_cnt;//高低速切换计时

PARA_EXT uint8_t flag_read_drive_ver;

PARA_EXT uint16_t upgrade_cmd,upgrade_state;

PARA_EXT uint16_t frame_num;

PARA_EXT uint8_t pid_init_finish;

//RFID相关
PARA_EXT uint16_t rfid_cmd;
PARA_EXT IC_Data_Types IC_data_write,IC_read_data;//IC卡读写数据
PARA_EXT unsigned char secret_key[6],secret_new_key[6];//密钥,新密钥
PARA_EXT uint8_t detect_state,flag_read_ID_ok,flag_read_id_buff;//是否检测到卡片,读取IC卡号成功标志
PARA_EXT uint8_t flag_card_action,flag_card_enable;//卡激活状态
PARA_EXT uint8_t flag_rfid_replay;

PARA_EXT uint8_t flag_write_id;
PARA_EXT uint8_t flag_read_id,flag_sent_key;
PARA_EXT uint8_t flag_verify_key;
PARA_EXT uint8_t flag_idle_card;

//电子式不平衡相关
PARA_EXT uint8_t flag_e_imbalance;
PARA_EXT Float_Types threshold_amplitude;//振幅因子阈值
PARA_EXT Float_Types threshold_frequency;//振频因子阈值
PARA_EXT Float_Types amplitude_factor;//振幅因子
PARA_EXT Float_Types frequency_factor;//振频因子
PARA_EXT Float_Types acceleration_radial;//实时径向加速度
PARA_EXT Float_Types acceleration_axial;//实时轴向加速度
PARA_EXT Float_Types angle_X;//X轴倾斜角
PARA_EXT Float_Types angle_Y;//Y轴倾斜角
PARA_EXT Float_Types angle_Z;//Z轴倾斜角

//RFID转子识别开启时，主机连续5次发送内容未收到回复或电子不平衡开启后连续3S未接收到帧信息则认为RFID通信故障。
PARA_EXT uint8_t flag_rfid_comm_err;//rifd通信故障，0：无故障，1：RFID通信故障，2：ZSN通信故障

PARA_EXT UART_DISPATCH uart_M_dispatch;

PARA_EXT uint8_t valve_state;//电磁阀状态
PARA_EXT uint8_t comp_out_state;
PARA_EXT Record_Time_Type record_time;
PARA_EXT uint8_t flag_save_rec;//保存运行记录

PARA_EXT uint8_t flag_zdp4600_init;//ZDP4600初始化

PARA_EXT uint16_t drv_record_num;//驱动记录总数
PARA_EXT uint16_t drv_record_ID;//读取驱动记录ID 0为最新  
PARA_EXT Drive_err_Type read_record;//驱动故障读取记录
PARA_EXT ERR_DETAIL_Type err_record,err_rec_temp;//故障详情
PARA_EXT uint8_t drive_data_en;
PARA_EXT uint8_t flag_err_stop;//错误停止

PARA_EXT uint8_t flag_drive_updata;//驱动记录更新
PARA_EXT uint8_t flag_drive_record;//
PARA_EXT uint8_t flag_res_ZA8;

PARA_EXT uint8_t comp1_state,comp1_open_cnt;

PARA_EXT uint8_t push_time,pull_time;
PARA_EXT uint8_t flag_force_stop;

PARA_EXT uint8_t Imbalance_cnt;
PARA_EXT uint8_t open_act_times;//推拉门锁关门次数，达到复位间隔次数后需将推拉杆复位

PARA_EXT uint8_t error_value,rec_error_val;
PARA_EXT uint16_t spk_state;
PARA_EXT uint8_t spk_num,fast_spk_num;

PARA_EXT uint8_t temp_scale;

PARA_EXT uint8_t RS485_tx_finish;

PARA_EXT uint8_t comp_model_sel;//压缩机控制模式，0：节能模式，1：经济模式
PARA_EXT uint8_t flag_UV_lamp_on;//紫外灯控制

PARA_EXT uint8_t motor_poles;

PARA_EXT uint8_t flag_reserve_cool;//预约制冷

PARA_EXT uint16_t test_data1,test_data2;


//摇床灭菌照明信号
PARA_EXT uint8_t flag_light;
PARA_EXT uint8_t flag_steril;

// 摇床环境温度
PARA_EXT int16_t env_temp_measure; // 环境温度 0.1℃
extern uint8_t flag_pt100_update;



//上位机通信
PARA_EXT int16_t temp_lower_limit,temp_upper_limit;

PARA_EXT uint16_t h_set_val,t_set_val,sec_set_val;
PARA_EXT uint16_t ZDP_v_set,ZDP_temp_set;
PARA_EXT uint16_t M_v_disp;
PARA_EXT int16_t M_temp_disp;
PARA_EXT uint16_t h_disp_val,t_disp_val,sec_disp_val;

PARA_EXT uint16_t uart_run_cmd;

PARA_EXT char serial_number[13];//序列号
PARA_EXT char UI_version[21];//UI软件版本
PARA_EXT char firm_version[16];//固件版本
PARA_EXT char model_name[10];//机型名称
#endif

