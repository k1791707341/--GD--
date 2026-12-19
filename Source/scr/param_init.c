#include "param_init.h"
#include "main_para.h"	
#include "temp_shaker.h"

extern void Delay_us(uint16_t time_us);

#define FLASHOPKEY	0x20240905U

uint32_t *ptrd;
uint32_t address = 0x00;

__align(4) PARAM_Type para_save;
//calculate the num of page to be programmed/erased 
uint32_t word_num = ((FMC_PAGE_SIZE) >> 2);

uint8_t fmc_erase_pages(uint32_t FMC_START_ADDR)
{
	uint32_t i;
	uint8_t Result = 0;

    /* unlock the flash program/erase controller */
	fmc_unlock();
    /* clear all pending flags */
	fmc_flag_clear(FMC_FLAG_BANK0_END);
	fmc_flag_clear(FMC_FLAG_BANK0_WPERR);
	fmc_flag_clear(FMC_FLAG_BANK0_PGERR);
    /* erase the flash pages */

	fmc_page_erase(FMC_START_ADDR);
	fmc_flag_clear(FMC_FLAG_BANK0_END);
	fmc_flag_clear(FMC_FLAG_BANK0_WPERR);
	fmc_flag_clear(FMC_FLAG_BANK0_PGERR);
	
    /* lock the main FMC after the erase operation */
	fmc_lock();
	
	ptrd = (uint32_t *)FMC_START_ADDR;
	for(i = 0; i < word_num; i++)
	{
		if(0xFFFFFFFF != (*ptrd))
		{
			Result = 1;
			break;
		}
		else
		{
			ptrd++;
		}
	}
	return Result;
}
// 向 Flash 指定位置写数据（写完自动回读校验）
//			prog_addr   相对页起点的字偏移（×4 得字节地址）
//            prog_data   待写入的数据缓冲区
//            Len         写入长度（单位：字，1 字 = 4 字节）
uint8_t fmc_write(uint32_t FMC_START_ADDR,uint32_t prog_addr,uint32_t* prog_data,uint16_t Len)
{
	uint16_t i;
	uint8_t Result = 0;
    /* unlock the flash program/erase controller */
	fmc_unlock();
	address = FMC_START_ADDR+prog_addr*4;
	for(i=0;i<Len;i++)
	{
		fmc_word_program(address, prog_data[i]);
		address += 4;
		fmc_flag_clear(FMC_FLAG_BANK0_END);
		fmc_flag_clear(FMC_FLAG_BANK0_WPERR);
		fmc_flag_clear(FMC_FLAG_BANK0_PGERR); 
	}
	/* lock the main FMC after the program operation */
	fmc_lock();
	ptrd= (uint32_t *)(FMC_START_ADDR+prog_addr);
	for( i=0;i<Len;i++ )
	{
		if( *ptrd != prog_data[i] ) 
		{
			Result = 1;
			break;
		}
		else
		{
			ptrd++;
		}
	}
	return Result;
}

void fmc_read(uint32_t FMC_START_ADDR,uint32_t prog_addr,uint32_t* prog_data,uint16_t Len)
{
	uint16_t i;
	
	ptrd = (uint32_t*)(FMC_START_ADDR+prog_addr*4);
	for( i=0;i<Len;i++ )
	{
		prog_data[i]=*ptrd;
		ptrd++;
	}
}

// 擦除 USB 分区所在页：先读出前 2 个字（保留原内容），第 3 个字写入 0xFFFFFFFF-fac 作标记，擦除后把这 3 个字写回
void fmc_usb_erase(uint8_t fac)
{
	uint8_t i;
	uint32_t prog_data[4]={0,0,0,0};
	
	ptrd = (uint32_t*)(FMC_USB_START_ADDR);
	for( i=0;i<2;i++ )
	{
		prog_data[i]=*ptrd;
		ptrd++;
	}
	prog_data[2]=0xFFFFFFFF-fac;
	
	 /* unlock the flash program/erase controller */
	fmc_unlock();
    /* clear all pending flags */
	fmc_flag_clear(FMC_FLAG_BANK0_END);
	fmc_flag_clear(FMC_FLAG_BANK0_WPERR);
	fmc_flag_clear(FMC_FLAG_BANK0_PGERR);
    /* erase the flash pages */

	fmc_page_erase(FMC_USB_START_ADDR);
	fmc_flag_clear(FMC_FLAG_BANK0_END);
	fmc_flag_clear(FMC_FLAG_BANK0_WPERR);
	fmc_flag_clear(FMC_FLAG_BANK0_PGERR);
	
    /* lock the main FMC after the erase operation */
	fmc_lock();	
	
	fmc_unlock();
	address = FMC_USB_START_ADDR;
	for(i=0;i<3;i++)
	{
		fmc_word_program(address, prog_data[i]);
		address += 4;
		fmc_flag_clear(FMC_FLAG_BANK0_END);
		fmc_flag_clear(FMC_FLAG_BANK0_WPERR);
		fmc_flag_clear(FMC_FLAG_BANK0_PGERR); 
	}
	/* lock the main FMC after the program operation */
	fmc_lock();
}

