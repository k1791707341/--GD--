#ifndef _ZDP1460_h
#define _ZDP1460_h

#include "system_define.h"

//寄存器地址
enum ZDP_REG_ADDR
{
	Z01=0x01,Z02,Z03,Z04,Z05,Z06,Z07,
	
	Z10=0x10,Z11,Z12,Z13,Z14,Z15,Z16,Z17,Z18,Z19,Z1A,Z1B,Z1C,Z1D,Z1E,Z1F,
	
	Z20=0x20,Z21,Z22,Z23,Z24,Z25,Z26,Z27,Z28,Z29,Z2A,Z2B,Z2C,Z2D,Z2E,Z2F,
	
	Z30=0x30,Z31,Z32,Z33,Z34,Z35,Z36,Z37,Z38,Z39,Z3A,Z3B,Z3C,Z3D,Z3E,Z3F,
	
	Z40=0x40,Z41,Z42,Z43,Z44,Z45,Z46,Z47,Z48,Z49,Z4A,Z4B,Z4C,Z4D,Z4E,Z4F,
	
	/* 摇床 PID 组 1~6（Z50~Z67）*/
	Z50=0x50,Z51,Z52,Z53,Z54,Z55,Z56,Z57,
	Z58,Z59,Z5A,Z5B,Z5C,Z5D,Z5E,Z5F,
	Z60,Z61,Z62,Z63,Z64,Z65,Z66,Z67,
	Z68,Z69,Z6A,Z6B,Z6C,Z6D,Z6E,Z6F,
	Z70,Z71,Z72,Z73,
	
	Z75=0x75,
	
	Z76=0x76,
	Z77=0x77,
	Z7E=0x7E,//胶囊
	Z7F=0x7F, 
	
	Z80=0x80,Z81,Z82,Z83,Z84,Z85,Z86,Z87,Z88,
	Z89 = 0x89, //照明控制
	Z8A = 0x8A, // 灭菌控制
	Z8B = 0x8B, //温控斜率
	Z8C, //环境温度

	
	Z90=0x90,Z91,Z92,Z93,Z94,Z95,Z96,Z97,Z98,Z99,

	
	ZA0=0xA0,ZA1,ZA2,ZA3,ZA4,ZA5,ZA6,ZA7,ZA8,////GD发送到LG
	ZA9,/*摇床自整定结果上报 */
	ZAA,/*调试数据结构上报 */
	
	ZB0=0xB0,ZB1,ZB2,ZB3,ZB4,ZB5,ZB6,ZB7,ZB8,//LG发送到GD

	ZC0=0xC0,ZC1,ZC2,ZC3,ZC4,
};


//GD发送到LG
//(0xA0)//实时测量数据
//(0xA1)//自整定完成后更新数据
//(0xA2)//系统时间
//(0xA3)//转子识别后发送转子ID
//(0xA4)//转子识别完成或取下后发送的转子ID（RFID）
//(0xA5)//实时不平衡值+实时Z轴加速度值
//(0xA6)//各累计时间
//(0xA7)//故障详情
//(0xA8)//驱动故障详情

//LG发送到GD
//(0xB0)//RFID密钥
//(0xB1)//RFID写ID数据
//(0xB2)//设置系统时间
//(0xB3)//RFID设置新密钥
//(0xB4)//设置不平衡阈值
//(0xB5)//驱动故障读取

#define Z_QUEUE_AMOUNT	(32)//调度队列数

typedef struct{
	uint16_t reg_addr;	//从机寄存器地址
	uint16_t *value;				//值
}ZDP_VALUE;

