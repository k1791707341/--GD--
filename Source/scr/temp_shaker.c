/*===========================================================================
 *  摇床温控核心实现
 *
 *  控制逻辑总览：
 *    1) 温度斜坡：shaker_temp_current 按 rate 每秒逼近 temp_set_val
 *    2) PID 计算：Kp/Ki/Kd 对 (HopeVal - MeasureVal) 积分，输出 OutVal 0~1
 *    3) PWM 输出：5 秒周期，按 OutVal 换算占空比，驱动加热管
 *    4) 压缩机：工况锁定（设定 vs 环境 + 回差），启动/改设定判一次；
 *       comp_enable 做重启保护，自整定期间冻结状态
 *===========================================================================*/
#include "temp_shaker.h"
#include "main_para.h"
#include "system_define.h"
#include "param_init.h"
#include "ZDP1460.h"

#include <math.h>
#include <string.h>

static int16_t last_set_val = -32768;	//目标温度缓存
static uint16_t last_rate    = 0xFFFF; //斜率缓存,触发重置

/* ===== 压缩机工况锁定（2026-12-04 改造） ===== */
uint8_t comp_cool_mode   = 0;   /* 1=制冷工况，0=制热工况 */
static uint8_t flag_comp_frozen  = 0;  /* 1=自整定期间冻结压缩机 */
static uint8_t comp_frozen_state = 0;  /* 冻结时的压缩机状态 */
static uint8_t flag_pid_frozen   = 0;  /* 1=自整定期间冻结PID组 */
int16_t comp_enter_diff  = -30;  /* 工况判据值 0.1℃（默认 -3.0℃，UI 可改） */

int16_t comp_hyst        = 20;   /* 工况回差 0.1℃（默认 2.0℃，UI 可改） */
int16_t comp_keep_diff   = 100;  /* 压缩机保持温差 0.1℃（默认 10.0℃，UI 可改） */
int16_t comp_advance     = 0;    /* 升温过程压缩机开启提前量 0.1℃（默认 0℃，UI 可改） */

static uint16_t fan_delay_cnt = 0;   /* 风机延时停止计数（2ms 单位）*/
#define FAN_STOP_DELAY  (10*500)         

// 2ms 定时器基准（与 Shaker_PWM_Task 调用周期一致）
#define PIDTask_TimeBase  2
/* ===== 摇床自整定结果快照 ===== */
uint8_t  shaker_st_result_group = 0;
uint16_t shaker_st_result_kp    = 0;
uint16_t shaker_st_result_ti    = 0;
uint16_t shaker_st_result_td    = 0;
uint16_t shaker_st_result_ratio = 0;
int16_t  shaker_st_result_temp  = 0;
uint16_t shaker_st_result_speed = 0;
/* ============ 全局变量 ============ */
HEAT_PID  pid_param[6];       // 6 组 PID：组1~3=压关，组4~6=压开
FLAG_PWM  FlagPWM_TempHeat;   // PWM 状态
PWM_PARA  PWMPara_TempHeat;   // PWM 参数
FLAG_PID  FlagPID_TempHeat;   // PID 状态
PID_PARA  PIDPara_TempHeat;   // PID 参数


uint16_t UserDuty = 0;        // 当前占空比（0~100），供 UI 显示
uint16_t pid_use_num = 1;     // 当前使用的 PID 组号（1~6）

/* ---- 温度斜坡控制 ---- */
uint16_t shaker_temp_rate_x10 = 20;   
// 斜坡速率（0.1℃/min）
// 来源：UI 的 P2E，每次 temp_rate 变化时
// ZDP1460.c 里 shaker_temp_rate_x10 = ZDP_param.temp_rate

double   shaker_temp_current;         
// 斜坡当前值（℃），PID 实际跟踪的值
// 启动时 = temp_measure/10，每秒逼近 temp_set_val/10


// 摇床温控参数（后期可迁移到 PARAM_Type 做持久化）全部/10 精度0.1
/* ---- PID 分区阈值（0.1℃) ---- */
int16_t t1_set_val = 100;    // 默认 10.0℃
int16_t t2_set_val = 400;    // 默认 40.0℃
int16_t shaker_act_low_limit = -200;   // 低温保护：-20℃，低于此值强制停压缩机，防结冰
int16_t shaker_act_up_limit  = 600;    // 高温强制关：60℃，高于此值强制停压缩机
uint8_t  shaker_temp_circle   = 5;     // PID 周期（秒）
uint8_t  shaker_range_t_val   = 100;   // PID 输出上限 0~100


/* ---- 压缩机内部状态 ---- */
static uint8_t  comp_state = 0;       // 压缩机当前输出：0=关，1=开
static uint16_t comp_close_cnt = 0;   // 停机后累计秒数（用于重启保护）
static uint8_t  comp_enable = 0;      // 是否允许启动：0=不允许，1=允许
static uint8_t  comp_warmup_done = 0; // 本次运行是否已放行过压缩机：0=还没开过，1=已开过

/* ---- 自整定准备阶段：等压缩机进入冻结状态并稳定后再开始计算 ---- */
#define SELF_STABLE_SEC   10    /* 进入振荡计算前的稳定观察时间（秒） */

/* 自整定阶段码，经 Z85/P85 上报给 UI 显示 */
#define SELF_PHASE_IDLE      0
#define SELF_PHASE_PREPARE   1
#define SELF_PHASE_TUNING    2
#define SELF_PHASE_DONE      3
#define SELF_TICK_PER_SEC 20    /* Shaker_Temp_Control 50ms 调用一次 → 20 tick/s */
#define SELF_STABLE_TICKS (SELF_STABLE_SEC * SELF_TICK_PER_SEC)

