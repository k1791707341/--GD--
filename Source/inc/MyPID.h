#ifndef __MYPID_H
#define __MYPID_H

typedef union{
	unsigned short int Word; 
	struct{
		unsigned	POutPolar:		1;//正/反作用
		unsigned	FlagNewTemp:		1;//判断是否是新设定了温度值
	}Bit;
}FLAG_PID;


typedef struct {
	double	HopeVal;//目标值
	double	MeasureVal;//测量值
	double  OutVal;//输出值

	double	Period;//周期,单位秒
	double	Kp;//比例系数
	double  Ti;//积分时间
	double 	Td;//微分时间

	double  Ki;//积分系数
	double  Kd;//微分系数

	double 	POutVal;
	double 	IOutVal;
	double 	DOutVal;

	double	DiffVal0;//历史偏差
	double	DiffVal1;//当前偏差
	double  DiffSum;//总偏差

 	float 	OutLimitMax;//输出最大值
	float  	OutLimitMin;//输出最小值
	float 	OutLimitVal;//输出限幅

	float  	DeadZone;//死区范围
	float  	IncompPara;//不完全微分系数,0-1的范围

	double  MeasureCycle;
	double  PositiveCycle;
	double	MeasureRange;
}PID_PARA;

extern double PID_Calc(PID_PARA *PID_Para,FLAG_PID *Flag_PID);
extern void PID_SelfAdjust(PID_PARA *PID_Para);

#endif