typedef struct{
	uint16_t v_set_max;
	uint16_t v_set_val;
	uint16_t temp_set_val;
	uint16_t gear_ratio;
	uint16_t flag_ratio;
	uint16_t motor_poles;
	uint16_t motor_cw;//驱动板方向：0正转 1反转（Z07）

	
	uint16_t acc_set_val;
	uint16_t dec_set_val;
	uint16_t ksp;
	uint16_t ksi;
	uint16_t acc_time;
	uint16_t dec_time;
	uint16_t speed_ref;
	uint16_t star_pwm;
	uint16_t freq_rata;
	uint16_t brk_pwm;
	uint16_t brk_time;
	uint16_t start_freq;
	uint16_t start_volt;
	uint16_t free_speed;
	
	uint16_t comm_mode;
	uint16_t vfd_model;
	uint16_t cool_sel;
	uint16_t lid_check;
	uint16_t lid_polar;
	uint16_t lock_mode;
	uint16_t open_time;
	uint16_t flag_rot_apart;
	uint16_t start_angle;
	uint16_t angle_diff;
	uint16_t H_L_mode;
	uint16_t flag_e_imbalance;
	uint16_t push_time;
	uint16_t pull_time;
	
	uint16_t signal_polar;
	uint16_t diff_high;
	uint16_t diff_low;
	uint16_t heat_time;
	uint16_t temp_devi;
	uint16_t cool_mode;
	uint16_t temp_ctrl_type;
	uint16_t comp_pro_dalay;
	uint16_t comp_open_dalay;
	uint16_t comp_close_dalay;
	uint16_t comp_standby_dalay;
	uint16_t temp_seve_Kp;
	uint16_t temp_seve_Ki;
	uint16_t temp_seve_N;
	uint16_t flag_defrost;
	uint16_t comp_state_power_on;
	
	
	uint16_t temp_method;
	uint16_t interface_sel;
	uint16_t Imbalance_cnt;
	uint16_t comp_model_sel;
	
	/* ===== 摇床温控参数（P44~P4B，8 个）===== */
	uint16_t shaker_t1;           // P44  0.1℃
	uint16_t shaker_t2;           // P45  0.1℃
	uint16_t shaker_act_low;      // P46  0.1℃ 低温保护
	uint16_t shaker_act_up;       // P47  0.1℃ 高温强制关
	uint16_t shaker_comp_enter;   // P48  0.1℃ 工况判决值
	uint16_t shaker_comp_hyst;    // P49  0.1℃ 工况回差
	uint16_t shaker_circle;       // P4A  秒
	uint16_t shaker_range_t;      // P4B  %
	/* ===== 摇床新增温控参数（P76~P77，2 个）===== */
	uint16_t shaker_comp_keep;    // P76  0.1℃ 压缩机保持温差
	uint16_t shaker_comp_adv;     // P77  0.1℃ 升温过程压缩机开启提前量


	/* ===== 摇床 6 组 PID（P50~P67，24 个）=====
	 * shaker_pid[i][0] = heat_p   ×1000
	 * shaker_pid[i][1] = heat_i   ×10
	 * shaker_pid[i][2] = heat_d   ×10
	 * shaker_pid[i][3] = ratio_kp 1~99
	 */
	uint16_t shaker_pid[6][4];	
	
	uint16_t cmd_action;
	uint16_t open_action;
	uint16_t selfturn_action;

	//新增：照明和灭菌状态（0:关，1:开）
	uint16_t flag_light;
	uint16_t flag_steril;
	uint16_t temp_rate;//温控斜率，单位 0.1℃/min（20 = 2.0℃/min）
	uint16_t env_temp; //环境温度
	uint16_t ui_shaker_capsule_state;
	uint16_t ui_error_val; 
	
	
	uint16_t error_value;
	uint16_t spk_state;
	uint16_t v_measure;
	uint16_t degree_id;
	uint16_t degree_r1;
	uint16_t degree_r2;
	uint16_t input_state;
	uint16_t output_state;
	
	uint16_t h_set_val;
	uint16_t t_set_val;
	uint16_t sec_set_val;
	
	
	
}ZDP_PARAM;

extern void USART1_INIT(void);
extern void ZDP_param_init(void);
extern void ZDP_Transition(uint8_t cmd,uint8_t addr,uint8_t amount);
extern void ZDP_Manage(void);
extern ZDP_PARAM ZDP_param;

/* ===== 调试结构体（两端保持一致） ===== */
typedef struct {
	int32_t PT1_1;
	int32_t PT1_2;
	int32_t PT1_3;
	uint16_t PT_RES_1;

	int16_t PT100_temp_1;
	/* ---- PID runtime values (must match UI-side struct) ---- */
	int32_t pid_hope;      /* 目标 HopeVal    ×100  */
	int32_t pid_measure;   /* 实测 MeasureVal ×100  */
	int32_t pid_diff;      /* 当前偏差 DiffVal1 ×1000 */
	int32_t pid_diffsum;   /* 累计偏差 DiffSum  ×1000 */
	int32_t pid_p_out;     /* P项输出 POutVal  ×10000 */
	int32_t pid_i_out;     /* I项输出 IOutVal  ×10000 */
	int32_t pid_d_out;     /* D项输出 DOutVal  ×10000 */
	int32_t pid_out;       /* 总输出 OutVal    ×10000 (0~10000 对应 0~1) */
	int32_t pid_kp;        /* 生效 Kp ×1000 */
	int32_t pid_ti;        /* 生效 Ti ×1000（单位 0.1s）*/
	int32_t pid_td;        /* 生效 Td ×1000 */
	int32_t heat_duty;
	int32_t pid_group;     /* 当前使用的 PID 组号 1~6 */
} DEBUG_INFO_Type;


extern DEBUG_INFO_Type g_debug_info;

#endif