static uint8_t  self_prepare       = 0;   /* 1=准备中，不参与振荡计算 */
static uint16_t self_stable_cnt    = 0;   /* 压缩机状态稳定计时，50ms 单位 */
static uint16_t self_prepare_tout  = 0;   /* 准备阶段超时保护，50ms 单位 */
/* comp_close1/comp_close2（旧 T 信号+差分双锁）已由工况锁定替代 */
/* ============ 摇床物理温度范围（0.1℃ 单位） ============ */
/* 与 UI 端 temp_prog_param.h 的 SHAKER_TEMP_MIN/MAX 保持一致 */
#define SHAKER_TEMP_MIN_X10   (-200)   /* -20.0℃ */
#define SHAKER_TEMP_MAX_X10   (1000)   /* 100.0℃ */

/* ============ PID 组选择============ */
/* 压缩机工况判定：按"设定 vs 环境 + 回差"决定，只在启动/改设定时调用。
 * 返回 1=制冷工况（压缩机允许开），0=制热工况（压缩机关）。
 * 制冷工况：env-设定 > 判决值进入，< (判决值-回差)退出，防临界抖动。 */
static uint8_t Shaker_Comp_Mode_Decide(void)
{
    int16_t env = env_temp_measure;
    int16_t diff;

    if (env <= -200 || env >= 500) return 0;  /* 兜底：极端值按制热处理，正常不会再触发 */
    diff = env - temp_set_val;                 /* 环境 - 设定（0.1℃） */

    /* 工况只看"环境 vs 设定"，启动时判一次即定死；
     * 升温中是否暂不开压缩机，由 Comp_Control 运行中轮询决定 */

    /* 制冷工况：env-设定 > 判决值进制冷，< (判决值-回差)退制热 */

    if (comp_cool_mode) {
        return (diff > comp_enter_diff - comp_hyst) ? 1 : 0;
    }
    return (diff > comp_enter_diff) ? 1 : 0;
}

static uint8_t Shaker_PID_Group_Select(void)
{
    int16_t t = temp_set_val;
    uint8_t temp_zone;

    if (t <= t1_set_val) {
        temp_zone = 0;      /* 低温 */
    } else if (t <= t2_set_val) {
        temp_zone = 1;      /* 中温 */
    } else {
        temp_zone = 2;      /* 高温 */
    }

    /* 6 组：压缩机实际状态 × 温度档
     *   组 1~3 = 压缩机关 × 低/中/高
     *   组 4~6 = 压缩机开 × 低/中/高
     * 必须同时看 comp_enable：保护期内 comp_cool_mode 虽判为制冷，
     * 但压缩机还没放行，此时要用制热组参数，否则大 Kp 会让加热超调。 */
    /* 必须看实际输出 comp_state：改设定后 comp_warmup_done=0，
     * 制冷工况但升温抑制把压缩机关着，此时要用制热组参数，
     * 否则大 Kp 会让加热超调。 */
    return ((comp_cool_mode && comp_enable && comp_state) ? 3 : 0) + temp_zone + 1;
}
// ============ PID_Control（恒温箱移植）============
/*===========================================================================
 *  PID_Control：2ms tick 的 PWM 输出
 *
 *  每次调用：
 *    Count++ 达到 PeriodSet 时重算 PID，否则按 DutySet 输出 IOState
 *
 *  周期计算：
 *    PeriodSet = PID_Period × 1000 / PIDTask_TimeBase
 *              = 5s × 1000 / 2ms = 2500 tick
 *    每个 tick = 2ms，2500 tick × 2ms = 5000ms = 5s
 *===========================================================================*/
void PID_Control(PWM_PARA *PWM_Para, FLAG_PWM *Flag_PWM, PID_PARA *PID_Para, FLAG_PID *Flag_PID)
{
    if (Flag_PWM->Bit.EnablePWM)
    {
        PWM_Para->Count++;
				/* --- 周期结束：重算 PID --- */
        if (PWM_Para->Count >= PWM_Para->PeriodSet)
        {
            PWM_Para->Count = 0;

            PID_Calc(PID_Para, Flag_PID);
						
						// 周期换算：Period 秒 → tick 数
            PWM_Para->PeriodBuf = (uint16_t)(PID_Para->Period * 1000 / PIDTask_TimeBase);

						// 输出限幅
            if (PID_Para->OutVal > PID_Para->OutLimitVal)
                PID_Para->OutVal = PID_Para->OutLimitVal;
            if (PID_Para->OutVal < PID_Para->OutLimitMin)
                PID_Para->OutVal = PID_Para->OutLimitMin;
						
						// 占空比换算：OutVal 0~1 → DutyBuf 0~PeriodBuf
            PWM_Para->DutyBuf = (uint16_t)(((PID_Para->OutVal - PID_Para->OutLimitMin) /
                                            (PID_Para->OutLimitMax - PID_Para->OutLimitMin)) *
                                            PWM_Para->PeriodBuf);

            PWM_Para->PeriodSet = PWM_Para->PeriodBuf;
            PWM_Para->DutySet   = PWM_Para->DutyBuf;

            Flag_PWM->Bit.IOState = 0;
        }
        else/* --- 周期内：按占空比输出 --- */
        {
            if (PWM_Para->Count >= PWM_Para->DutySet)
                Flag_PWM->Bit.IOState = 0;// 超出占空比：关
            else
                Flag_PWM->Bit.IOState = 1;
        }
    }
}

/*===========================================================================
 *  Shaker_PWM_Task：2ms 调用（TIM1 中断）
 *
 *  两种模式：
 *    - 自整定中：IOState 由 Shaker_Temp_Control 直接全开/全关控制
 *    - 正常 PID：走 PID_Control，输出 PWM
 *
 *  valve_state 直接 = IOState，用于 UI 显示加热图标
 *===========================================================================*/