void USB_UPDATA(uint8_t fac)
{
	fmc_usb_erase(fac);
	Delay_us(100);
	NVIC_SystemReset();
}

void set_param(void)
{
	uint32_t crc_cache;
	
	crc_cache=FLASHOPKEY;
	
	para_save.temp_set_val=temp_set_val;
	
	para_save.comm_mode=comm_mode;
	
	para_save.freq_rata=freq_rata;
	para_save.brk_pwm=brk_pwm;
	para_save.brk_time=brk_time;
	para_save.start_freq=start_freq;
	para_save.start_volt=start_volt;
	
	para_save.star_pwm=star_pwm;
	
	para_save.ksp=ksp;
	para_save.ksi=ksi;
	
	para_save.vfd_model=vfd_model;
	
	para_save.gear_ratio=gear_ratio;
	
	para_save.flag_rot_apart=flag_rot_apart;
	para_save.start_angle=start_angle;
	para_save.angle_diff=angle_diff;
	
	para_save.HL_switch_sel=HL_switch_sel;
	
	para_save.lid_check=lid_check;
	para_save.lid_polar=lid_polar;
	para_save.lock_mode=lock_mode;
	para_save.open_time=open_time;
	
	para_save.cool_sel=cool_sel;
	para_save.cool_mode=cool_mode;

	para_save.comp_state_power_on=comp_state_power_on;
	para_save.temp_ctrl_type=temp_ctrl_type;
	para_save.signal_polar=signal_polar;
	
	para_save.diff_high=diff_high;
	para_save.diff_low=diff_low;
	para_save.rate_disp=rate_disp;
	para_save.heat_time=heat_time;
	para_save.temp_devi=temp_devi;
	
	para_save.temp_seve_Kp=temp_seve_Kp;
	para_save.temp_seve_Ki=temp_seve_Ki;
	para_save.temp_seve_N=temp_seve_N;
	
	para_save.comp_pro_dalay=comp_pro_dalay;
	para_save.comp_open_dalay=comp_open_dalay;
	para_save.comp_close_dalay=comp_close_dalay;
	para_save.comp_standby_dalay=comp_standby_dalay;
	
	para_save.temp_method=temp_method;
	para_save.interface_sel=interface_sel;
	
	para_save.open_act_times=open_act_times;
	para_save.comp_model_sel=comp_model_sel;
	
	/* ---- 摇床 PID 参数：pid_param[] 拷贝到 para_save ---- */
    for (int i = 0; i < 6; i++) {
        para_save.shaker_pid[i].heat_p   = pid_param[i].heat_p;
        para_save.shaker_pid[i].heat_i   = pid_param[i].heat_i;
        para_save.shaker_pid[i].heat_d   = pid_param[i].heat_d;
        para_save.shaker_pid[i].ratio_kp = pid_param[i].Ratio_Kp;
    }

    /* ---- 摇床边界：把全局 shaker_* 拷贝到 para_save.shaker_cfg ---- */
    para_save.shaker_cfg.t1_set_val     = t1_set_val;
    para_save.shaker_cfg.t2_set_val     = t2_set_val;
    para_save.shaker_cfg.act_low_limit  = shaker_act_low_limit;
    para_save.shaker_cfg.act_up_limit   = shaker_act_up_limit;
    para_save.shaker_cfg.comp_enter_diff= comp_enter_diff;
    para_save.shaker_cfg.comp_hyst      = comp_hyst;
    para_save.shaker_cfg.temp_circle    = shaker_temp_circle;
    para_save.shaker_cfg.range_t_val    = shaker_range_t_val;
    para_save.shaker_cfg.temp_rate_x10  = shaker_temp_rate_x10;
    para_save.shaker_cfg.comp_keep_diff = comp_keep_diff;
    para_save.shaker_cfg.comp_advance   = comp_advance;

	
	fmc_erase_pages(FMC_PARAM_START_ADDR);
	fmc_write(FMC_PARAM_START_ADDR,1,(uint32_t*)&para_save,sizeof(para_save)>>2);
	fmc_write(FMC_PARAM_START_ADDR,0,&crc_cache,1);
}

