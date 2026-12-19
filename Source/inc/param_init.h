#ifndef _PARAM_INIT_H_
#define _PARAM_INIT_H_

#include "stdint.h"
#include "gd32f30x.h"
#include "24cxx.h"
//前64K为引导程序(前32页)
//接下来的446K为应用程序(第32页到第254页)
//数据存放在应用程序之后(第255页)
//前512K每页2K，分为256页，后续容量每页4K，
//闪存前256K字节空间(即前128页)内，CPU执行指令零等待。
//应用程序数据存放在第254页
//第一页起始地址，0x0800 0000,
#define FMC_PAGE_SIZE           ((uint16_t)0x800U)	//2K
#define FMC_ROT1_START_ADDR     ((uint32_t)0x0807E000U)//第252页起始 2048 x 254
#define FMC_ROT2_START_ADDR  	  ((uint32_t)0x0807E800U)//第253页起始 2048 x 254
#define FMC_PARAM_START_ADDR    ((uint32_t)0x0807F000U)//第254页起始 2048 x 254
#define FMC_WRITE_END_ADDR      ((uint32_t)0x0807F800U)//第255页起始

#define FMC_USB_START_ADDR      ((uint32_t)0x0807F800U)//第255页起始 2048 x 255
#define FMC_USB_END_ADDR        ((uint32_t)0x08080000U)//第255页结束

#define addrrunrec 2//运行记录保存起始地址，运行记录占用24个字节

#define BLOCK_SIZE  2048f

typedef union{
	int32_t Word; 
	uint16_t Half[2];
}I_H_32;

typedef struct 
{
	uint16_t err_val; 
	uint16_t MotorSpeed;
	uint16_t ActualSpeed;
	uint16_t run_state;
	uint16_t Voltage;
	uint16_t Current;
	I_H_32 Ia;
	I_H_32 Ib;
	I_H_32 Ic;
	I_H_32 Iq;
	uint16_t PWM_val;
	uint16_t IGBT_temp;
	uint16_t Hall_val;
	uint16_t Anglae;
	uint16_t motor_cable;
	uint16_t set_speed;
	uint16_t speed_ref;
	uint16_t acc_time;
	uint16_t dec_time;
	uint16_t rec_ver;
}Drive_err_Type;

typedef enum 
{
	Stage_standby=0,
	Stage_acc,
	Stage_dec,
	Stage_steady,
	Stage_stop,
}Run_stage;

typedef struct{

	uint8_t RTC_Min;
	uint8_t RTC_Hour;
	uint8_t RTC_Mday;
	uint8_t RTC_Mon;
	uint8_t RTC_Year;
	uint8_t err_val;
	
	uint16_t v_set_val;//设定转速
	uint16_t speed_ref;//升降速时间参考转速
	uint16_t acc_time;//升速时间
	uint16_t dec_time;//降速时间
	uint8_t comm_mode;//通讯模式
	
	uint8_t run_stage;//运行状态
	uint16_t v_measure;//实际转速
	
	uint16_t Current;//电流
	uint16_t Voltage;//电压
	uint16_t drive_version;//驱动版本号
	
	uint8_t drive_data_en;//驱动记录有效
	Drive_err_Type drive_data;
}ERR_DETAIL_Type;

/* ============ 摇床 PID 参数============ */
typedef struct {
    uint16_t heat_p;      // 比例系数 ×1000
    uint16_t heat_i;      // 积分时间 ×10
    uint16_t heat_d;      // 微分时间 ×10
    uint8_t  ratio_kp;    // 比例修正 1~99
} SHAKER_PID_Def;//8字节
/*摇床温控边界参数（全部 0.1℃ 或 整数） */
typedef struct {
    int16_t  t1_set_val;        // 0.1℃，低温段上限
    int16_t  t2_set_val;        // 0.1℃，中温段上限
    int16_t  act_low_limit;     // 0.1℃，低温保护下限
    int16_t  act_up_limit;      // 0.1℃，高温强制关
    int16_t  comp_enter_diff;   // 0.1℃，工况判决值
    int16_t  comp_hyst;         // 0.1℃，工况回差
    uint16_t temp_circle;       // 秒，加热 PWM 周期（1~60）
    uint16_t range_t_val;       // %，PID 输出限幅（1~100）
    uint16_t temp_rate_x10;     // 0.1℃/min，斜率（1~200 = 0.1~20.0）
    int16_t  comp_keep_diff;    // 0.1℃，压缩机保持温差
    int16_t  comp_advance;      // 0.1℃，升温过程压缩机开启提前量
} SHAKER_TEMP_CFG_Def;          // 22 字节