void Shaker_PWM_Task(void)
{
		/*测温故障 OR 任何报警 */
    if (flag_temp_error || flag_error_val) {
        ctrl_heat_shaker(0);
        valve_state = 0;
        FlagPWM_TempHeat.Bit.IOState = 0;
        FlagPWM_TempHeat.Bit.EnablePWM = 0;
        return;
    }
		
		
    if (FlagPWM_TempHeat.Bit.SelfAdjust)
    {
        // 自整定：IOState 由 Shaker_Temp_Control 全开/全关控制，不走 PID
        ctrl_heat_shaker(FlagPWM_TempHeat.Bit.IOState);
				valve_state = FlagPWM_TempHeat.Bit.IOState; // 同步状态给 UI
    }
    else
    {
				// 正常 PID：计算 PWM
        PID_Control(&PWMPara_TempHeat, &FlagPWM_TempHeat, &PIDPara_TempHeat, &FlagPID_TempHeat);
        ctrl_heat_shaker(FlagPWM_TempHeat.Bit.IOState);
				valve_state = FlagPWM_TempHeat.Bit.IOState; // 同步状态给 UI
    }
		
		/* ===== 风机：只要运行就一直转，直到完全停机 ===== */
    // run_state != 0 代表正在运行(1)或正在降速停机(2)
    // flag_start 代表刚按下启动但还没进入运行态的瞬间
    if (run_state != 0 || flag_start) {
        fan_delay_cnt = FAN_STOP_DELAY; // 只要在运行，就不断重置延时计数器，保证停机后还能吹一会
        ctrl_fan(1);
    } else if (fan_delay_cnt > 0) {
        // 彻底停止后（run_state==0），继续延时吹风，散去加热管余热或压缩机余冷
        fan_delay_cnt--;
        ctrl_fan(1);
    } else {
        ctrl_fan(0);  
			
    }
		    
}

/*===========================================================================
 *  Shaker_Temp_Init：上电初始化（调用一次）
 *
 *  重置所有 PID 参数为默认值、PWM 参数、压缩机状态
 *===========================================================================*/
void Shaker_Temp_Init(void)
{	
    memset(&PIDPara_TempHeat, 0, sizeof(PIDPara_TempHeat));
    PIDPara_TempHeat.OutLimitMax = 1.0;    // 输出上限
    PIDPara_TempHeat.OutLimitMin = 0.0;    // 输出下限
    PIDPara_TempHeat.OutLimitVal = 1.0;    // 输出限幅
    PIDPara_TempHeat.DeadZone    = 0.05;   // 死区（±0.05℃ 内不动作）
    PIDPara_TempHeat.IncompPara  = 0.3;    // 不完全微分系数
    PIDPara_TempHeat.Period      = shaker_temp_circle;

    memset(&FlagPWM_TempHeat, 0, sizeof(FlagPWM_TempHeat));
    memset(&PWMPara_TempHeat, 0, sizeof(PWMPara_TempHeat));
    PWMPara_TempHeat.PeriodSet = 1000;   // 默认 2 秒

    comp_state = 0;
    comp_enable = 0;
    comp_close_cnt = 0;
    comp_warmup_done = 0;
    comp_cool_mode = 0;
    flag_comp_frozen = 0;
    flag_pid_frozen  = 0;

    ctrl_heat_shaker(0);
    ctrl_comp_shaker(0);
}
/*===========================================================================
 *  Shaker_Temp_Start：start() 时调用
 *
 *  1) 按 temp_set_val 选 pid_param 组
 *  2) 初始化 PID 状态
 *  3) 斜坡起点 = 当前实测温度
 *  4) 复位压缩机状态
 *===========================================================================*/
void Shaker_Temp_Start(void)
{
		/* ---- 按温度区间选 PID 组 ---- */
    // 3 段：低温 / 中温 / 高温
		/* ---- 启动时判一次压缩机工况，再选 PID 组（6 组） ---- */
    comp_cool_mode = Shaker_Comp_Mode_Decide();
		pid_use_num = Shaker_PID_Group_Select();

		/* ---- 初始化 PID 参数（直接用稳态 PID 参数，跳过 Flag_P_Change 过渡） ---- */
    PIDPara_TempHeat.HopeVal    = (double)temp_set_val / 10;
    PIDPara_TempHeat.MeasureVal = (double)temp_measure / 10;
    PIDPara_TempHeat.Period     = shaker_temp_circle;
    PIDPara_TempHeat.Kp = (double)pid_param[pid_use_num-1].heat_p / 1000;
    PIDPara_TempHeat.Ti = (double)pid_param[pid_use_num-1].heat_i;
    PIDPara_TempHeat.Td = (double)pid_param[pid_use_num-1].heat_d / 10;

    PIDPara_TempHeat.DiffVal0 = 0;
    PIDPara_TempHeat.DiffVal1 = 0;
    PIDPara_TempHeat.DiffSum  = 0;
    PIDPara_TempHeat.POutVal  = 0;
    PIDPara_TempHeat.IOutVal  = 0;
    PIDPara_TempHeat.DOutVal  = 0;
    PIDPara_TempHeat.OutVal   = 0;

    FlagPWM_TempHeat.Word = 0;
    FlagPWM_TempHeat.Bit.EnablePWM = 1;
    FlagPWM_TempHeat.Bit.SelfInit  = 1;
    PWMPara_TempHeat.Flag_P_Change = 1;      // 触发 PID 参数过渡
    PWMPara_TempHeat.Count         = 1000;   // 立即触发首次 PID
    PWMPara_TempHeat.PeriodSet     = 1000;
    PWMPara_TempHeat.DutySet       = 0;
    PWMPara_TempHeat.DutyBuf       = 0;
    UserDuty = 0;

    // 斜坡起点 = 当前实测温度
    shaker_temp_current = (double)temp_measure / 10.0;

	/* ---- 复位压缩机输出（comp_enable 与 comp_close_cnt 都保留） ---- */
    comp_state = 0;
    /* 每次启动重新进入升温抑制判断，允许启动初期先不制冷 */
    comp_warmup_done = 0;
    /* 停机期间保护到点后 comp_enable 已置 1、cnt 已归零；
     * 这里再清 comp_enable 会导致重新等一个完整保护周期。 */

    ctrl_heat_shaker(0);
    ctrl_comp_shaker(0);
}
void Shaker_Temp_Stop(void)
{
    FlagPWM_TempHeat.Bit.EnablePWM = 0;
    FlagPWM_TempHeat.Bit.IOState   = 0;
		FlagPWM_TempHeat.Bit.SelfAdjust = 0;
    ctrl_heat_shaker(0);
    ctrl_comp_shaker(0);
    UserDuty = 0;

    /* ---- 只有压缩机正开着时才触发计时 ---- */
    if (comp_state) {
        // 压缩机开着被强制关闭  开始保护
        comp_enable = 0;
        comp_close_cnt = 0;
    }
    /* 自整定若中途停止，解冻 */
    flag_comp_frozen = 0;
    flag_pid_frozen  = 0;
    self_prepare      = 0;
    self_stable_cnt   = 0;
    self_prepare_tout = 0;
    selfturn_state    = SELF_PHASE_IDLE;
    ZDP_Transition(cmd_write, Z85, 1);   /* 上报：空闲 */
    
		FlagPWM_TempHeat.Bit.SelfInit = 1;// 下次自整定时重新初始化
}
/*===========================================================================
 *  Shaker_Temp_Control：50ms 调用
 *
 *  两大部分：
 *    A) 自整定模式（FlagPWM_TempHeat.Bit.SelfAdjust == 1）：
 *       全开/全关加热管，让温度在设定值附近振荡，
 *       检测振荡周期（PositiveCycle/MeasureCycle）和振幅（MeasureRange），
 *       调用 lib 的 PID_SelfAdjust 算出 Kp/Ti/Td
 *
 *    B) 正常 PID 模式（Flag_P_Change 1→2→3 状态机）：
 *       Flag_P_Change=1：新温度区间，切换到修正 PID 参数
 *       Flag_P_Change=2：等待 3 个偏差周期确认稳定
 *       Flag_P_Change=3：使用完整 PID 参数
 *
 *  关键变量：
 *    HopeVal    = shaker_temp_current（斜坡值，不是设定值）
 *    MeasureVal = temp_measure / 10（NTC 实测值）
 *    偏差 = HopeVal - MeasureVal，> 0 需加热，< 0 需制冷
 *===========================================================================*/