void reset_param(void)
{
	temp_set_val=50;
	
	comm_mode=0;
	
	freq_rata=220;
	brk_pwm=4;
	brk_time=2;
	start_freq=20;
	start_volt=5;
	
	star_pwm=30;
	
	ksp=7;
	ksi=5;
	
	vfd_model=0;
	
	gear_ratio=1000;
	
	flag_rot_apart=0;
	start_angle=30;
	angle_diff=10;
	
	HL_switch_sel=0;
	
	lid_check=1;
	lid_polar=0;
	lock_mode=0;
	open_time=20;
	
	cool_sel=2;
	cool_mode=1;
	
	comp_state_power_on=0;
	temp_ctrl_type=0;
	signal_polar=0;//信号极性
	
	diff_high=10;
	diff_low=10;
	rate_disp=1;//显示斜率
	heat_time=0;//加热时间
	temp_devi=0;//温度校准

	temp_seve_Kp=0.038;
	temp_seve_Ki=0.004;
	temp_seve_N=7.375;
	
	comp_pro_dalay=60;
	comp_open_dalay=10;
	comp_close_dalay=3;
	comp_standby_dalay=0;
	
	temp_method=0;
	interface_sel=0;
	
	open_act_times=0;
	comp_model_sel=1;
	    /* ---- 摇床 PID 出厂默认值（仅 GD 自身 Flash CRC 失败时生效；
     *      正常上电 1~2 秒内会被 UI 的 P50~P67 覆盖，不参与实际控温） ---- */

	/* ---- 摇床 PID 参数默认值 ---- */
    /* ---- 摇床 PID 全部初始化 ---- */
    for (int i = 0; i < 6; i++) {
        pid_param[i].heat_p   = 500;
        pid_param[i].heat_i   = 3000;
        pid_param[i].heat_d   = 500;
        pid_param[i].Ratio_Kp = 15;
    }

    /* ---- 摇床边界全部初始化（温度单位 0.1℃）---- */
    t1_set_val           = 100;
    t2_set_val           = 300;
    shaker_act_low_limit = -200;
    shaker_act_up_limit  = 400;
    comp_enter_diff      = -30;
    comp_hyst            = 20;
    shaker_temp_circle   = 5;
    shaker_range_t_val   = 100;
    shaker_temp_rate_x10 = 20;
    comp_keep_diff       = 100;
    comp_advance         = 0;


	
	
	set_param();
}

