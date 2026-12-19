#include "ff.h"
#include "pdflib.h"
#include "SD3078.h"
#include "FATFS_task.h"
#include "ZDP1460.h"
#include "main_para.h"

#include <stdio.h>
#include <string.h>

extern Time_Def sysTime;
extern char rec_buff[2100];
extern uint16_t date_size;

BYTE work[4096];
LPDF_Doc pdf;
FIL fnew;	
const char PDF_PATH[]=  "0:/003.pdf";

uint8_t export_step;

const char* Operate_text[] = 
{
    "登录成功",//1  无需后续参数
    "启动",
    "停止",
    "开门",
    "点动",

    "切换为转速显示",//6
    "切换为离心力显示",
    "切换为程序模式",
    "切换为常规模式",
    "程序模式启动",

    "程序模式停止",//11
    "退出登录",
    "关门",
		"", "",

    "修改转速为",//16  需1个后续参数
    "修改离心力为",
    "修改时间为",
    "修改温度为",
    "修改升速档为",

    "修改降速档为",//21
    "修改预设程序为",
    "修改转子号为",
    "", "",
    
    "修改程序模式转速",//26  需两个后续参数
    "修改程序模式离心力",
    "修改程序模式温度",
    "修改程序模式进程",
    "修改程序模式时间",
};


//挂载文件系统
void fat_fs_mount(void)
{
	FATFS fs;	
	FRESULT res_flash;   
	
	export_step=exprot_idle;
	
	res_flash = f_mount(&fs,"0:",1);
	 
	/* 如果没有文件系统就格式化创建创建文件系统 */
	if(res_flash == FR_NO_FILESYSTEM)
	{
    /* 格式化 */
		res_flash=f_mkfs("0:",NULL,work,sizeof(work));							
		
		if(res_flash == FR_OK)
		{
      /* 格式化后，先取消挂载 */
			res_flash = f_mount(NULL,"0:",1);			
      /* 重新挂载	*/			
			res_flash = f_mount(&fs,"0:",1);
			if(res_flash != FR_OK)
				export_step=exprot_err;
		}
		else
			export_step=exprot_err;
	}
  else if(res_flash!=FR_OK)
		export_step=exprot_err;
	
	/* 不再使用文件系统，取消挂载文件系统 */
	f_mount(NULL,"0:",1);
	
	if(export_step==exprot_err)
		flag_error_val=41;//挂载文件系统故障
}