void Shaker_Temp_Control(void)
{
    static uint8_t  SelfZero_Cnt = 0;     // 自整定振荡计数（到 5 完成）
    static uint32_t Cycle_Cnt = 0;        // 全周期计数（50ms 单位）
    static uint32_t Positive_Cnt = 0;     // 正半周期计数
    static double   MinusDev_Val = 0.0;   // 当前负向极值（最低温）
    static double   PositiveDev_Val = 0.0;// 当前正向极值（最高温）
    static double   MinusDev[2];          // 存储历史负向极值
    static double   PositiveDev[2];       // 存储历史正向极值
    static uint8_t  MinusDevCnt = 0;
    static uint8_t  PositiveDevCnt = 0;
    double Diff_buff1;
    uint8_t i;

    // 每次刷新 HopeVal / MeasureVal（PID 用最新）
		/* ---- 刷新 PID 的输入：用斜坡值而非设定值 ---- */
		PIDPara_TempHeat.HopeVal    = shaker_temp_current;  // 斜坡值
		PIDPara_TempHeat.MeasureVal = (double)temp_measure / 10;// 实测值

    if (FlagPWM_TempHeat.Bit.SelfAdjust)
    {
        /*===============================================================
         *  自整定模式
         *  流程：
         *    - 偏差 > 0.05：全开加热（IOState=1），UserDuty=100
         *    - 偏差 < -0.05：全关加热（IOState=0），UserDuty=0
         *    - 每次偏差方向翻转计 1 次 SelfZero_Cnt
         *    - 5 次翻转后：算出振荡周期和振幅，调用 lib 整定
         *    - 整定完成：写回 pid_param，退出自整定
         *===============================================================*/
        Cycle_Cnt++;
				
		/* ---- 自整定初始化（写 1 后由这里清 0） ---- */
        if (FlagPWM_TempHeat.Bit.SelfInit)
        {
            /* 自整定入口（SelfAdjust=1 已确认）：按纯环境重判工况，
             * 绕开"升温中暂不制冷"的运行瞬态保护——自整定要测的是
             * 目标温度下的系统特性，不能被当前实测温度误判成制热。 */
            {
                int16_t env_st = env_temp_measure;
                if (env_st > -200 && env_st < 500)
                    comp_cool_mode = ((env_st - temp_set_val) > comp_enter_diff) ? 1 : 0;
                else
                    comp_cool_mode = 0;
            }

            /* 自整定开始：冻结压缩机与PID组，保证被控对象不变 */
            comp_frozen_state = comp_cool_mode ? 1 : 0;
            flag_comp_frozen  = 1;
            flag_pid_frozen   = 1;

            /* 重算 PID 组：Shaker_Temp_Start() 是在压缩机放行前算的组号
             * （comp_enable=0、comp_state=0），必然落到"压缩机关"的组1~3。
             * 之后自整定冻结组号、压缩机开启也不重算，导致制冷工况整定结果
             * 被存进组1，运行时压缩机一开就走组4，整定结果完全用不上。
             * 这里按重判后的 comp_cool_mode 归档，不看 comp_state。 */
            {
                int16_t st_t = temp_set_val;
                uint8_t st_zone = (st_t <= t1_set_val) ? 0 :
                                  ((st_t <= t2_set_val) ? 1 : 2);
                pid_use_num = (uint8_t)((comp_cool_mode ? 3 : 0) + st_zone + 1);
            }

            /* 进入准备阶段：保护计时未到时压缩机还是关的，此时不能开始算，
             * 否则保护到点压缩机会突然开，振荡曲线被阶跃污染（参考冻干机两段式） */
            self_prepare      = 1;
            self_stable_cnt   = 0;
            self_prepare_tout = 0;
            selfturn_state    = SELF_PHASE_PREPARE;
            ZDP_Transition(cmd_write, Z85, 1);   /* 上报：准备中 */

            FlagPWM_TempHeat.Bit.IOState = 0;

            FlagPWM_TempHeat.Bit.SelfInit = 0;
            shaker_temp_current      = (double)temp_set_val / 10.0;
            PIDPara_TempHeat.HopeVal = shaker_temp_current;
            if (PIDPara_TempHeat.HopeVal > PIDPara_TempHeat.MeasureVal) {
                FlagPWM_TempHeat.Bit.IOState = 1;
                FlagPWM_TempHeat.Bit.DiffState = 0;
                UserDuty = 100;
            } else {
                FlagPWM_TempHeat.Bit.IOState = 0;
                FlagPWM_TempHeat.Bit.DiffState = 1;
                UserDuty = 0;
            }
            SelfZero_Cnt = 0;
            Cycle_Cnt = 0;
            FlagPWM_TempHeat.Bit.DiffStateUpdata = 0;
        }

        /* ---- 准备阶段：压缩机未进入冻结状态前，不做任何自整定计算 ---- */
        if (self_prepare) {
            uint16_t delay = comp_pro_dalay;
            uint32_t tout_ticks;
            uint8_t  enter_calc  = 0;
            uint8_t  ready       = 0;
            uint8_t  force_ready = 0;

            /* SelfInit 里按偏差设过 IOState，准备阶段必须压回 0：
             * 否则等压缩机期间加热管已经在全开，白等还会干扰温度。 */
            FlagPWM_TempHeat.Bit.IOState = 0;
            UserDuty = 0;
            if (delay < 1) delay = 60;
            /* comp_pro_dalay 在 UI 可设 1~600s，超时跟着当前值算，
             * 另加 60s 冗余：覆盖通信延迟、压缩机启动和温度回落。 */
            tout_ticks = ((uint32_t)delay + 30) * 20;   /* 20 tick = 1s */
            if (tout_ticks > 660UL * 20) tout_ticks = 660UL * 20;


            if (++self_prepare_tout >= tout_ticks) {
                /* 超时无压缩机反馈：按强制就绪处理 */
                force_ready = 1;
            } else if (!comp_frozen_state ||
                       (comp_enable && comp_state == comp_frozen_state)) {
                ready = 1;
            }
            /* 所有路径在计算前共用同一个稳定窗口 */
            if (ready || force_ready) {
                if (++self_stable_cnt >= SELF_STABLE_TICKS) {
                    enter_calc = 1;
                }
            } else {
                self_stable_cnt = 0;
            }

            if (enter_calc) {
                self_prepare      = 0;
                self_stable_cnt   = 0;
                self_prepare_tout = 0;
                selfturn_state    = SELF_PHASE_TUNING;
                ZDP_Transition(cmd_write, Z85, 1);   /* 上报：整定中 */

                /* 以当前实测为起点，重置振荡判定 */
                SelfZero_Cnt = 0;
                Cycle_Cnt = 0;
                Positive_Cnt = 0;
                MinusDevCnt = 0;
                PositiveDevCnt = 0;
                MinusDev_Val = PIDPara_TempHeat.MeasureVal;
                PositiveDev_Val = PIDPara_TempHeat.MeasureVal;
                FlagPWM_TempHeat.Bit.DiffStateUpdata = 0;
                if (PIDPara_TempHeat.HopeVal > PIDPara_TempHeat.MeasureVal) {
                    FlagPWM_TempHeat.Bit.IOState = 1;
                    FlagPWM_TempHeat.Bit.DiffState = 0;
                } else {
                    FlagPWM_TempHeat.Bit.IOState = 0;
                    FlagPWM_TempHeat.Bit.DiffState = 1;
                }
                /* 不 return：本 tick 直接进入振荡计算 */
            } else {
                return;
            }
        }
				/* ---- 偏差方向判定：> 0.05 加热，< -0.05 停止 ---- */
        if ((PIDPara_TempHeat.HopeVal - PIDPara_TempHeat.MeasureVal) > 0.05) {
            FlagPWM_TempHeat.Bit.IOState = 1;
            if (FlagPWM_TempHeat.Bit.DiffState) {
                FlagPWM_TempHeat.Bit.DiffState = 0;
                FlagPWM_TempHeat.Bit.DiffStateUpdata = 1;
            }
            UserDuty = 100;
        } else if ((PIDPara_TempHeat.HopeVal - PIDPara_TempHeat.MeasureVal) < -0.05) {
            FlagPWM_TempHeat.Bit.IOState = 0;
            Positive_Cnt++;
            if (!FlagPWM_TempHeat.Bit.DiffState) {
                FlagPWM_TempHeat.Bit.DiffState = 1;
                FlagPWM_TempHeat.Bit.DiffStateUpdata = 1;
            }
            UserDuty = 0;
        }

				/* ---- 找极值 ---- */
        if (SelfZero_Cnt >= 1) {
            if (PIDPara_TempHeat.MeasureVal < MinusDev_Val)
                MinusDev_Val = PIDPara_TempHeat.MeasureVal;
            if (PIDPara_TempHeat.MeasureVal > PositiveDev_Val)
                PositiveDev_Val = PIDPara_TempHeat.MeasureVal;
        }

				 /* ---- 每次方向翻转：计数，累积极值 ---- */
        if (FlagPWM_TempHeat.Bit.DiffStateUpdata)
        {
            FlagPWM_TempHeat.Bit.DiffStateUpdata = 0;
            SelfZero_Cnt++;

            if (SelfZero_Cnt == 3) {// 第 3 次翻转后清零周期计数
                Cycle_Cnt = 0;
                Positive_Cnt = 0;
            }
            if (SelfZero_Cnt == 1) {// 第 1 次：重置极值记录
                Cycle_Cnt = 0;
                Positive_Cnt = 0;
                MinusDev_Val    = PIDPara_TempHeat.MeasureVal;
                PositiveDev_Val = PIDPara_TempHeat.MeasureVal;
                MinusDevCnt = 0;
                PositiveDevCnt = 0;
            } else {
                if (FlagPWM_TempHeat.Bit.DiffState)
                    MinusDev[MinusDevCnt++] = MinusDev_Val;
                else
                    PositiveDev[PositiveDevCnt++] = PositiveDev_Val;

                MinusDev_Val    = PIDPara_TempHeat.MeasureVal;
                PositiveDev_Val = PIDPara_TempHeat.MeasureVal;

                if (SelfZero_Cnt >= 5) {
									/* ---- 5 次翻转完成：算周期和振幅，调用 lib ---- */
                    SelfZero_Cnt = 0;
                    // 摇床 50ms 调用一次，Cycle_Cnt 每单位 = 50ms。
                    // 恒温箱 5ms 调用一次，除数 /80 → 80 × 5ms = 400ms。
                    // 摇床要保持同样的 400ms 物理量，除数 = 400ms / 50ms = 8。
                    // 若将来调用周期变化，除数按 400ms / 新周期 重新算。
                    PIDPara_TempHeat.MeasureCycle  = (double)Cycle_Cnt    / 8;
                    PIDPara_TempHeat.PositiveCycle = (double)Positive_Cnt / 8;
                    Cycle_Cnt = 0;

										// 负向极值平均
                    MinusDev_Val = 0;
                    for (i = 1; i < MinusDevCnt; i++)
                        MinusDev_Val += MinusDev[i];
                    MinusDev_Val /= (double)(MinusDevCnt - 1);

										// 正向极值平均
                    PositiveDev_Val = 0;
                    for (i = 1; i < PositiveDevCnt; i++)
                        PositiveDev_Val += PositiveDev[i];
                    PositiveDev_Val /= (double)(PositiveDevCnt - 1);

										// 振幅 = (最高 - 最低) / 2
                    PIDPara_TempHeat.MeasureRange = (PositiveDev_Val - MinusDev_Val) / 2.0;
						
										// 调用 lib 自整定
                    PID_SelfAdjust(&PIDPara_TempHeat);
										/* ===== 只写快照，不覆盖 pid_param[]，不写 flash ===== */
										shaker_st_result_group = (uint8_t)(pid_use_num - 1);
										shaker_st_result_kp    = (uint16_t)(PIDPara_TempHeat.Kp * 1000.0);
										shaker_st_result_ti    = (uint16_t)(PIDPara_TempHeat.Ti * 10.0);
										shaker_st_result_td    = (uint16_t)(PIDPara_TempHeat.Td * 10.0);
										shaker_st_result_ratio = 15;    // 后面 ratio 逻辑覆盖
										
										/* 比例修正因子：算出来直接放快照 */
										if (PositiveDevCnt >= 2 && MinusDevCnt >= 2) {
												double ratio = 10.0 * (PositiveDev[0] - MinusDev[0]) /
																							(PositiveDev[1] - MinusDev[1]);
												if (ratio > 99) ratio = 99;
												if (ratio < 1)  ratio = 1;
												shaker_st_result_ratio = (uint16_t)ratio;
										} else {
												shaker_st_result_ratio = 15;   /* 兜底默认值 */
										}
										
										shaker_st_result_temp  = temp_set_val;   /* 自整定时的设定温度（0.1℃）*/
										shaker_st_result_speed = v_set_val;      /* 自整定时的设定转速（rpm）*/

										
                    selfturn_state = SELF_PHASE_DONE;
                    ZDP_Transition(cmd_write, Z85, 1);        /* 上报：完成 */

                    ZDP_Transition(cmd_special, ZA9, 1);     /* 摇床专用上报 */
                    // 退出自整定，转入正常 PID

                    /* 自整定完成：解冻压缩机与PID组 */
                    flag_comp_frozen = 0;
                    flag_pid_frozen  = 0;
                    self_prepare      = 0;
                    self_stable_cnt   = 0;
                    self_prepare_tout = 0;
                    FlagPWM_TempHeat.Bit.SelfAdjust = 0;
                    FlagPWM_TempHeat.Bit.EnablePWM  = 1;
                    PWMPara_TempHeat.Flag_P_Change  = 1;
                    PWMPara_TempHeat.Count          = 1000;
                }
            }
        }
    }
    else
    {
        /*===============================================================
         *  正常 PID 模式
         *  状态机（Flag_P_Change）：
         *    1 → 新温度区间，切换到修正 PID 参数（Kp/Ti/Td 除以 Ratio）
         *    2 → 等 3 个偏差周期确认稳定
         *    3 → 使用完整 PID 参数（Kp=heat_p/1000 等）
         *
         *  为什么要切换？
         *    - 刚进入新区间时用修正参数（抑制超调）
         *    - 稳定后切回完整参数（消除稳态误差）
         *===============================================================*/
        /* ---- 恢复 EnablePWM：运行中，或温控已在工作（门开暂停场景） ---- */
            if ((run_state == 1|| FlagPWM_TempHeat.Bit.EnablePWM)
                    && !flag_temp_error
                    && !flag_error_val
                    && (!lid_check || flag_error_door))
            {
                    FlagPWM_TempHeat.Bit.EnablePWM = 1;
            }
        PIDPara_TempHeat.OutLimitVal = (double)shaker_range_t_val / 100.0;
        PIDPara_TempHeat.Period      = shaker_temp_circle;
				
				/* ---- 3 状态检查：偏差够大就重新走 1→2→3 ---- */
        if (PWMPara_TempHeat.Flag_P_Change == 3) {
            Diff_buff1 = PIDPara_TempHeat.OutLimitVal /
                         ((double)pid_param[pid_use_num-1].heat_p /
                          (100.0 * pid_param[pid_use_num-1].Ratio_Kp));//输出占空比/修正比例系数
						if (Diff_buff1 < 1.0) Diff_buff1 = 1.0;										 
												 
            if (fabs(PIDPara_TempHeat.HopeVal - PIDPara_TempHeat.MeasureVal) >= Diff_buff1)//温度差
                PWMPara_TempHeat.Flag_P_Change = 1; // 偏差变大，回退到修正参数
        }
				
				/* ---- 状态 1：初始化偏差方向 ---- */
        if (PWMPara_TempHeat.Flag_P_Change == 1) {
            if (PIDPara_TempHeat.HopeVal > PIDPara_TempHeat.MeasureVal)
                FlagPWM_TempHeat.Bit.DiffState = 0;// 需加热
            else
                FlagPWM_TempHeat.Bit.DiffState = 1;// 需制冷
            SelfZero_Cnt = 0;
            PWMPara_TempHeat.Flag_P_Change = 2;
        }
				/* ---- 状态 2：等待 3 个偏差周期 ---- */				
				else if (PWMPara_TempHeat.Flag_P_Change == 2) {
            if ((PIDPara_TempHeat.HopeVal - PIDPara_TempHeat.MeasureVal) > 0.05) {
                if (FlagPWM_TempHeat.Bit.DiffState) {
                    FlagPWM_TempHeat.Bit.DiffState = 0;
                    FlagPWM_TempHeat.Bit.DiffStateUpdata = 1;
                }
            } else if ((PIDPara_TempHeat.HopeVal - PIDPara_TempHeat.MeasureVal) < -0.05) {
                if (!FlagPWM_TempHeat.Bit.DiffState) {
                    FlagPWM_TempHeat.Bit.DiffState = 1;
                    FlagPWM_TempHeat.Bit.DiffStateUpdata = 1;
                }
            }
            if (FlagPWM_TempHeat.Bit.DiffStateUpdata) {
                SelfZero_Cnt++;
                FlagPWM_TempHeat.Bit.DiffStateUpdata = 0;
                if (SelfZero_Cnt >= 3)
                    PWMPara_TempHeat.Flag_P_Change = 3;// 进入完整参数
            }
        }
				
				/* ---- 参数选择 ---- */
        if (PWMPara_TempHeat.Flag_P_Change < 3) {
					
						// 修正参数：Kp / (100 × Ratio)，抑制超调
            PIDPara_TempHeat.Kp = (double)pid_param[pid_use_num-1].heat_p /
                                  (100.0 * pid_param[pid_use_num-1].Ratio_Kp);
            PIDPara_TempHeat.Ti = (double)pid_param[pid_use_num-1].heat_i *
                                  pid_param[pid_use_num-1].Ratio_Kp / 10;
            PIDPara_TempHeat.Td = (double)pid_param[pid_use_num-1].heat_d *
                                  pid_param[pid_use_num-1].Ratio_Kp / 100;
        } else {
						// 完整参数
            PIDPara_TempHeat.Kp = (double)pid_param[pid_use_num-1].heat_p / 1000;
            PIDPara_TempHeat.Ti = (double)pid_param[pid_use_num-1].heat_i;
            PIDPara_TempHeat.Td = (double)pid_param[pid_use_num-1].heat_d / 10;
        }

        UserDuty = (uint16_t)(PIDPara_TempHeat.OutVal * 100);
    }
}