void get_param(void)
{
	uint32_t crc_cache;
	
	fmc_read(FMC_PARAM_START_ADDR,0,&crc_cache,1);
	if(crc_cache!=FLASHOPKEY)
	{
		reset_param();
	}
//	else
	{
		fmc_read(FMC_PARAM_START_ADDR,1,(uint32_t*)&para_save,sizeof(para_save)>>2);
	
		temp_set_val=para_save.temp_set_val;
		
		comm_mode=para_save.comm_mode;
		if(comm_mode>3)
			comm_mode=0;
		
		freq_rata=para_save.freq_rata;
		brk_pwm=para_save.brk_pwm;
		brk_time=para_save.brk_time;
		start_freq=para_save.start_freq;
		start_volt=para_save.start_volt;
		if((freq_rata>400)||(freq_rata<40))
			freq_rata=220;
		if(brk_pwm>15)
			brk_pwm=4;
		if(brk_time>15)
			brk_time=2;
		if((start_freq>100)||(start_freq==0))
			start_freq=20;
		if((start_volt>30)||(start_volt==0))
			start_volt=5;
		
		speed_ref=4000;
		Kp_spd=1600;
		Ki_spd=15;
		star_pwm=para_save.star_pwm;
		if(star_pwm>200||star_pwm<10)
			star_pwm=30;
		
		ksp=para_save.ksp;
		ksi=para_save.ksi;
		if((ksp>250)||(ksp<5))
			ksp=7;
		if((ksi>80)||(ksi<5))
			ksi=5;
		
		vfd_model=para_save.vfd_model;
		if(vfd_model>=VDF_NUM)
			vfd_model=0;
		
		gear_ratio=para_save.gear_ratio;
		if(gear_ratio>10000||gear_ratio<10)
			gear_ratio=250;
		
		flag_rot_apart=para_save.flag_rot_apart;
		start_angle=para_save.start_angle;
		angle_diff=para_save.angle_diff;
		if(flag_rot_apart>3)
			flag_rot_apart=0;
		if(start_angle>60||start_angle<30)
			start_angle=30;
		if(angle_diff>60||angle_diff<10)
			angle_diff=10;
		
		HL_switch_sel=para_save.HL_switch_sel;
		if(HL_switch_sel>2)
			HL_switch_sel=0;
		
		lid_check=para_save.lid_check;
		lid_polar=para_save.lid_polar;
		lock_mode=para_save.lock_mode;
		open_time=para_save.open_time;
		if(lid_check>1)
			lid_check=1;
		if(lid_polar>1)
			lid_polar=0;	
		if(lock_mode>5)
			lock_mode=0;
		if((open_time>3000)||(open_time==0))
			open_time=2;
		
		cool_sel=para_save.cool_sel;
		cool_mode=para_save.cool_mode;
		if(cool_sel>4)
			cool_sel=4;
		if(cool_mode>2||cool_mode==0)
			cool_mode=1;
		
		comp_state_power_on=para_save.comp_state_power_on;
		temp_ctrl_type=para_save.temp_ctrl_type;
		signal_polar=para_save.signal_polar;
		if(comp_state_power_on>1)
			comp_state_power_on=0;
		if(temp_ctrl_type>1)
			temp_ctrl_type=0;
		if(signal_polar>1)
			signal_polar=0;
		
		diff_high=para_save.diff_high;
		diff_low=para_save.diff_low;
		rate_disp=para_save.rate_disp;
		heat_time=para_save.heat_time;
		temp_devi=para_save.temp_devi;
		if((diff_high>40)||(diff_high==0))
			diff_high=10;
		if((diff_low>40)||(diff_low==0))
			diff_low=10;
		if(rate_disp>4)
			rate_disp=1;
		if(heat_time>100)
			heat_time=0;
		temp_scale=heat_time;
		if(temp_scale>20 || temp_scale==0)
			temp_scale=6;
		
		temp_seve_Kp=para_save.temp_seve_Kp;
		temp_seve_Ki=para_save.temp_seve_Ki;
		temp_seve_N=para_save.temp_seve_N;
		if(temp_seve_Kp>10||temp_seve_Kp<=0)
			temp_seve_Kp=0.038;
		if(temp_seve_Ki>10||temp_seve_Ki<=0)
			temp_seve_Ki=0.004;
		if(temp_seve_N>20||temp_seve_N<0.05)
			temp_seve_N=7.375;
		
		comp_pro_dalay=para_save.comp_pro_dalay;
		comp_open_dalay=para_save.comp_open_dalay;
		comp_close_dalay=para_save.comp_close_dalay;
		comp_standby_dalay=para_save.comp_standby_dalay;
		if((comp_pro_dalay==0)||(comp_pro_dalay>600))
			comp_pro_dalay=60;
		if(comp_open_dalay>1200)
			comp_open_dalay=10;
		if(comp_close_dalay>1200)
			comp_close_dalay=3;
		if(comp_standby_dalay>1200)
			comp_standby_dalay=0;
		
		temp_method=para_save.temp_method;
		if(temp_method>1)
			temp_method=0;
		
		interface_sel=para_save.interface_sel;
		if(interface_sel>2)
			interface_sel=0;
		
		open_act_times=para_save.open_act_times;
		comp_model_sel=para_save.comp_model_sel;
		if(comp_model_sel>2)
			comp_model_sel=1;
		
		p_version=Version;
		flag_e_imbalance=0;
		flag_ratio=1;
		push_time=30;
		pull_time=40;
		Imbalance_cnt=10;
		motor_poles=4;

    /* ---- 摇床 PID：从 para_save.shaker_pid[] 恢复到 pid_param[] ---- */
    for (int i = 0; i < 6; i++) {
        pid_param[i].heat_p   = para_save.shaker_pid[i].heat_p;
        pid_param[i].heat_i   = para_save.shaker_pid[i].heat_i;
        pid_param[i].heat_d   = para_save.shaker_pid[i].heat_d;
        pid_param[i].Ratio_Kp = para_save.shaker_pid[i].ratio_kp;
    }

    t1_set_val           = para_save.shaker_cfg.t1_set_val;
    t2_set_val           = para_save.shaker_cfg.t2_set_val;
    shaker_act_low_limit = para_save.shaker_cfg.act_low_limit;
    shaker_act_up_limit  = para_save.shaker_cfg.act_up_limit;
    comp_enter_diff      = para_save.shaker_cfg.comp_enter_diff;
    comp_hyst            = para_save.shaker_cfg.comp_hyst;
    shaker_temp_circle   = (uint8_t)para_save.shaker_cfg.temp_circle;
    shaker_range_t_val   = (uint8_t)para_save.shaker_cfg.range_t_val;
    shaker_temp_rate_x10 = para_save.shaker_cfg.temp_rate_x10;
    comp_keep_diff       = para_save.shaker_cfg.comp_keep_diff;
    comp_advance         = para_save.shaker_cfg.comp_advance;


    /* ---- 摇床 PID 合法性检查（越界回默认值）---- */
    for (int i = 0; i < 6; i++) {
        if (pid_param[i].heat_p < 100 || pid_param[i].heat_p > 9999)
            pid_param[i].heat_p = 500;
        if (pid_param[i].heat_i == 0 || pid_param[i].heat_i > 60000)
            pid_param[i].heat_i = 3000;
        if (pid_param[i].heat_d < 10 || pid_param[i].heat_d > 9999)
            pid_param[i].heat_d = 500;
        if (pid_param[i].Ratio_Kp == 0 || pid_param[i].Ratio_Kp > 99)
            pid_param[i].Ratio_Kp = 15;
    }

    /* ---- 摇床边界合法性检查（越界回默认值）---- */
    if (t1_set_val < -200 || t1_set_val > 1000) t1_set_val = 100;
    if (t2_set_val < -200 || t2_set_val > 1000) t2_set_val = 300;
    if (t1_set_val >= t2_set_val) { t1_set_val = 100; t2_set_val = 300; }

    if (shaker_act_low_limit < -500 || shaker_act_low_limit > 500) shaker_act_low_limit = -200;
    if (shaker_act_up_limit < 0 || shaker_act_up_limit > 1000) shaker_act_up_limit = 400;
    if (shaker_act_low_limit >= shaker_act_up_limit) shaker_act_up_limit = 400;
    if (comp_enter_diff < -100 || comp_enter_diff > 100) comp_enter_diff = -30;
    if (comp_hyst < 5 || comp_hyst > 100) comp_hyst = 20;
    if (comp_keep_diff < 0 || comp_keep_diff > 500) comp_keep_diff = 100;
    if (comp_advance < 0 || comp_advance > 100) comp_advance = 0;
    if (shaker_temp_circle < 1 || shaker_temp_circle > 60)    shaker_temp_circle   = 5;
    if (shaker_range_t_val < 1 || shaker_range_t_val > 100)   shaker_range_t_val   = 100;
    if (shaker_temp_rate_x10 < 1 || shaker_temp_rate_x10 > 200) shaker_temp_rate_x10 = 20;		

		record_time_get();
	}
}

void record_time_set(void)
{
	if(flag_save_rec)
	{
		flag_save_rec=0;
		eeprom_buffer_write(record_time.Byte,addrrunrec,Sizeofrec);
	}
}

void record_time_reset(void)
{
	uint8_t i=0;
	for(i=0;i<=Sizeofrec;i++)
	{
		record_time.Byte[i]=0;
	}
	flag_save_rec=1;
	record_time_set();
}

void record_time_get(void)
{
	uint8_t record_crc;
	
	eeprom_buffer_read(&record_crc,0x00,1);//读取记录区校验标志
	if(record_crc!=0x5A)
	{
		record_time_reset();
		
		record_crc=0x5A;
		eeprom_buffer_write(&record_crc,0x00,1);
	}
	
	eeprom_buffer_read(record_time.Byte,addrrunrec,Sizeofrec);
}