typedef struct
{
	int16_t temp_set_val;
	
	uint8_t comm_mode;//通信模式
	
	uint16_t freq_rata;//基频
	uint8_t brk_pwm;//制动量
	uint8_t brk_time;//制动时间
	uint8_t start_freq;//启动频率
	uint8_t start_volt;//启动电压
	
	uint16_t star_pwm;//启动PWM
	
	uint8_t	ksp;	  
	uint8_t ksi;		 
	
	uint8_t vfd_model;
	
	uint16_t gear_ratio;//传动比
	
	uint8_t	flag_rot_apart; //转子识别
	uint8_t start_angle;//起始角度
	uint8_t angle_diff;//角度差值
	
	uint8_t HL_switch_sel;//高低速切换开关
	
	uint8_t lid_check;//门盖检测开关
	uint8_t lid_polar;//门盖保护信号，0：门盖检测信号为常开信号，1: 门盖检测信号为常闭信号
	uint8_t lock_mode;//门锁类型
	uint16_t open_time;//开锁时间
	uint8_t auto_open;//自动开门

	uint8_t cool_sel;//0:常温机型，1：显示常温，2：冷冻机型，3：加热机型
	uint8_t cool_mode;//温控类型  1 PID控温   2 温度点控制
	
	uint8_t comp_state_power_on;//开机压缩机状态 0：关闭，1：开启
	uint8_t temp_ctrl_type;//温控方式 0：电磁阀，1：压缩
	uint8_t signal_polar;//电磁阀极性 0：常开，1：常闭  常开为有输出为加热
	
	uint8_t diff_high,diff_low;//上偏差,下偏差
	uint8_t rate_disp;//显示倍率
	uint8_t heat_time;//加热时间
	int16_t temp_devi;//温度校准
	
	uint8_t flag_defrost;//除霜选项

	double temp_seve_Kp;//
	double temp_seve_Ki;//
	double temp_seve_N;//

	uint16_t comp_pro_dalay;//保护延时 从关闭到下次开启的时间
	uint16_t comp_open_dalay;//开启延时
	uint16_t comp_close_dalay;//关闭延时
	uint16_t comp_standby_dalay;//待机延时
	
	uint8_t temp_method;
	uint8_t interface_sel;
	
	uint8_t open_act_times;
	uint8_t comp_model_sel;
	
	/* ============ 摇床温控参数（6 组 PID + 阈值）============ */
	SHAKER_PID_Def shaker_pid[6];    // 6 组 PID，与 pid_param[] 同步
	SHAKER_TEMP_CFG_Def shaker_cfg;        
	
	uint32_t null_param;//空参数 防止参数总字节不是4的倍数，导致最后一个参数无法存储
}PARAM_Type;

typedef struct 
{
	uint32_t run_hour;
	uint8_t run_min;
	uint8_t run_sec;
}Total_Time;

#define SIZE_TIME		sizeof(Total_Time)
#define Sizeofrec		3*SIZE_TIME//运行记录长度

typedef union 
{
	struct
	{
		Total_Time power_on_time;//通电累计时间
		Total_Time run_time;//运行累计时间
		Total_Time comp_time;//压缩机累计运行时间
	}Data;	
	
	uint8_t Byte[Sizeofrec];//数组元素数要比Data的数据个数多1，不然读写不正常
	
}Record_Time_Type;

typedef union{
	struct
	{
		char RFID_id[8];	//id
		uint32_t run_time;//运行时间
		uint16_t max_speed;//设定最高转速
		uint16_t last_speed;//最后一次运行转速
		uint32_t limit_time;//转子寿命
	}Data;	
	
	uint8_t Byte[20];
	
}IC_Data_Types;

typedef union{
	float value;//浮点数值
	uint8_t Byte[4];
}Float_Types;

enum Export_Step
{
	exprot_idle=0,
	export_prepare,
	block_receive,
	block_transfer,
	block_wait,
	exprot_err,
	exprot_complete,
};

typedef	struct
{
    uint8_t year;
    uint8_t	month;
    uint8_t	day;
    uint8_t	hour;
    uint8_t	minute;
    uint8_t	sec;
    uint8_t	week;
}RTC_Time_Def;

typedef struct
{
    uint32_t record_num;//运行记录号
    RTC_Time_Def start_time;
    RTC_Time_Def stop_time;
    uint16_t prog;
    uint16_t speed;
    int16_t temp;
    uint8_t rot;
    uint8_t acc;
    uint8_t dec;
    uint8_t state;
    uint8_t err_phase;
    uint16_t curve_num;//曲线记录号
}Record_Type;

typedef struct
{
    uint8_t RTC_Year;//操作时间
    uint8_t RTC_Mon;
    uint8_t RTC_Mday;
    uint8_t RTC_Hour;
    uint8_t RTC_Min;
    uint8_t operate_name;//操作者
    uint16_t operate_type;//操作类型
    uint16_t operate_item1;//操作详情
    uint16_t operate_item2;
}Operate_Record_Type;

typedef struct
{
    Record_Type date_rec;
    char rot_name[9];
    char rot_types[15];
}PDF_Date_Type;

typedef struct
{
    Operate_Record_Type operate_rec;
    char username[13];//用户名
}PDF_Operate_Type;

typedef	struct
{
    uint8_t num;
    uint8_t hour;//时间：时分秒
    uint8_t	min;
    uint8_t	sec;
    uint16_t speed;//转速
    float temp;//温度
} Curve_pdf_Data_Def;

extern void set_param(void);
extern void reset_param(void);
extern void get_param(void);

extern void record_time_set(void);
extern void record_time_get(void);
	
//0升级程序  1数据导入 2数据导出
extern void USB_UPDATA(uint8_t fac);//USB升级程序

#endif