/*===========================================================================
 *  Shaker_Comp_Control：1000ms 调用
 *
 *  工况锁定方案（2026-12-04）：
 *    第一层：comp_enable（停机重启保护，comp_pro_dalay 秒）
 *    第二层：comp_cool_mode（启动/改设定时按"设定 vs 环境 + 回差"判定一次）
 *      - 制冷工况：压缩机持续开，直到工况改变
 *      - 制热工况：压缩机关
 *      - 低温保护：实测 < shaker_act_low_limit 强制关（防结冰）
 *    自整定期间：由 flag_comp_frozen 冻结，完全不判，保证被控对象不变
 *===========================================================================*/
void Shaker_Comp_Control(void)
{
    /* 测温故障：强制关压缩机，完整复位 */
    if (flag_temp_error || flag_error_val) {
        if (comp_state) {
            comp_state     = 0;
            comp_enable    = 0;
            comp_close_cnt = 0;
        }
        ctrl_comp_shaker(0);
        comp_out_state = 0;
        return;
    }

    /* 自整定期间：保持冻结状态，完全不判压缩机，保证被控对象不变 */
    if (flag_comp_frozen) {
        int16_t temp_frozen = temp_measure;
        if (temp_frozen < shaker_act_low_limit || temp_frozen > shaker_act_up_limit) {
            /* 只有压缩机确实开着才触发保护计时，避免未开机时反复清零 */
            if (comp_state) {
                comp_state = 0;
                comp_enable = 0;
                comp_close_cnt = 0;
            }
        } else if (comp_frozen_state) {
            if (comp_enable == 0) {
                comp_close_cnt++;
                uint16_t restart_delay = comp_pro_dalay;
                if (restart_delay < 1) restart_delay = 60;
                if (comp_close_cnt >= restart_delay) {
                    comp_enable = 1;
                    comp_close_cnt = 0;
                }
            }
            comp_state = comp_enable ? 1 : 0;
        } else {
            /* 自整定时压缩机本就不开，不触发保护计时 */
            if (comp_state) {
                comp_state = 0;
                comp_enable = 0;
                comp_close_cnt = 0;
            }
        }
        ctrl_comp_shaker(comp_state);
        comp_out_state = comp_state;
        return;
    }

    int16_t temp_comp_val = temp_measure;   /* 实测温度（0.1℃） */

    /*========== 第一层：重启保护 ==========*/
    if (comp_enable == 0) {
        comp_close_cnt++;
        uint16_t restart_delay = comp_pro_dalay;   /* UI 下发 P37，单位秒 */
        if (restart_delay < 1) restart_delay = 60;
        if (comp_close_cnt >= restart_delay) {
            comp_enable = 1;
            comp_close_cnt = 0;
        }
    }

    if (run_state == 1 || FlagPWM_TempHeat.Bit.EnablePWM)
    {
        /*========== 第二层：工况锁定 ==========*/
        /* 压缩机状态只由 comp_cool_mode 决定，不再随实测温度穿越偏差带启停。
         * 低温保护仍保留：低于动作下限强制关，防结冰。 */
        if (temp_comp_val < shaker_act_low_limit ||
            temp_comp_val > shaker_act_up_limit) {
            /* 低温防结冰 / 高温强制关：超范围一律关压缩机 */
            if (comp_state) {
                comp_state = 0;
                comp_enable = 0;
                comp_close_cnt = 0;
            }
        } else if (comp_cool_mode && comp_enable) {
            /* 制冷工况：持续开机，直到工况改变或低温保护。
             * 升温抑制只针对启动初期或改设定/切段后：本次还没开过压缩机时，
             * 实测低于设定超过提前量先不制冷；温差大于保持温差时才关正在运行的压缩机。
             * 温差 ≤ 保持温差：切段/改设定不关压缩机，保持连续运行。
             * 温差 > 保持温差：关压缩机进入升温阶段，待温度升到
             * (设定 − 提前量) 时提前开压缩机，抑制升温超调；
             * 若关的是正在运行的压缩机，转入重启保护（comp_enable 清 0）。 */
            if (!comp_warmup_done &&
                temp_comp_val < temp_set_val - comp_advance &&
                (!comp_state || temp_comp_val < temp_set_val - comp_keep_diff)) {
                if (comp_state) {
                    comp_enable = 0;      /* 真停机：进入 comp_pro_dalay 重启保护 */
                    comp_close_cnt = 0;
                }
                comp_state = 0;   /* 升温阶段先不制冷 */
            } else {
                comp_state = 1;
                comp_warmup_done = 1;   /* 已放行，本运行周期不再抑制 */
            }
        } else {
            /* 制热工况：压缩机关 */
            if (comp_state) {
                comp_state = 0;
                comp_enable = 0;
                comp_close_cnt = 0;
            }
        }
    }
    else
    {
        /* 非运行态：强制关 */
        if (comp_state) {
            comp_state = 0;
            comp_enable = 0;
            comp_close_cnt = 0;
        }
    }

    ctrl_comp_shaker(comp_state);
    comp_out_state = comp_state;
}
/*===========================================================================
 *  Shaker_Temp_Slope_Calc：1000ms 调用
 *
 *  温度斜坡控制：
 *    shaker_temp_current 按 rate（℃/min）每秒向 temp_set_val 逼近
 *
 *  关键：斜坡是独立累加变量，不是从实测重算。一旦启动，
 *        shaker_temp_current 就沿着自己的路径爬，与 temp_measure 脱离。
 *        所以目标温度或斜率改变时，必须把斜坡起点重置为当前实测温度，
 *        否则它会从"历史位置"继续爬，导致响应延迟。
 *
 *  定值模式：用户手动改设定 → 触发重置
 *  程序模式：段切换（目标或 rate 改变）→ 自动触发重置
 *            若跨温区（pid_use_num 变），同时重选 PID 组并重置 PID 状态
 *===========================================================================*/