void pdf_export_task(void)
{
	static uint16_t record_count_on_page = 0;
	static LPDF_Page page = NULL;
	static LPDF_UINT16 width=0, height=0;
	FATFS fs;	
	FRESULT res_flash; 
	char str[128];
	Record_Type record_store;
	UINT bytes_read;
	int location=0;
	int16_t pos_x,offset_x=0,diff_x=0;
	
	switch(export_step)
	{
		case export_prepare:
			
			printf(">>> 文件 %s 不存在，开始生成 PDF\r\n",PDF_PATH);
			// 挂载文件系统
			res_flash = f_mount(&fs, "0:", 1);
			if(res_flash != FR_OK)
			{
				export_step=exprot_err;
				return;
			}
			printf("f_mount ok\r\n");
			//创建 PDF 文档
			pdf = LPDF_New();
			printf("LPDF_New ok\r\n");
			//初始化第一页
			page = LPDF_AddPage(pdf);
			printf("LPDF_AddPage ok\r\n");
			width = LPDF_Page_GetWidth(page);
			printf("LPDF_Page_GetWidth ok\r\n");
			height = LPDF_Page_GetHeight(page);
			printf("开始添加水印\r\n");
			// 添加水印
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 20, 750, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 20, 550, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 150, 680, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 270, 780, 48, "SimSun");
		
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 20, 350, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 20, 150, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 20, 0, 48, "SimSun");
			
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 150, 480, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 150, 280, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 150, 80, 48, "SimSun");
			
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 270, 780, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 270, 580, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 270, 380, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 270, 180, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 270, 0, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 390, 700, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 390, 500, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 390, 300, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 390, 100, 48, "SimSun");
			//LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 390, 0, 48, "SimSun");
			
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 510, 800, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 510, 600, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 510, 400, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 510, 200, 48, "SimSun");
			LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 510, 0, 48, "SimSun");
			// …可继续添加水印…
			printf("添加水印完成\r\n");
			// 写表头
			LPDF_Page_SetRGBFill(page, 0, 0, 0);
			LPDF_Page_BeginText(page);
			LPDF_Page_MoveTextPos(page, 32, height - 20);
			LPDF_Page_SetFontAndSize(page, "SimSun", 12);
			sprintf(str,"%4d/%02d/%02d\n%02d:%02d\r\n", sysTime.year+2000, sysTime.month, sysTime.day, sysTime.hour, sysTime.minute);
			LPDF_Page_ShowText(page, str);
			LPDF_Page_MoveTextPos(page, 0, -30);
			sprintf(str, "运行记录号      启动时间      停止时间      程序        转子        转速    温度    状态");	
			LPDF_Page_ShowText(page, str);
			record_count_on_page = 0;
			LPDF_Page_MoveTextPos(page, 0, -30);
	
			export_step=block_receive;
			printf("block_receive\r\n");
			break;
		case block_receive:
			if(flag_rec_end)
			{
				flag_rec_end=0;
				
				while(location<date_size)
				{
					// 每页记录数达到上限，新建页面
					if (record_count_on_page >= MAX_RECORDS_PER_PAGE)
					{
						LPDF_Page_EndText(page);
						LPDF_Page_SaveContext(page);

						page = LPDF_AddPage(pdf);
						width = LPDF_Page_GetWidth(page);
						height = LPDF_Page_GetHeight(page);
						// 添加水印
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 20, 750, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 20, 550, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 150, 680, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 270, 780, 48, "SimSun");
					
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 20, 350, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 20, 150, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 20, 0, 48, "SimSun");
						
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 150, 480, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 150, 280, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 150, 80, 48, "SimSun");
						
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 270, 780, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 270, 580, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 270, 380, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 270, 180, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 270, 0, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 390, 700, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 390, 500, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 390, 300, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 390, 100, 48, "SimSun");
						//LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 390, 0, 48, "SimSun");
						
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 510, 800, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 510, 600, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 510, 400, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 510, 200, 48, "SimSun");
						LPDF_Page_DrawWatermarkText(page, "保密", 45, 0.3f, 510, 0, 48, "SimSun");
						
						LPDF_Page_SetRGBFill(page, 0, 0, 0);
						LPDF_Page_BeginText(page);
						LPDF_Page_MoveTextPos(page, 32, height - 50);
						LPDF_Page_SetFontAndSize(page, "SimSun", 12); 
						sprintf(str, "运行记录号      启动时间      停止时间      程序        转子        转速    温度    状态");	
						LPDF_Page_ShowText(page, str);
						record_count_on_page = 0;
						LPDF_Page_MoveTextPos(page, 0, -30); // 移动到下一行
					}
					
					memcpy(&record_store,&rec_buff[location],sizeof(record_store));
					location+=sizeof(record_store);
						
					//运行记录号
					sprintf(str, "%04d", record_store.record_num);
					pos_x=(60-strlen(str)*6)/2;
					LPDF_Page_MoveTextPos(page, pos_x, 0);
					LPDF_Page_ShowText(page, str);
					//启动时间
					sprintf(str, "%d/%02d/%02d",record_store.start_time.year+2000,record_store.start_time.month,record_store.start_time.day);
					offset_x=96-pos_x;
					pos_x=(48-strlen(str)*6)/2;
					diff_x=pos_x;
					pos_x=offset_x+pos_x;
					LPDF_Page_MoveTextPos(page, pos_x, 6);
					LPDF_Page_ShowText(page, str);
					
					sprintf(str, "%02d:%02d:%02d",record_store.start_time.hour,record_store.start_time.minute,record_store.start_time.sec);
					offset_x=-diff_x;
					pos_x=(48-strlen(str)*6)/2;
					diff_x=pos_x;
					pos_x=offset_x+pos_x;
					LPDF_Page_MoveTextPos(page, pos_x, -12);
					LPDF_Page_ShowText(page, str);
					//停止时间
					sprintf(str, "%d/%02d/%02d",record_store.stop_time.year+2000,record_store.stop_time.month,record_store.stop_time.day);
					offset_x=84-diff_x;
					pos_x=(48-strlen(str)*6)/2;
					diff_x=pos_x;
					pos_x=offset_x+pos_x;
					LPDF_Page_MoveTextPos(page, pos_x, 12);
					LPDF_Page_ShowText(page, str);
					
					sprintf(str, "%02d:%02d:%02d",record_store.stop_time.hour,record_store.stop_time.minute,record_store.stop_time.sec);
					offset_x=-diff_x;
					pos_x=(48-strlen(str)*6)/2;
					diff_x=pos_x;
					pos_x=offset_x+pos_x;
					LPDF_Page_MoveTextPos(page, pos_x, -12);
					LPDF_Page_ShowText(page, str);
					//写程序
					if (record_store.prog >= 1 && record_store.prog <= 100)
						sprintf(str, "S-%d", record_store.prog);
					else if (record_store.prog == 1255)
						strcpy(str, "Pre-Cool");
					else if(record_store.prog == 1100)
						strcpy(str, "N-DEF");
					else if (record_store.prog > 100 && record_store.prog <1100)
						sprintf(str, "N-%d", record_store.prog - 100);
					offset_x=84-diff_x;
					pos_x=(24-strlen(str)*6)/2;
					diff_x=pos_x;
					pos_x=offset_x+pos_x;
					LPDF_Page_MoveTextPos(page, pos_x, 6);
					LPDF_Page_ShowText(page, str);
					//写转子
					sprintf(str, "A-%d", record_store.rot);
					offset_x=72-diff_x;
					pos_x=(24-strlen(str)*6)/2;
					diff_x=pos_x;
					pos_x=offset_x+pos_x;
					LPDF_Page_MoveTextPos(page, pos_x, 6);
					LPDF_Page_ShowText(page, str);
					
					sprintf(str, "A-%d", record_store.rot);
					offset_x=-diff_x;
					pos_x=(24-strlen(str)*6)/2;
					diff_x=pos_x;
					pos_x=offset_x+pos_x;
					LPDF_Page_MoveTextPos(page, pos_x, -12);
					LPDF_Page_ShowText(page, str);
					//写转速
					sprintf(str,"%d",record_store.speed);
					offset_x=72-diff_x;
					pos_x=(24-strlen(str)*6)/2;
					diff_x=pos_x;
					pos_x=offset_x+pos_x;
					LPDF_Page_MoveTextPos(page, pos_x, 6);	
					LPDF_Page_ShowText(page, str);		
					//写温度
					if (record_store.temp == 6000)
						strcpy(str, "NC");
					else
						sprintf(str, "%.1f", (float)(record_store.temp) / 10);
					offset_x=48-diff_x;
					pos_x=(24-strlen(str)*6)/2;
					diff_x=pos_x;
					pos_x=offset_x+pos_x;
					LPDF_Page_MoveTextPos(page, pos_x, 0);			
					LPDF_Page_ShowText(page, str);
					//写状态													
					if (!record_store.state)
							strcpy(str,"Normal");
					else
							sprintf(str, "E:%d", record_store.state);
					offset_x=48-diff_x;
					pos_x=(24-strlen(str)*6)/2;
					diff_x=pos_x;
					pos_x=offset_x+pos_x;
					LPDF_Page_MoveTextPos(page, pos_x, 0);		
					LPDF_Page_ShowText(page, str);		

					offset_x=504+diff_x;
					LPDF_Page_MoveTextPos(page, -offset_x, -30);//换行

					record_count_on_page++;
				}

				if(frame_num==0xFF)
				{
					LPDF_Page_EndText(page);
					LPDF_Page_SaveContext(page);
					// 保存 PDF 到 SPI Flash
					LPDF_SaveToFile(pdf, PDF_PATH);

					if(f_open(&fnew, PDF_PATH, FA_READ)== FR_OK)//可以正常读到文件
					{
						frame_state=0xFF;
						export_step=block_transfer;
						printf("block_transfer\r\n");
					}
					else
						export_step=exprot_err;
				}
				ZDP_Transition(cmd_write,Z87,1);
			}
			break;
		case block_transfer:
			if(frame_state==frame_num)
			{
				frame_state++;
				if(frame_state>0xFE)
					frame_state=2;
				// 读取块数据
				f_read(&fnew, rec_buff, BLOCK_SIZE, &bytes_read);
				if(bytes_read<BLOCK_SIZE)
				{
					frame_state=0xff;
					export_step=exprot_complete;
					
					printf("exprot_complete\r\n");
				}
				bulk_transfer_length=bytes_read;
				ZDP_Transition(cmd_bulk_trans,Z87,1);
			}
			break;
		case exprot_complete:
			f_close(&fnew);
			/* 不再使用文件系统，取消挂载文件系统 */
			f_mount(NULL,"0:",1);
			export_step=exprot_idle;
			flag_record_export=0;
			break;
//		case exprot_err:
//			/* 不再使用文件系统，取消挂载文件系统 */
//			f_mount(NULL,"0:",1);
//			flag_error_val=41;
//			flag_record_export=0;
//			break;
		default:
			break;
	}
}

/******************************************************************************
**                            End Of File
******************************************************************************/