void Shaker_Temp_Slope_Calc(void)
{
    double target = (double)temp_set_val / 10.0;
    double rate   = (double)shaker_temp_rate_x10 / 10.0;

    /* ===== 环境分区防抖：新组持续 10 秒才切换 ===== */
    static uint8_t pid_pending_cnt = 0;
    static uint8_t pid_pending_num = 0xFF;   /* 0xFF = 无待切换 */

    /* 自整定期间锁定 PID 组 */
    uint8_t new_pid_num = Shaker_PID_Group_Select();

    if (!flag_pid_frozen && new_pid_num != pid_use_num) {
        if (new_pid_num == pid_pending_num) {
            pid_pending_cnt++;
            if (pid_pending_cnt >= 10) {
                pid_pending_cnt = 0;
                pid_pending_num = 0xFF;
                pid_use_num = new_pid_num;

                PIDPara_TempHeat.Kp = (double)pid_param[pid_use_num-1].heat_p / 1000;
                PIDPara_TempHeat.Ti = (double)pid_param[pid_use_num-1].heat_i;
                PIDPara_TempHeat.Td = (double)pid_param[pid_use_num-1].heat_d / 10;

                PIDPara_TempHeat.DiffVal0 = 0;
                PIDPara_TempHeat.DiffVal1 = 0;
                PIDPara_TempHeat.DiffSum  = 0;
                PIDPara_TempHeat.POutVal  = 0;
                PIDPara_TempHeat.IOutVal  = 0;
                PIDPara_TempHeat.DOutVal  = 0;
                PIDPara_TempHeat.OutVal   = 0;

                PWMPara_TempHeat.Flag_P_Change = 3;
            }
        } else {
            pid_pending_num = new_pid_num;
            pid_pending_cnt = 1;
        }
    } else {
        pid_pending_cnt = 0;
        pid_pending_num = 0xFF;
    }

    if (last_set_val != temp_set_val || last_rate != shaker_temp_rate_x10) {
        /* 改设定：重判压缩机工况（运行中唯一重判时机） */
        if (!flag_pid_frozen) {
            comp_cool_mode = Shaker_Comp_Mode_Decide();
            comp_warmup_done = 0;   /* 改设定后重新允许升温抑制 */
        }
        last_set_val = temp_set_val;
        last_rate    = shaker_temp_rate_x10;
        shaker_temp_current = (double)temp_measure / 10.0;

        PIDPara_TempHeat.DiffVal0 = 0;
        PIDPara_TempHeat.DiffVal1 = 0;
        PIDPara_TempHeat.DiffSum  = 0;
        PIDPara_TempHeat.POutVal  = 0;
        PIDPara_TempHeat.IOutVal  = 0;
        PIDPara_TempHeat.DOutVal  = 0;
        PIDPara_TempHeat.OutVal   = 0;

        /* 改设定后重新走修正参数过渡，抑制升温段超调 */
        PWMPara_TempHeat.Flag_P_Change = 1;
    }


    /* ===== 斜率兜底 + 斜坡推进 ===== */
    if (FlagPWM_TempHeat.Bit.SelfAdjust) {   /* 自整定：目标直接对齐设定值，不做慢斜坡 */
        shaker_temp_current = target;
    } else if (shaker_temp_rate_x10 == 0) {  /* 0 = 不按斜率，直接对齐目标 */
        shaker_temp_current = target;
    } else {
        if (rate < 0.1)  rate = 0.1;
        if (rate > 20.0) rate = 20.0;

        double step = rate / 60.0;
        if (shaker_temp_current < target - 0.05) {
            shaker_temp_current += step;
            if (shaker_temp_current > target) shaker_temp_current = target;
        } else if (shaker_temp_current > target + 0.05) {
            shaker_temp_current -= step;
            if (shaker_temp_current < target) shaker_temp_current = target;
        } else {
            shaker_temp_current = target;
        }
    }
}