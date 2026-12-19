#include "do_touch.h"
#include "system_define.h"
#include "display_tft.h"
#include "param_init.h"
#include "main_para.h"
#include "SD3078.h"
#include "do_key.h"
#include "temp_ctrl.h"
#include "PNG_font.h"
#include "uart_print.h"


#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

extern void serial_sent(void);
extern char lock_mode_disp[2][3][20];
extern char lid_mode_disp[2][2][10];
extern char rotor_id_disp[2][3][10];
extern char switch_disp[2][2][10];
extern char Cmode_disp[4][15];
extern char time_unit_disp[2][10];
extern char* VFD_model_disp[];

extern char HL_switch_disp[2][3][20];

extern char sell_data[];  //出厂日期
extern char product_num[];
extern char password1[];
extern char password2[];
extern char password3[];
extern char password4[];
extern volatile uint16_t mscounter;
extern Time_Def time_init,sysTime;
extern char * _apText[];
extern char * Week_Disp[];

extern __IO int32_t OS_TimeMS;
extern volatile uint16_t mscounter;
uint8_t Seed_B5,Seed_B4,Seed_B3,Seed_B2,Seed_B1,Seed_B0;
uint32_t Seed_Y5,Seed_Y4,Seed_Y3,Seed_Y2,Seed_Y1,Seed_Y0;

char * minusculeText[]=
{
	"q",
	"w",
	"e",
	"r",
	"t",
	"y",
	"u",
	"i",
	"o",
	"p",
	"-",
	"a",
	"s",
	"d",
	"f",
	"g",
	"h",
	"j",
	"k",
	"l",
	"%",
	"+",
	"Caps lock",
	"z",
	"x",
	"c",
	"v",
	"b",
	"n",
	"m",
};
char * majusculeText[]=
{
	"Q",
	"W",
	"E",
	"R",
	"T",
	"Y",
	"U",
	"I",
	"O",
	"P",
	"-",
	"A",
	"S",
	"D",
	"F",
	"G",
	"H",
	"J",
	"K",
	"L",
	"%",
	"+",
	"Caps lock",
	"Z",
	"X",
	"C",
	"V",
	"B",
	"N",
	"M",
};
KBD_BTN keyboard[]=
{//
//id    page    types x1  y1  w   h  left top value up enable updata bg_up_c   bg_dn_c   t_up_c   t_dn_c    char_size *str  
{KEY_1, KBD_SCR,   1,207,240, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  6,  "1"},
{KEY_2, KBD_SCR,   1,330,240, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  6,  "2"},
{KEY_3, KBD_SCR,   1,453,240, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  6,  "3"},
{KEY_4, KBD_SCR,   1,207,320, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  6,  "4"},
{KEY_5, KBD_SCR,   1,330,320, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  6,  "5"},
{KEY_6, KBD_SCR,   1,453,320, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  6,  "6"},
{KEY_7, KBD_SCR,   1,207,400, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  6,  "7"},
{KEY_8, KBD_SCR,   1,330,400, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  6,  "8"},
{KEY_9, KBD_SCR,   1,453,400, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  6,  "9"},
{KEY_0, KBD_SCR,   1,576,320, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  6,  "0"},
{KEY_CLR, KBD_SCR, 1,576,240, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  7,  "<-"},
{KEY_SUB, KBD_SCR, 1,576,400, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  7,  "+/-"},
{KEY_ESC, KBD_SCR, 1,699,240, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  7,  "\xe9\x80\x80\xe5\x87\xba"},
{KEY_DOT, KBD_SCR, 1,699,320, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  6,  "."},
{KEY_OK,  KBD_SCR, 1,699,400, 118, 75, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,KBD_TEXT,  7,  "\xe8\xbe\x93\xe5\x85\xa5"},

{NORMAL_START,NORMAL_STDBY_SCR,20,688,521,150, 60, 0,   0,   0,   1,  1,   1,   pic_stup_E_Addr, pic_stdn_E_Addr, pic_stup_C_Addr, pic_stdn_C_Addr,0,  ""},
{NORMAL_OPEN, NORMAL_STDBY_SCR,20,852,521,150, 60, 0,   0,   0,   1,  1,   1,   pic_doorup_E_Addr, pic_doordn_E_Addr, pic_doorup_C_Addr,pic_doordn_C_Addr,0,  ""},
{NORMAL_COOL,NORMAL_STDBY_SCR,20,890,250,110, 40, 0,   0,   0,   1,  1,   1,   pic_coolup_E_Addr, pic_cooldn_E_Addr, pic_coolup_C_Addr, pic_cooldn_C_Addr,0,  ""},
{NORMAL_RCF, NORMAL_STDBY_SCR,255,398,307,130, 55, 0,   0,   0,   1,  0,   1,   pic_rcfup_E_Addr, pic_rcfdn_E_Addr, pic_rcfup_C_Addr,pic_rcfdn_C_Addr,0,  ""},
{NORMAL_PROG,NORMAL_STDBY_SCR,255,688,420,150, 60, 0,   0,   0,   1,  0,   1,   pic_progup_E_Addr, pic_progdn_E_Addr, pic_progup_C_Addr, pic_progdn_C_Addr,0,  ""},

{VOICE_SET,	SYS_SET_SCR,21,290,226,96, 55, 0,   0,   0,   1,  1,   1,   pic_spkoff_Addr, pic_spkon_Addr, pic_spkoff_Addr, pic_spkon_Addr,0,  ""},
{TIME_MODE,	SYS_SET_SCR,21,290,308,200, 55, 0,   0,   0,   1,  1,   1,   pic_timing0_E_Addr, pic_timing1_E_Addr, pic_timing0_C_Addr, pic_timing1_C_Addr,0,  ""},
{AUTO_OPEN, SYS_SET_SCR,21,765,308,96, 55, 0,   0,   0,   1,  1,   1,   pic_off_E_Addr, pic_on_E_Addr, pic_off_C_Addr,pic_on_C_Addr,0,  ""},
{ENGLISH,	SYS_SET_SCR,21,765,226,154, 55, 0,   0,   0,   1,  1,   1,   pic_E_Addr, pic_C_Addr, pic_E_Addr, pic_C_Addr,0,  ""},
{VOICE_SETOFF, SYS_SET_SCR,250,765,226,0, 0, 0,   0,   0,   1,  0,   1,   KBD_BKBLUE, KBD_BKBLUE, KBD_BKBLUE,KBD_BKBLUE,0,  ""},
{CHINESE, SYS_SET_SCR,250,736,390,0, 0, 0,   0,   0,   1,  0,   1,   KBD_BKBLUE, KBD_BKBLUE, KBD_BKBLUE,KBD_BKBLUE,0,  ""},


{NORMAL_STOP, NORMAL_RUN_SCR,20,430,503,160, 75, 0,   0,   0,   1,  1,   1,   pic_spup_E_Addr, pic_spdn_E_Addr, pic_spup_C_Addr, pic_spdn_C_Addr,  0,  "\xE5\x81\x9C\xE6\xAD\xA2"},


{BACK_P3, SET_SCR,   0,60, 22,140, 60, 0,   0,   0,   1,  1,   1,   GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6,  "\xe8\xbf\x94\xe5\x9b\x9e"},
{BACK_P4, SET_SCR2,  0,60, 22,140, 60, 0,   0,   0,   1,  1,   1,   GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6,  "\xe8\xbf\x94\xe5\x9b\x9e"},
{BACK_P5, SET_SCR3,  0,60, 22,140, 60, 0,   0,   0,   1,  1,   1,   GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6,  "\xe8\xbf\x94\xe5\x9b\x9e"},
{BACK_P6, IDLE_SCR,   0,60, 22,140, 60, 0,   0,   0,   1,  1,   1,   GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6,  "\xe8\xbf\x94\xe5\x9b\x9e"},

{MODE_P3, SET_SCR,   0,300,136,140,60, 0,   0,   0,   1,   1,  1,	  GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6, ""},//模式选择：出厂或调试	
{ROT_PART,SET_SCR,   0,300,326,140,60, 0,   0,   0,   1,   1,  1,   GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6, ""},//转子识别

{ERROR_ESC,ERROR_SCR,  30,0,0,1024,165, 0,   0,   0,   1,   1,  1,	  GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6, ""},//自动开盖
{TIME_MODE1,MAIN_SCR,   0,260,421,200,60, 0,   0,   0,   1,   1,  1,   GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6, ""},//计时模式
{VOICE_SET1,MAIN_SCR,   0,260,136,140,60, 0,   0,   0,   1,   1,  1,   GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6, ""},//按键音

{STATE_SPEED,MAIN_SCR, 3,930,20, 0, 0, 10,   0,   0,   1,   1,  1,     GUI_RED, MAIN_BLUE, GUI_BLACK,GUI_BLACK,6, ""},//转速圆圈
{STATE_ROTID,MAIN_SCR, 3,960,20, 0, 0, 10,   0,   0,   1,   1,  1,   GUI_GREEN, MAIN_BLUE, GUI_BLACK,GUI_BLACK,6, ""},//转子识别圆圈

{BACK_P8, ROTOR_SCR1,   0,60, 22,140, 60, 0,   0,   0,   1,  1,   1,   GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6,  "\xe8\xbf\x94\xe5\x9b\x9e"},
{SET_MODE_P8, ROTOR_SCR1,255,262,112,140, 60, 0,   0,   0,   1,  1,   1,   GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6,  ""},
{NEXT_P8, ROTOR_SCR1,  0,865, 22,140, 60, 0,   0,   0,   1,  1,   1,   GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6,  "\xe4\xb8\x8b\xe9\xa1\xb5"},
{BACK_P9, ROTOR_SCR2,   0,60, 22,140, 60, 0,   0,   0,   1,  1,   1,   GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6,  "\xe4\xb8\x8a\xe9\xa1\xb5"},

{COOL_ST, PRE_COOL_SCR, 22,353,380,110, 50, 0,   0,   0,   1,  1,   1,   png_stup_E_Addr, png_stdn_E_Addr, png_stup_C_Addr,png_stdn_C_Addr,0,  ""},
{COOL_ESC, PRE_COOL_SCR, 22,561,380,110, 50, 0,   0,   0,   1,  1,   1,   png_escup_E_Addr, png_escdn_E_Addr, png_escup_C_Addr,png_escdn_C_Addr,0,  ""},
{COOL_SP, PRE_COOL2_SCR, 22,561,380,110, 50, 0,   0,   0,   1,  1,   1,   png_spup_E_Addr, png_spdn_E_Addr, png_spup_C_Addr,png_spdn_C_Addr,0,  ""},

{KBD_1, FULL_KBD_SCR,  11,113,210, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "1"},
{KBD_2, FULL_KBD_SCR,  11,186,210, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "2"},
{KBD_3, FULL_KBD_SCR,  11,259,210, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "3"},
{KBD_4, FULL_KBD_SCR,  11,332,210, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "4"},
{KBD_5, FULL_KBD_SCR,  11,405,210, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "5"},
{KBD_6, FULL_KBD_SCR,  11,478,210, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "6"},
{KBD_7, FULL_KBD_SCR,  11,551,210, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "7"},
{KBD_8, FULL_KBD_SCR,  11,624,210, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "8"},
{KBD_9, FULL_KBD_SCR,  11,697,210, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "9"},
{KBD_0, FULL_KBD_SCR,  11,770,210, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "0"},
{KBD_DIV, FULL_KBD_SCR,11,843,210, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "/"},

{KBD_q, FULL_KBD_SCR,  11,113,285, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "Q"},
{KBD_w, FULL_KBD_SCR,  11,186,285, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "W"},
{KBD_e, FULL_KBD_SCR,  11,259,285, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "E"},
{KBD_r, FULL_KBD_SCR,  11,332,285, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "R"},
{KBD_t, FULL_KBD_SCR,  11,405,285, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "T"},
{KBD_y, FULL_KBD_SCR,  11,478,285, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "Y"},
{KBD_u, FULL_KBD_SCR,  11,551,285, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "U"},
{KBD_i, FULL_KBD_SCR,  11,624,285, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "I"},
{KBD_o, FULL_KBD_SCR,  11,697,285, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "O"},
{KBD_p, FULL_KBD_SCR,  11,770,285, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "P"},
{KBD_SUB, FULL_KBD_SCR,11,843,285, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "-"},

{KBD_a, FULL_KBD_SCR,  11,113,360, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "A"},
{KBD_s, FULL_KBD_SCR,  11,186,360, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "S"},
{KBD_d, FULL_KBD_SCR,  11,259,360, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "D"},
{KBD_f, FULL_KBD_SCR,  11,332,360, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "F"},
{KBD_g, FULL_KBD_SCR,  11,405,360, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "G"},
{KBD_h, FULL_KBD_SCR,  11,478,360, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "H"},
{KBD_j, FULL_KBD_SCR,  11,551,360, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "J"},
{KBD_k, FULL_KBD_SCR,  11,624,360, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "K"},
{KBD_l, FULL_KBD_SCR,  11,697,360, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "L"},
{KBD_PAH, FULL_KBD_SCR,11,770,360, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "%"},
{KBD_ADD, FULL_KBD_SCR,11,843,360, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "+"},

{KBD_OCK, FULL_KBD_SCR,111,113,435,102, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, MAIN_BLUE2, KBD2_BKBLUE,GUI_WHITE,  0,  "Caps lock"},
{KBD_z, FULL_KBD_SCR,  11,220,435, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "Z"},
{KBD_x, FULL_KBD_SCR,  11,293,435, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "X"},
{KBD_c, FULL_KBD_SCR,  11,366,435, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "C"},
{KBD_v, FULL_KBD_SCR,  11,439,435, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "V"},
{KBD_b, FULL_KBD_SCR,  11,512,435, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "B"},
{KBD_n, FULL_KBD_SCR,  11,585,435, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "N"},
{KBD_m, FULL_KBD_SCR,  11,658,435, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "M"},
{KBD_CLR, FULL_KBD_SCR,11,731,435,107, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "<-"},
{KBD_MUL, FULL_KBD_SCR,11,843,435, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "*"},

{KBD_ESC,   FULL_KBD_SCR,11,113,510,102, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "ESC"},
{KBD_SPACE, FULL_KBD_SCR,11,220,510,511, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "SPACE"},
{KBD_DOT,   FULL_KBD_SCR,11,736,510, 68, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "."},
{KBD_OK,    FULL_KBD_SCR,11,809,510,102, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, KBD2_TEXT, KBD2_BKBLUE,GUI_WHITE,  1,  "OK"},

{RTC_ENT, 	RTC_SCR, 0,450,400,130, 60, 0,   0,   0,   1,  1,     1,    RTC_GREY, KBD_ORIG, RTC_GREEN,RTC_GREEN,  6,  "\xe7\xa1\xae\xe5\xae\x9a"},

{COM_MODE, SET_SCR2,   0,300,136,140,60, 0,   0,   0,   1,   1,  1,	  GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6, ""},

{BACK_P10, SET_SCR4,  249,45, 13,85, 85, 0,   0,   0,   1,  1,   1,   GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6,  "\xe8\xbf\x94\xe5\x9b\x9e"},

{REC_EXPORT, HIS_REC_SCR, 1, 42,460,102, 46, 0,   0,   0,   1,  1,     1,    REC_GREY, KBD_ORIG,  REC_BLUE, REC_BLUE,  5,  "\xe5\xaf\xbc\xe5\x87\xba"},//导出
{REC_PRINT,  HIS_REC_SCR, 1,164,460,102, 46, 0,   0,   0,   1,  1,     1,    REC_GREY, KBD_ORIG,  REC_BLUE, REC_BLUE,  5,  "\xe6\x89\x93\xe5\x8d\xb0"},//打印
{REC_ESC,    HIS_REC_SCR, 1,286,460,102, 46, 0,   0,   0,   1,  1,     1,    REC_GREY, KBD_ORIG,   GUI_RED,  GUI_RED,  5,  "\xe9\x80\x80\xe5\x87\xba"},//退出
{REC_UPP,    HIS_REC_SCR, 1,622,460,120, 46, 0,   0,   0,   1,  1,     1,    REC_GREY, KBD_ORIG, GUI_BLACK,GUI_BLACK,  5,  "\xe4\xb8\x8a\xe4\xb8\x80\xe9\xa1\xb5"},//上一页
{REC_DNP,    HIS_REC_SCR, 1,862,460,120, 46, 0,   0,   0,   1,  1,     1,    REC_GREY, KBD_ORIG, GUI_BLACK,GUI_BLACK,  5,  "\xe4\xb8\x8b\xe4\xb8\x80\xe9\xa1\xb5"},//下一页

{CLR_RECORD, HIS_REC_SCR,255,568,270,340, 60, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,GUI_WHITE,  1,  ""},


{REMIND_ENT,REMINDER_SCR,6,401,350, 85, 70, 0,   0,   0,   1,  1,     1,  GUI_WHITE,  KBD_ORIG, GUI_GREEN,GUI_GREEN,  5,  "\xe7\xa1\xae\xe5\xae\x9a",},
{REMIND_ESC,REMINDER_SCR,6,538,350, 85, 70, 0,   0,   0,   1,  1,     1,  GUI_WHITE,  KBD_ORIG, GUI_RED,  GUI_RED,  5,  "\xe9\x80\x80\xe5\x87\xba",},

{RCF_V, NORMAL_STDBY_SCR,111,390,300,100, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, MAIN_BLUE2, KBD2_BKBLUE,GUI_WHITE,  7,  "Speed"},
{V_RCF, NORMAL_STDBY_SCR,111,540,300,100, 70, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, MAIN_BLUE2, KBD2_BKBLUE,GUI_WHITE,  7,  "RCF"},

{TIME_UNIT, SET_SCR,   0,300,421,140,60, 0,   0,   0,   1,   1,  1,	  GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6, "HH:MM"},//模式选择：出厂或调试	

{V_CURVE, CURVE_SCR,111,220,110,130, 52, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, MAIN_BLUE2, KBD2_BKBLUE,GUI_WHITE,  1,  "Speed"},
{TEMP_CURVE, CURVE_SCR,111,480,110,130, 52, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, MAIN_BLUE2, KBD2_BKBLUE,GUI_WHITE,  1,  "Temp"},

{REC_V_CURVE,   CURVE_REC_SCR,111,830,170,130, 52, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, MAIN_BLUE2, KBD2_BKBLUE,GUI_WHITE,  1,  "Speed"},
{REC_TEMP_CURVE,CURVE_REC_SCR,111,830,240,130, 52, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, MAIN_BLUE2, KBD2_BKBLUE,GUI_WHITE,  1,  "RCF"},
{REC_ACC_CURVE, CURVE_REC_SCR,111,830,310,130, 52, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, MAIN_BLUE2, KBD2_BKBLUE,GUI_WHITE,  1,  "Acc"},
{REC_DEC_CURVE, CURVE_REC_SCR,111,830,380,130, 52, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, MAIN_BLUE2, KBD2_BKBLUE,GUI_WHITE,  1,  "Dec"},

{KEY_NORMAL,PROG_STDBY_SCR, 20, 20,449,110,50, 0,	 0,   0,   1,  1,     1,  pic_normalup_E_Addr, pic_normaldn_E_Addr, pic_normalup_C_Addr,pic_normaldn_C_Addr, 0,  ""},//
{KEY_START, PROG_STDBY_SCR, 20,175,500,150,60, 0,	 0,   0,   1,  1,     1,  pic_stup_E_Addr, pic_stdn_E_Addr, pic_stup_C_Addr,pic_stdn_C_Addr, 0,  ""},//启动
{KEY_STOP,  PROG_RUN_SCR,   20,430,515,160,75, 0,	 0,   0,   1,  1,     1,  pic_spup_E_Addr,     pic_spdn_E_Addr, 		pic_spup_C_Addr,    pic_spdn_C_Addr,     0,  ""},//停止
{KEY_OPEN,  PROG_STDBY_SCR, 20,415,500,150,60, 0,	 0,   0,   1,  1,     1,  pic_doorup_E_Addr, 	 pic_doordn_E_Addr, 		pic_doorup_C_Addr,		pic_doordn_C_Addr, 	 0,  ""},//开盖
//id          page    types x1  y1  w   h  left top value up enable updata bg_up_c   bg_dn_c   t_up_c   t_dn_c    char_size *str  
{PROG_S1, PROG_STDBY_SCR, 33,20, 160, 34, 34, 0,   0,   1,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,GUI_WHITE,  1,  "0"},
{PROG_S2, PROG_STDBY_SCR, 33,20, 218, 34, 34, 0,   0,   1,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,GUI_WHITE,  1,  "1"},
{PROG_S3, PROG_STDBY_SCR, 33,20, 276, 34, 34, 0,   0,   1,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,GUI_WHITE,  1,  "2"},
{PROG_S4, PROG_STDBY_SCR, 33,20, 334, 34, 34, 0,   0,   1,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,GUI_WHITE,  1,  "3"},
{PROG_S5, PROG_STDBY_SCR, 33,20, 392, 34, 34, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,GUI_WHITE,  1,  "4"},
{PROG_S6, PROG_STDBY_SCR, 33,342,160, 34, 34, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,GUI_WHITE,  1,  "5"},
{PROG_S7, PROG_STDBY_SCR, 33,342,218, 34, 34, 0,   0,   1,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,GUI_WHITE,  1,  "6"},
{PROG_S8, PROG_STDBY_SCR, 33,342,276, 34, 34, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,GUI_WHITE,  1,  "7"},
{PROG_S9, PROG_STDBY_SCR, 33,342,334, 34, 34, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,GUI_WHITE,  1,  "8"},
{PROG_S10,PROG_STDBY_SCR, 33,342,392, 34, 34, 0,   0,   0,   1,  1,     1,  KBD_BKBLUE, KBD_ORIG, GUI_WHITE,GUI_WHITE,  1,  "9"},

{PROG_EDIT,PROG_STDBY_SCR, 20,789,513,135,55, 0,	 0,   0,   1,  1,     1,  pic_editup_E_Addr, 	 pic_editdn_E_Addr, 	pic_editup_C_Addr,	 pic_editdn_C_Addr,   5,  ""},//程序编辑
{PROG_DEL, PROG_EDIT_SCR,  20,854,504,100,40, 0,	 0,   0,   1,  1,     1,  pic_deleteup_E_Addr, pic_deletedn_E_Addr, pic_deleteup_C_Addr, pic_deletedn_C_Addr, 5,  ""},//程序编辑

{SPEED_SEL, PROG_STDBY_SCR, 34,768, 298,174,32, 0,	 0,   1,   1,  1,     1,  MAIN_BLUE2, GUI_WHITE, GUI_WHITE,GUI_BLACK, 1,  "Speed"},
{RCF_SEL,   PROG_STDBY_SCR, 34,768, 344,174,32, 0,	 0,   0,   1,  1,     1,  MAIN_BLUE2, GUI_WHITE, GUI_WHITE,GUI_BLACK, 1,  "RCF"},

{BTN_PROG_SEL,PROG_STDBY_SCR,35,956,125, 36,36, 0,	 0,   0,   1,  1,     1,  MAIN_BLUE2, GUI_WHITE, GUI_WHITE,GUI_BLACK, 1,  ""},

{PROG_SAVE,PROG_EDIT_SCR,   20,416,449,110,50, 0,	 0,   0,   1,  1,     1,  pic_saveup_E_Addr, pic_savedn_E_Addr, pic_saveup_C_Addr,pic_savedn_C_Addr, 1,  ""},
{EDIT_EXIT,PROG_EDIT_SCR,   20,546,449,110,50, 0,	 0,   0,   1,  1,     1,  pic_exitup_E_Addr, pic_exitdn_E_Addr, pic_exitup_C_Addr,pic_exitdn_C_Addr, 1,  ""},

{PROG_UPP,PROG_SEL_SCR,   30,960,180, 32, 32, 0,	 0,   0,   1,  1,     1,  MAIN_BLUE2, GUI_WHITE, GUI_WHITE,GUI_BLACK, 1,  ""},
{PROG_DNP,PROG_SEL_SCR,   30,960,508, 32, 32, 0,	 0,   0,   1,  1,     1,  MAIN_BLUE2, GUI_WHITE, GUI_WHITE,GUI_BLACK, 1,  ""},
{PROG_ADD,PROG_SEL_SCR,   30,740,526, 32, 32, 0,	 0,   0,   1,  1,     1,  MAIN_BLUE2, GUI_WHITE, GUI_WHITE,GUI_BLACK, 1,  ""},

{DEL_YES,PROG_DELETE_SCR, 30,392,343, 80, 46, 0,   0,   0,   1,  1,     1, GUI_WHITE,  KBD_ORIG,   GUI_RED,  GUI_RED,0,  "",},
{DEL_NO, PROG_DELETE_SCR, 30,552,343, 80, 46, 0,   0,   0,   1,  1,     1, GUI_WHITE,  KBD_ORIG,   GUI_RED,  GUI_RED,  0,  "",},

{PROG_V,   PROG_EDIT_SCR,111, 20,449,113, 52, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, MAIN_BLUE2, KBD2_BKBLUE,GUI_WHITE,  1,  "Speed"},
{PROG_RCF, PROG_EDIT_SCR,111,150,449,113, 52, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, MAIN_BLUE2, KBD2_BKBLUE,GUI_WHITE,  1,  "RCF"},

{PROG_DETAILS, PROG_RUN_SCR,111,700,515,113, 52, 0,   0,   0,   1,  1,     1,  KBD2_WHITE, MAIN_BLUE2, KBD2_BKBLUE,GUI_WHITE,  1,  "Details"},

{NEXT_P9, ROTOR_SCR2,  0,865, 22,140, 60, 0,   0,   0,   1,  1,   1,   GUI_WHITE, GUI_WHITE, GUI_BLACK,GUI_BLACK,6,  "\xe4\xb8\x8b\xe9\xa1\xb5"},

{KEY_START2, COOL_SET_SCR, 20,20,484,150,60, 0,	 0,   0,   1,  1,     1,  pic_stup_E_Addr, pic_stdn_E_Addr, pic_stup_C_Addr,pic_stdn_C_Addr, 0,  ""},//启动
{KEY_STOP2,  COOL_SET_SCR, 20,200,470,160,75, 0,	 0,   0,   1,  1,     1,  pic_spup_E_Addr,     pic_spdn_E_Addr, 		pic_spup_C_Addr,    pic_spdn_C_Addr,     0,  ""},//停止

{ROT_HINT_SP, ROT_HINT_SCR, 22,290,416, 135, 65, 0,   0,   0,   1,  1,   1,   png_spup2_E_Addr, png_spdn2_E_Addr, png_spup2_C_Addr,png_spdn2_C_Addr,0,  ""},
{ROT_HINT_ST,	ROT_HINT_SCR, 22,599,416, 135, 65, 0,   0,   0,   1,  1,   1,   png_stup2_E_Addr, png_stdn2_E_Addr, png_stup2_C_Addr,png_stdn2_C_Addr,0,  ""},

{PRE_REPLACE, PRE_SEL_SCR, 20,270,545, 105, 45, 0,   0,   0,   1,  1,   1,   pic_replaceup_E_Addr, pic_replacedn_E_Addr, pic_replaceup_C_Addr,pic_replacedn_C_Addr,0,  ""},
{PRE_USE,			PRE_SEL_SCR, 20,647,545, 105, 45, 0,   0,   0,   1,  1,   1,   pic_useup_E_Addr, pic_usedn_E_Addr, pic_useup_C_Addr,pic_usedn_C_Addr,0,  ""},

{NORMAL_SHORT,NORMAL_STDBY_SCR,20,852,420,150, 60, 0,   0,   0,   1,  1,   1,   pic_shortup_E_Addr, pic_shortdn_E_Addr, pic_shortup_C_Addr, pic_shortdn_C_Addr,0,  ""},
{ 0 },		
};


uint16_t woftab_prog[4]={65,57,83,59};
uint16_t woftab_select[9]={37,37,37,37,37,37,37,37,37};

TABLE_BTN table_btn[]=
{
//id            page        types  x1   y1    w   h enable updata  member_amount wpunit
{TABLE_PROG1, PROG_STDBY_SCR,   1,  68, 158, 264, 38,   0,    0,      4,   woftab_prog},
{TABLE_PROG2, PROG_STDBY_SCR,   1,  68, 216, 264, 38,   0,    0,      4,   woftab_prog},
{TABLE_PROG3, PROG_STDBY_SCR,   1,  68, 274, 264, 38,   0,    0,      4,   woftab_prog},
{TABLE_PROG4, PROG_STDBY_SCR,   1,  68, 332, 264, 38,   0,    0,      4,   woftab_prog},
{TABLE_PROG5, PROG_STDBY_SCR,   1,  68, 390, 264, 38,   0,    0,      4,   woftab_prog},
{TABLE_PROG6, PROG_STDBY_SCR,   1, 390, 158, 264, 38,   0,    0,      4,   woftab_prog},
{TABLE_PROG7, PROG_STDBY_SCR,   1, 390, 216, 264, 38,   0,    0,      4,   woftab_prog},
{TABLE_PROG8, PROG_STDBY_SCR,   1, 390, 274, 264, 38,   0,    0,      4,   woftab_prog},
{TABLE_PROG9, PROG_STDBY_SCR,   1, 390, 332, 264, 38,   0,    0,      4,   woftab_prog},
{TABLE_PROG10,PROG_STDBY_SCR,   1, 390, 390, 264, 38,   0,    0,      4,   woftab_prog},

{TABLE_SELECT,PROG_SEL_SCR,   10, 754, 180, 190, 333,  1,    0,      9,   woftab_select},
{ 0 },	
};

Text_BTN textbtn[]=
{//																					 &font_ASC_24x35
//id       page     types x1  y1  w   h  left top fillx,filly,value vis enable updata bg_colour text_colour char_size *str  
{KEY_ROT,   NORMAL_STDBY_SCR,  0, 20,110,330,150,  0,   0,    0,    0,   0,   0,   1,    1,       MAIN_BLUE,   GUI_WHITE,  0,  ""},
{KEY_SPEED, NORMAL_STDBY_SCR,  0, 20,250,330,150,  0,   0,    0,    0,   0,   0,   1,    1,     	MAIN_BLACK1, GUI_WHITE,  0,  ""},
{SET_SPEED, NORMAL_STDBY_SCR,  5, 40,300,250, 80,  0,   0,    0,    0,   0,   1,   0,    1,     	MAIN_BLACK2, MAIN_BLUE2, 3,  ""},
{KEY_TMIN, NORMAL_STDBY_SCR,   0, 20,410,160,180,  0,   0,    0,    0,   0,   0,   1,    1,       GUI_BLACK,  GUI_WHITE,  0,  ""},	
{KEY_TSEC,  NORMAL_STDBY_SCR,  0,180,410,160,180,  0,   0,    0,    0,   0,   0,   1,    1,       GUI_BLACK,  GUI_WHITE,  0,  ""},	
{SET_TIME, NORMAL_STDBY_SCR, 102,55,490,250, 80,  0,   0,    0,   0,  2000,   1,   0,    1,     	 MAIN_BLACK2, MAIN_BLUE2,  3,  ""},
{LAB_SPEED,  NORMAL_RUN_SCR,	 5,90,272,185,48, 0, 0,   0,   0,   0,   1,   0,    1,       MAIN_BLACK1,  MAIN_BLUE2,  2,  ""},
{LAB_RCF,  NORMAL_STDBY_SCR,   5,245,254,122, 34, 0,   0,    0,   0,   0,   1,   0,    1,       MAIN_BLACK2,  MAIN_BLUE2,  4,  ""},
{LAB_TMIN, MAIN_SCR,   2,532,173,200,186,25,  10,   30,   10,   0,   1,   1,    1,       MAIN_BLUE,  GUI_WHITE,  8,  ""},
{LAB_TSEC, MAIN_SCR,   2,732,173,200,186,25,  10,   30,   10,   0,   1,   1,    1,       MAIN_BLUE,  GUI_WHITE,  8,  ""},
{KEY_PROG, NORMAL_STDBY_SCR, 	 1,675,110,329,125,180,   0,    10,    10,   0,   1,   1,    1,       MAIN_BLUE4,  GUI_WHITE,  6,  "C"},
{KEY_ACC,  NORMAL_STDBY_SCR,	 1,350,410,157,180, 0, 105,   55,   10,   0,   1,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  2,  ""},
{KEY_DEC,  NORMAL_STDBY_SCR,   1,508,410,157,180, 0, 105,   55,   10,   0,   1,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  2,  ""},

{KEY_TEMP,  NORMAL_STDBY_SCR,	 0,675,290,330,110, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{SET_TEMP,  NORMAL_STDBY_SCR, 51,730,255,120,32, 0, 0,   0,   0,   200,   1,   0,    1,      MAIN_BLACK2,  MAIN_BLUE2,  4,  ""},
{LAB_TEMP,  NORMAL_STDBY_SCR,	51,730,324,195,54, 0, 0,   0,   0,   200,   1,   0,    1,      MAIN_BLACK2,  MAIN_BLUE2,  2,  ""},


{STATE_P2, MAIN_SCR,   0,339,  0,685,90,  0,   0,    0,    0,   0,   0,   0,    1,       MAIN_BLUE,  GUI_WHITE,  6,  ""},
{ENTRE_P2, SYS_SET_SCR,  20,778,506,206,64, 0,   0,    0,    0,    0,   1,   1,    1,       pic_Factory_set_E_Addr,  pic_Factory_set_C_Addr,  1,  ""},
{PASSW_P2, MAIN_SCR,  251,724,  0,300,90, 0,   0,    0,    0,    0,   0,   1,    1,       MAIN_BLUE,  GUI_WHITE,  1,  ""},

{KEY_SET,  NORMAL_STDBY_SCR,	 0,910,18,77,74, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{KEY_SPEED2,  NORMAL_RUN_SCR,	 0,83,135,263,99, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{SET_SPEED2,  NORMAL_RUN_SCR,	 5,182,134,80,32, 0, 0,   0,   0,   0,   1,   0,    1,       MAIN_BLACK1,  GUI_WHITE,  1,  ""},
{LAB_SPEED2,  NORMAL_RUN_SCR,	 5,90,178,185,48, 0, 0,   0,   0,   0,   1,   0,    1,       MAIN_BLACK1,  MAIN_BLUE2,  2,  ""},
{KEY_TEMP2,  NORMAL_RUN_SCR,	 0,83,347,263,99, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{SET_TEMP2,  NORMAL_RUN_SCR,	51,182,345,80,32, 0, 0,   0,   0,-200,   1,   0,    1,       MAIN_BLACK1,  GUI_WHITE,  1,  ""},
{LAB_TEMP2,  NORMAL_RUN_SCR,	51,90,394,185,48, 0, 0,   0,   0,-200,   1,   0,    1,       MAIN_BLACK1,  MAIN_BLUE2,  2,  ""},
{KEY_TMIN2,  NORMAL_RUN_SCR,	 0,381,169,131,262, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{KEY_TSEC2,  NORMAL_RUN_SCR,	 0,512,169,131,262, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{SET_TIME2,  NORMAL_RUN_SCR,	112,448,250,128,32, 0, 0,   0,   0,   0,   1,   0,    1,       MAIN_BLACK1,  GUI_WHITE,  1,  ""},
{LAB_TIME2,  NORMAL_RUN_SCR,	102,400,320,225,70, 0, 0,   0,   0,   0,   1,   0,    1,       MAIN_BLACK1,  MAIN_BLUE2,  8,  ""},


{PASSWORD_P3, SET_SCR,  0,0,  504,200,95, 0,   0,    0,    0,    0,   0,   1,    1,       MAIN_BLUE,  GUI_WHITE,  1,  ""},
{PASSWORD_P4, SET_SCR2,  0,0,  504,200,95, 0,   0,    0,    0,    0,   0,   1,    1,       MAIN_BLUE,  GUI_WHITE,  1,  ""},
{PASSWORD_P5, SET_SCR3,  0,0,  504,200,95, 0,   0,    0,    0,    0,   0,   1,    1,       MAIN_BLUE,  GUI_WHITE,  1,  ""},
{PASSWORD_P8, ROTOR_SCR1,  0,0,  504,200,95, 0,   0,    0,    0,    0,   0,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{PASSWORD1_P6, PAS_SCR,  110,512, 150,180, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{PASSWORD2_P6, PAS_SCR,  110,512, 280,180, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{PASSWORD3_P6, PAS_SCR,  0,300,326,140, 60, 0,  0,    0,    0,    0,   0,   0,    1,     MAIN_BLUE,  GUI_BLACK,  6,  "3"},
{PASSWORD4_P6, PAS_SCR,  0,300,421,140, 60, 0,  0,    0,    0,    0,   0,   0,    1,     MAIN_BLUE,  GUI_BLACK,  6,  "4"},


{B_KSP_P3, SET_SCR11,111,256,254,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{B_KSI_P3, SET_SCR11,111,768,254,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{LOCK_MODE,SET_SCR10, 110,256,191,200, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "feedback control"},
{OPEN_TIME,SET_SCR10, 111,768,191,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{ANGLE_P3, SET_SCR,  3,800,326,140, 60, 0,  0,    0,    0,    0,   1,   1,    1,     GUI_WHITE,  GUI_BLACK,  6,  ""},
{LID_CHECK,SET_SCR10, 110,256,254,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},

{DATA_P5, SET_SCR3,  0,300,136,180, 60, 0,  0,    0,    0,    0,   1,   1,    1,     GUI_WHITE,  GUI_BLACK,  1,  "191219"},
{NUMBER_P5, SET_SCR10, 110,768,443,225, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "12190001"},
{ROTOR_NUM_P8, ROTOR_SCR1, 111,220,117,80, 50, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  6,  ""},

{SP1_P8, ROTOR_SCR1,  1,506,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{SP2_P8, ROTOR_SCR1,  1,506,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{SP3_P8, ROTOR_SCR1,  1,506,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{SP4_P8, ROTOR_SCR1,  1,506,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},

{SP5_P8, ROTOR_SCR2,  1,506,180,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{SP6_P8, ROTOR_SCR2,  1,506,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{SP7_P8, ROTOR_SCR2,  1,506,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{SP8_P8, ROTOR_SCR2,  1,506,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{SP9_P8, ROTOR_SCR2,  1,506,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},

{RCF1_P8, ROTOR_SCR1,  1,577,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{RCF2_P8, ROTOR_SCR1,  1,577,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{RCF3_P8, ROTOR_SCR1,  1,577,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{RCF4_P8, ROTOR_SCR1,  1,577,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},

{RCF5_P8, ROTOR_SCR2,  1,577,180,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{RCF6_P8, ROTOR_SCR2,  1,577,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{RCF7_P8, ROTOR_SCR2,  1,577,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{RCF8_P8, ROTOR_SCR2,  1,577,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},
{RCF9_P8, ROTOR_SCR2,  1,577,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  10,  ""},

{BRIG, SYS_SET_SCR, 0,250,155,90, 55, 0,  0,   20,   20,    0,   0,   1,    1,     MAIN_BLUE,  GUI_BLACK,  0,  ""},
{COOL_V, PRE_COOL2_SCR, 	15,360,211,80, 32, 0,  0,   0,   0,    0,   1,   0,    1,     GUI_WHITE,  GUI_WHITE,  1,  ""},
{COOL_TIME, PRE_COOL2_SCR,112,360,271,80, 32, 0,  0,   0,   0,    0,   1,   0,    1,     GUI_WHITE,  GUI_WHITE,  1,  ""},
{COOL_TEMP, PRE_COOL2_SCR,151,360,331,80, 32, 0,  0,   0,   0,    0,   1,   0,    1,     GUI_WHITE,  GUI_WHITE,  1,  ""},

{BACK_SYS,  SYS_SET_SCR,	 0,910,18,75,75, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{PRE_COOL_SET, SYS_SET_SCR,  20, 40,506,206,64, 0,   0,    0,    0,    0,   1,   1,    1,       pic_Pre_cool_set_E_Addr,  pic_Pre_cool_set_C_Addr,  1,  ""},
{SYS_TIME_SET, SYS_SET_SCR,  20,286,506,206,64, 0,   0,    0,    0,    0,   1,   1,    1,       pic_System_time_E_Addr,  pic_System_time_C_Addr,  1,  ""},
{RECORD,			 SYS_SET_SCR,  20,532,506,206,64, 0,   0,    0,    0,    0,   1,   1,    1,       pic_Operation_record_E_Addr,  pic_Operation_record_C_Addr,  1,  ""},
{BACK_COOL,  COOL_SET_SCR,	 0,910,18,75,75, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{COOL_V_SET, COOL_SET_SCR, 	5,290,147,200, 60, 0,  0,   0,   0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  6,  ""},
{COOL_TEMP_SET, COOL_SET_SCR, 51,290,223,200, 60, 0,  0,   0,   0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  6,  ""},
{COOL_MIN_SET, COOL_SET_SCR, 	12,290,305,200, 60, 0,  0,   0,   0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  6,  ""},
{COOL_SEC_SET, COOL_SET_SCR, 	12,290,387,200, 60, 0,  0,   0,   0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  6,  ""},

//RTC_SCR
{RTC_YEAR,  RTC_SCR,  12,100,200,200, 60, 0,   0,   0,   0,   0,   1,   1,    1,     	 MAIN_BLUE,  GUI_WHITE,  6,  "\xe5\xb9\xb4"},
{RTC_MONTH, RTC_SCR,   2,350,200,100, 60, 0,   0,   0,   0,   0,   1,   1,    1,     	 MAIN_BLUE,  GUI_WHITE,  6,  "\xe6\x9c\x88"},
{RTC_DATE,  RTC_SCR,   2,500,200,100, 60, 0,   0,   0,   0,   0,   1,   1,    1,     	 MAIN_BLUE,  GUI_WHITE,  6,  "\xe6\x97\xa5"},
{RTC_HOUR,  RTC_SCR,   2,650,200,100, 60, 0,   0,   0,   0,   0,   1,   1,    1,     	 MAIN_BLUE,  GUI_WHITE,  6,  "\xe6\x97\xb6"},
{RTC_MINUTE,RTC_SCR,   2,800,200,100, 60, 0,   0,   0,   0,   0,   1,   1,    1,     	 MAIN_BLUE,  GUI_WHITE,  6,  "\xe5\x88\x86"},
{BACK_RTC,  RTC_SCR,	 0,910,18,75,75, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},

{LAB_RTC1,RTC_SCR,   13,30,24,160, 32, 0,   0,   0,   0,   0,   1,   0,    1,     	 MAIN_BLUE,  GUI_WHITE,  1,  ""},
{LAB_RTC2,RTC_SCR,   13,30,59,160, 32, 0,   0,   0,   0,   0,   1,   0,    1,     	 MAIN_BLUE,  GUI_WHITE,  1,  ""},

{ACC_DEC, SET_SCR2,  3,300,231,140, 60, 0,  0,    0,    0,    0,   1,   1,    1,     GUI_WHITE,  GUI_BLACK,  6,  ""},
{ADC_TIME,SET_SCR2,  3,300,326,140, 60, 0,  0,    0,    0,    0,   1,   1,    1,     GUI_WHITE,  GUI_BLACK,  6,  ""},
{SPEED_REF,SET_SCR2, 3,800,136,140, 60, 0,  0,    0,    0,    0,   1,   1,    1,     GUI_WHITE,  GUI_BLACK,  6,  ""},
{KP, 		 SET_SCR11,111,256,254,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{KI,		 SET_SCR11,111,768,254,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},

{FREEZR_TYPE,SET_SCR4,111,256,128,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{DISP_RATE,  SET_SCR4,111,768,128,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{DIFF_HIGH,  SET_SCR4,111,256,191,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{DIFF_LOW,   SET_SCR4,111,768,191,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{HEAT_TIMES, SET_SCR4,111,256,254,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{TIMP_DEVI,	 SET_SCR4,111,768,254,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},

{MODE_NAME, SET_SCR10,  110,256, 128,225, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "320AN-2"},

{RNAME1_P8, ROTOR_SCR1,  0,90,260,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RNAME2_P8, ROTOR_SCR1,  0,90,340,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RNAME3_P8, ROTOR_SCR1,  0,90,420,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RNAME4_P8, ROTOR_SCR1,  0,90,500,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{RNAME5_P8, ROTOR_SCR2,  0,90,180,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RNAME6_P8, ROTOR_SCR2,  0,90,260,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RNAME7_P8, ROTOR_SCR2,  0,90,340,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RNAME8_P8, ROTOR_SCR2,  0,90,420,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RNAME9_P8, ROTOR_SCR2,  0,90,500,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{RTYPE1_P8, ROTOR_SCR1,  0,298,260,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RTYPE2_P8, ROTOR_SCR1,  0,298,340,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RTYPE3_P8, ROTOR_SCR1,  0,298,420,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RTYPE4_P8, ROTOR_SCR1,  0,298,500,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{RTYPE5_P8, ROTOR_SCR2,  0,298,180,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RTYPE6_P8, ROTOR_SCR2,  0,298,260,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RTYPE7_P8, ROTOR_SCR2,  0,298,340,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RTYPE8_P8, ROTOR_SCR2,  0,298,420,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{RTYPE9_P8, ROTOR_SCR2,  0,298,500,207, 80, 0,  0,    2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{BACK_RUN,  RUN_REC_SCR,	 0,910,18,75,75, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{HIS_RECORD,RUN_REC_SCR,  20,734,302,206,64, 0,   0,    0,    0,    0,   1,   1,    1,       pic_Historical_record_E_Addr,  pic_Historical_record_C_Addr,  1,  ""},

//id       page      types x1  y1  w   h  left top fillx,filly,value  vis enable updata bg_colour text_colour char_size *str  		
{START_ITEM,HIS_REC_SCR,  1,155,526, 90,40, 0,   0,  10,   4,   0,   1,   1,    1,    	 GUI_WHITE,  GUI_BLACK,  1,  ""},//起始条目
{END_ITEM,  HIS_REC_SCR,  1,390,526, 90,40, 0,   0,   0,   4,   0,   1,   1,    1,    	 GUI_WHITE,  GUI_BLACK,  1,  ""},//结束条目

{MAX_CNT,NORMAL_RUN_SCR,  5,20,510, 160,32, 0,   0,   0,   4,   0,   0,   0,    1,    	 GUI_WHITE,  GUI_BLACK,  1,  ""},
{MAX_V,  NORMAL_RUN_SCR,  5,20,542, 160,32, 0,   0,   0,   4,   0,   0,   0,    1,    	 GUI_WHITE,  GUI_BLACK,  1,  ""},

{BOOT_TIME, SET_SCR10,  111,600,317,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "S"},

{RUN_CURVE,NORMAL_RUN_SCR, 20,94,520,104,62, 0,   0,    0,    0,    0,   1,   1,    1,       pic_curve_key,  pic_curve_key,  1,  ""},
{CURVE_RUN,CURVE_SCR,  		 20,94,520,104,62, 0,   0,    0,    0,    0,   1,   1,    1,       pic_running_key,  pic_running_key,  1,  ""},

{KEY_SPEED3,  CURVE_SCR,	 0,804,250,200,99, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{SET_SPEED3,  CURVE_SCR,	 5,902,249,80,32, 0, 0,   0,   0,    0,   1,   0,    1,       MAIN_BLACK1,  GUI_WHITE,  1,  ""},
{LAB_SPEED3,  CURVE_SCR,	 5,800,298,185,48, 0, 0,   0,   0,   0,   1,   0,    1,       MAIN_BLACK1,  MAIN_BLUE2,  2,  ""},

{KEY_TMIN3,  CURVE_SCR,	 0,804,135,100,99, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{KEY_TSEC3,  CURVE_SCR,	 0,904,135,100,99, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{SET_TIME3,  CURVE_SCR, 102,902,134,80,32, 0, 0,   0,   0,   0,   1,   0,    1,       MAIN_BLACK1,  GUI_WHITE,  1,  ""},
{LAB_TIME3,  CURVE_SCR, 102,810,178,185,48, 0, 0,   0,   0,   0,   1,   0,    1,       MAIN_BLACK1,  MAIN_BLUE2,  2,  ""},

{CURVE_RECORD,RUN_REC_SCR,  20,500,302,206,64, 0,   0,    0,    0,    0,   1,   1,    1,       pic_Curve_record_E_Addr,  pic_Curve_record_C_Addr,  1,  ""},
{BACK_CURVE,  CURVE_REC_SCR,	 0,910,18,75,75, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},

//id       page           types x1  y1  w   h  left top fillx,filly,value  vis enable updata bg_colour text_colour char_size *str  
{LAB_SPEED_SET,PROG_RUN_SCR,31,156,202, 80, 32, 0,   0,    0,   0,    0,   1,   0,    1,     MAIN_BLACK1,  GUI_WHITE,  1,  "#"},
{LAB_SPEED_MEA,PROG_RUN_SCR,31, 72,242,185, 48, 0,   0,    0,   0,    0,   1,   0,    1,     MAIN_BLACK1,  GUI_WHITE,  2,  ""},	
{LAB_TEMP_SET, PROG_RUN_SCR,51,156,368, 80, 32, 0,   0,    0,   0,    0,   1,   0,    1,     MAIN_BLACK1,  GUI_WHITE,  1,  ""},	
{LAB_TEMP_MEA, PROG_RUN_SCR,51, 72,408,160, 48, 0,   0,    0,   0,    0,   1,   0,    1,     MAIN_BLACK1,  GUI_WHITE,  2,  ""},
{LAB_PROCESS,  PROG_RUN_SCR,33, 65,528, 64, 32, 0,   0,    0,   0,    0,   1,   0,    1,     MAIN_BLACK1,  GUI_WHITE,  1,  ""},
{LAB_TIME_SET, PROG_RUN_SCR,112,460,300,104, 32, 0,   0,    0,   0,    0,   1,   0,    1,     MAIN_BLACK1,  GUI_WHITE,  1,  ""},
{LAB_TIME_MEA, PROG_RUN_SCR,102,400,368,225, 70, 0,   0,    0,   0,    0,   1,   0,    1,     MAIN_BLACK1,  GUI_WHITE,  8,  ""},
	
{PROG_NAME,PROG_EDIT_SCR,    0,770,194,186, 32, 0,   0,    4,   4,    0,   1,   1,    1, MAIN_BLACK2,  GUI_WHITE,  0,  "CFG"},
{KEY_ROTOR,PROG_EDIT_SCR,   30,770,238,186, 56, 0,   16,    4,   4,    0,   1,   1,    1, MAIN_BLACK2,  GUI_WHITE,  0,  "A-1"},
{LAB_MAX_SPEED,PROG_EDIT_SCR,31,835,306, 60,32, 0,   0,    0,   4,    0,   1,   0,    1, MAIN_BLACK2,  GUI_WHITE,  0,  ""},
{LAB_MAX_RCF,PROG_EDIT_SCR,  31,835,350, 60,32, 0,   0,    0,   4,    0,   1,   0,    1, MAIN_BLACK2,  GUI_WHITE,  0,  ""},
{LAB_SET_TIME,  PROG_RUN_SCR,102,200,528, 80,32, 0,   0,    0,   0,    0,   1,   0,    1, MAIN_BLACK1,  GUI_WHITE,  1,  ""},

{KEY_TEMP3,  CURVE_SCR,	 0,804,370,200,99, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{SET_TEMP3,  CURVE_SCR,	51,902,369,80, 32, 0, 0,   0,   0,-200,   1,   0,    1,       MAIN_BLACK1,  GUI_WHITE,   1,  ""},
{LAB_TEMP3,  CURVE_SCR,	51,800,418,185,48, 0, 0,   0,   0,-200,   1,   0,    1,       MAIN_BLACK1,  MAIN_BLUE2,  2,  ""},

{ACC1_P8, ROTOR_SCR1,  1,648,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ACC2_P8, ROTOR_SCR1,  1,648,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ACC3_P8, ROTOR_SCR1,  1,648,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ACC4_P8, ROTOR_SCR1,  1,648,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{ACC5_P8, ROTOR_SCR2,  1,648,180,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ACC6_P8, ROTOR_SCR2,  1,648,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ACC7_P8, ROTOR_SCR2,  1,648,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ACC8_P8, ROTOR_SCR2,  1,648,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ACC9_P8, ROTOR_SCR2,  1,648,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{ADC1_P8, ROTOR_SCR1,  1,719,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ADC2_P8, ROTOR_SCR1,  1,719,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ADC3_P8, ROTOR_SCR1,  1,719,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ADC4_P8, ROTOR_SCR1,  1,719,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{ADC5_P8, ROTOR_SCR2,  1,719,180,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ADC6_P8, ROTOR_SCR2,  1,719,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ADC7_P8, ROTOR_SCR2,  1,719,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ADC8_P8, ROTOR_SCR2,  1,719,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ADC9_P8, ROTOR_SCR2,  1,719,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{ID1_P8, ROTOR_SCR1,  1,932,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ID2_P8, ROTOR_SCR1,  1,932,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ID3_P8, ROTOR_SCR1,  1,932,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ID4_P8, ROTOR_SCR1,  1,932,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{ID5_P8, ROTOR_SCR2,  1,932,180,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ID6_P8, ROTOR_SCR2,  1,932,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ID7_P8, ROTOR_SCR2,  1,932,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ID8_P8, ROTOR_SCR2,  1,932,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{ID9_P8, ROTOR_SCR2,  1,932,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{BACK_SET,   SET_SCR10,	 0, 45,  13,85, 85, 0,  0,    0,    0,    0,   0,   1,    1,   MAIN_BLACK2, MAIN_BLUE2,  0,  ""},
{COOL_MODE,  SET_SCR10,110,768, 128,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{ALARM_STATE,SET_SCR10,110,768, 254,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{TIMER_UNIT, SET_SCR10,110,256, 317,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{ROTOR_ID, 	 SET_SCR10,110,256, 380,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{START_DEG,  SET_SCR10,111,600, 380,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{STEP_DEG,   SET_SCR10,111,890, 380,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{DEBUG_MODE, SET_SCR10,110,256, 443,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{ROTOR_SET,	 SET_SCR10,110, 24,506,220,60, 0,   0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "Rotor setting"},
{PASSWORD_SET,SET_SCR10,110,268,506,220,60, 0,   0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "Password"},
{COOL_SET,		SET_SCR10,110,512,506,220,60, 0,   0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "Cool setting"},
{KEY_IMPORT,SET_SCR10,110,756,506, 110,60, 0,   0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "Import"},
{KEY_EXPORT,SET_SCR10,110,890,506, 110,60, 0,   0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "Export"},
{SET_NEXT, SET_SCR10,	 0, 894,  13,85, 85, 0,  0,    0,    0,    0,   0,   1,    1,   MAIN_BLACK2, MAIN_BLUE2,  0,  ""},
{SET_BACK, SET_SCR11,	 0, 894,  13,85, 85, 0,  0,    0,    0,    0,   0,   1,    1,   MAIN_BLACK2, MAIN_BLUE2,  0,  ""},
{DRIVER_MODE,SET_SCR11,110,256, 128,225, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{START_PWM,  SET_SCR11,111,256, 191,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{FREQ_RATA,  SET_SCR11,111,256, 191,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{START_FREQ, SET_SCR11,111,256, 254,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{START_VOLT, SET_SCR11,111,768, 254,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{BRK_PWM,  	 SET_SCR11,111,256, 317,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{BRK_TIME,   SET_SCR11,111,768, 317,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{GEAR_RATIO, SET_SCR11,153,256, 380,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{SCREEN_SAVER, SET_SCR10,  111,910,317,90, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "M"},
{PAS_BACK,   PAS_SCR,	   0, 45,  13, 85, 85, 0,  0,    0,    0,    0,   0,   1,    1,   MAIN_BLACK2, MAIN_BLUE2,  0,  ""},
{DRIVER_VER, SET_SCR11,110,256, 317,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},

{BACK_ROT, ROT_SEL_SCR,	 0,  45,  13,85, 85, 0,  0,    0,    0,    0,   0,   1,    1,   MAIN_BLACK2, MAIN_BLUE2,  0,  ""},
{ROT_NEXT, ROT_SEL_SCR,	 0, 894,  13,85, 85, 0,  0,    0,    0,    0,   0,   1,    1,   MAIN_BLACK2, MAIN_BLUE2,  0,  ""},
{ROT_BACK, ROT_SEL_SCR,	 0, 794,  13,85, 85, 0,  0,    0,    0,    0,   0,   1,    1,   MAIN_BLACK2, MAIN_BLUE2,  0,  ""},

{ROT_SEL1, ROT_SEL_SCR,200, 0,  149,1024, 36, 0,  0,    0,    0,    0,   1,   1,    1,   MAIN_BLACK2, GUI_WHITE,  1,  ""},
{ROT_SEL2, ROT_SEL_SCR,200, 0,  193,1024, 36, 0,  0,    0,    0,    0,   1,   1,    1,   MAIN_BLACK2, GUI_WHITE,  1,  ""},
{ROT_SEL3, ROT_SEL_SCR,200, 0,  237,1024, 36, 0,  0,    0,    0,    0,   1,   1,    1,   MAIN_BLACK2, GUI_WHITE,  1,  ""},
{ROT_SEL4, ROT_SEL_SCR,200, 0,  281,1024, 36, 0,  0,    0,    0,    0,   1,   1,    1,   MAIN_BLACK2, GUI_WHITE,  1,  ""},
{ROT_SEL5, ROT_SEL_SCR,200, 0,  325,1024, 36, 0,  0,    0,    0,    0,   1,   1,    1,   MAIN_BLACK2, GUI_WHITE,  1,  ""},
{ROT_SEL6, ROT_SEL_SCR,200, 0,  369,1024, 36, 0,  0,    0,    0,    0,   1,   1,    1,   MAIN_BLACK2, GUI_WHITE,  1,  ""},
{ROT_SEL7, ROT_SEL_SCR,200, 0,  413,1024, 36, 0,  0,    0,    0,    0,   1,   1,    1,   MAIN_BLACK2, GUI_WHITE,  1,  ""},
{ROT_SEL8, ROT_SEL_SCR,200, 0,  457,1024, 36, 0,  0,    0,    0,    0,   1,   1,    1,   MAIN_BLACK2, GUI_WHITE,  1,  ""},
{ROT_SEL9, ROT_SEL_SCR,200, 0,  501,1024, 36, 0,  0,    0,    0,    0,   1,   1,    1,   MAIN_BLACK2, GUI_WHITE,  1,  ""},
{ROT_SEL10,ROT_SEL_SCR,200, 0,  545,1024, 36, 0,  0,    0,    0,    0,   1,   1,    1,   MAIN_BLACK2, GUI_WHITE,  1,  ""},

{DEC1_P8, ROTOR_SCR1,  1,790,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DEC2_P8, ROTOR_SCR1,  1,790,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DEC3_P8, ROTOR_SCR1,  1,790,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DEC4_P8, ROTOR_SCR1,  1,790,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{DEC5_P8, ROTOR_SCR2,  1,790,180,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DEC6_P8, ROTOR_SCR2,  1,790,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DEC7_P8, ROTOR_SCR2,  1,790,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DEC8_P8, ROTOR_SCR2,  1,790,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DEC9_P8, ROTOR_SCR2,  1,790,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{DDC1_P8, ROTOR_SCR1,  1,861,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DDC2_P8, ROTOR_SCR1,  1,861,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DDC3_P8, ROTOR_SCR1,  1,861,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DDC4_P8, ROTOR_SCR1,  1,861,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{DDC5_P8, ROTOR_SCR2,  1,861,180,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DDC6_P8, ROTOR_SCR2,  1,861,260,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DDC7_P8, ROTOR_SCR2,  1,861,340,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DDC8_P8, ROTOR_SCR2,  1,861,420,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},
{DDC9_P8, ROTOR_SCR2,  1,861,500,70, 80, 0,  0,   2,   20,    0,   1,   1,    1,     MAIN_BLACK1,  GUI_WHITE,  0,  ""},

{LAB_RCF_MEA,PROG_RUN_SCR,31, 72,309,185, 48, 0,   0,    0,   0,    0,   1,   0,    1,     MAIN_BLACK1,  GUI_WHITE,  2,  ""},
{PIC_IMPORT,	SET_SCR11,110, 24,506,220,60, 0,   0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "PIC Import1"},
{PIC_IMPORT2,	SET_SCR11,110,268,506,220,60, 0,   0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "PIC Import2"},
{PIC_IMPORT3,	SET_SCR11,110,512,506,220,60, 0,   0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "PIC Import3"},
{PRE_IMPORT,PROG_STDBY_SCR,110,740,420,110,60, 0,   0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "Import"},
{PRE_EXPORT,PROG_STDBY_SCR,110,860,420,110,60, 0,   0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "Export"},

{KEY_HELP,	SYS_SET_SCR,110, 870,420,110,60, 0,   0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  "HELP"},
{BACK_HELP,HELP_SCR1,	 0, 0,  0,1024, 600, 0,  0,    0,    0,    0,   0,   1,    1,   MAIN_BLACK2, MAIN_BLUE2,  0,  ""},

{HELP_NUM, SET_SCR11,111,256, 443,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{LAB_MODE,NORMAL_STDBY_SCR,0, 400,40,275, 40, 0,   0,    0,   0,    0,   1,   0,    1,     MAIN_BLUE,  GUI_WHITE,  6,  ""},	
{VFD_MODE,SET_SCR11,110,256, 191,225, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},

{PID_P,    COOL_SET_SCR,  53,740,147,200, 60, 0,  0,   0,   0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  6,  ""},
{PID_I,    COOL_SET_SCR,  53,740,223,200, 60, 0,  0,   0,   0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  6,  ""},
{PID_N, 	 COOL_SET_SCR, 	53,740,305,200, 60, 0,  0,   0,   0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  6,  ""},
{PID_TEMP, COOL_SET_SCR, 	51,740,387,200, 60, 0,  0,   0,   0,    0,   1,   0,    1,     MAIN_BLUE,  GUI_WHITE,  6,  ""},
{PID_INIT, COOL_SET_SCR, 110,392,469,240, 60, 0,  0,   0,   0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  6,  ""},

{KEY_ACC2,  NORMAL_RUN_SCR,	 0,696,135,132,99, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{KEY_DEC2,  NORMAL_RUN_SCR,	 0,828,135,132,99, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{KEY_ACC3,  CURVE_SCR,	 0,804,490,100,99, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},
{KEY_DEC3,  CURVE_SCR,	 0,904,490,100,99, 0, 0,   0,   0,   0,   0,   1,    1,       MAIN_BLACK2,  MAIN_BLUE2,  0,  ""},

{PID_TEMP2, COOL_SET_SCR, 51,740,469,200, 60, 0,  0,   0,   0,    0,   1,   0,    1,     MAIN_BLUE,  GUI_WHITE,  6,  ""},

{COOL_CTRL, SET_SCR4,111,256,317,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},

{SET_SPEED4, NORMAL_SHORT_SCR, 5, 90,194,125,32, 0, 0,   0,   0,    0,   1,   0,    1,       MAIN_BLACK1,  GUI_WHITE,  4,  ""},
{LAB_SPEED4, NORMAL_SHORT_SCR, 5,390,148,244,64, 0, 0,   0,   0,    0,   1,   0,    1,       MAIN_BLACK1, MAIN_BLUE2,  3,  ""},
{LAB_RCF4,	 NORMAL_SHORT_SCR, 5,420,276,184,48, 0, 0,   0,   0,    0,   1,   0,    1,       MAIN_BLACK1, MAIN_BLUE2,  2,  ""},
{LAB_THOUR4, NORMAL_SHORT_SCR, 2,348,368, 96,64, 0, 0,   0,   0,    0,   1,   0,    1,       MAIN_BLACK1,  GUI_WHITE,  3,  ""},
{LAB_TMIN4,  NORMAL_SHORT_SCR, 2,464,368, 96,64, 0, 0,   0,   0,    0,   1,   0,    1,       MAIN_BLACK1,  GUI_WHITE,  3,  ""},
{LAB_TSEC4,  NORMAL_SHORT_SCR, 2,580,368, 96,64, 0, 0,   0,   0,    0,   1,   0,    1,       MAIN_BLACK1,  GUI_WHITE,  3,  ""},

{SET_TEMP4,  NORMAL_SHORT_SCR,51,182,384, 80,32, 0, 0,   0,   0,-200,   1,   0,    1,       MAIN_BLACK1,  GUI_WHITE,  1,  ""},
{LAB_TEMP4,  NORMAL_SHORT_SCR,51, 90,434,125,32, 0, 0,   0,   0,-200,   1,   0,    1,       MAIN_BLACK1,  MAIN_BLUE2,  4,  ""},

{FLAG_LH, SET_SCR11,110,768, 380,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{LH_TIME, SET_SCR11,111,768, 443,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},

{COMP_PRO_SEL,SET_SCR4,110,768,317,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{PRO_DELAY,  	SET_SCR4,111,256,380,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{OPEN_DELAY,  SET_SCR4,111,768,380,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{CLOSE_DELAY, SET_SCR4,111,256,443,110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},

{STANDBY_DELAY, SET_SCR4,111,768,443, 110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{KEY_DEFROST,		SET_SCR4,110,256,506, 110, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{KEY_HL_SW, 	 SET_SCR11,110,768,128, 220, 35, 0,  0,    0,    0,    0,   1,   1,    1,     MAIN_BLUE,  GUI_WHITE,  1,  ""},
{ 0 },			  
};

void get_touch_val(void)
{
//	int16_t z1_ad,z2_ad;
	GUI_PID_STATE TouchState;
	uint32_t xPhys=0,yPhys=0;
	static uint8_t filter_cnt=0;
	uint16_t table_x;
	int i,j;

	GUI_TOUCH_GetState(&TouchState);
//	xPhys = TouchState.x;
//	yPhys = TouchState.y;
	if(XTLeft_Value<=X_AD_val&&X_AD_val<=XBRight_Value&&XTLeft_Value<XBRight_Value)
	{
		xPhys=(X_AD_val-XTLeft_Value)*1023/(XBRight_Value-XTLeft_Value);
		disp_x=xPhys;
	}
	else
	{
		xPhys=0;
	}
	if(YTLeft_Value<=Y_AD_val&&Y_AD_val<=YBRight_Value&&YTLeft_Value<YBRight_Value)
	{
		yPhys=(Y_AD_val-YTLeft_Value)*599/(YBRight_Value-YTLeft_Value);
		disp_y=yPhys;
	}
	else
	{
		yPhys=0;
	}
//	if(mode_choose)
//	{
//		disp_x=xPhys;
//		disp_y=yPhys;
//	}

	if(flag_touch)
	{
		if(Flag_Bit.CorrectTouch)
		{
			if(!Flag_Bit.CorrectKey)
			{
				switch(CorrectNum)
				{
					case 0:
					case 1:
						if((X_AD_val>100&&X_AD_val<2000)&&(Y_AD_val>100&&Y_AD_val<2000))
						{
							XADValue[CorrectNum]=X_AD_val;
							YADValue[CorrectNum]=Y_AD_val;
							Flag_Bit.CorrectKey=1;
						}
						break;
					case 2:
						if((X_AD_val>XADValue[1])&&(Y_AD_val>100&&Y_AD_val<2000))
						{
							XADValue[CorrectNum]=X_AD_val;
							YADValue[CorrectNum]=Y_AD_val;
							Flag_Bit.CorrectKey=1;
						}										   
						break;
					case 3:
						if((X_AD_val>XADValue[1])&&(Y_AD_val>YADValue[1]))
						{
							XADValue[CorrectNum]=X_AD_val;
							YADValue[CorrectNum]=Y_AD_val;
							Flag_Bit.CorrectKey=1;
						}
						break;
					case 4:
						if((X_AD_val<XADValue[2])&&(Y_AD_val>YADValue[1]))
						{
							XADValue[CorrectNum]=X_AD_val;
							YADValue[CorrectNum]=Y_AD_val;
							Flag_Bit.CorrectKey=1;
						}
						break;
					default:
						break;		
				}
			}
		}
		else
		{
			if(!Flag_Bit.TouchDown)
			{
				Flag_Bit.TouchDown=1;	
			}
		}
		
	}
	else
	{
		if(Flag_Bit.CorrectTouch)
		{
			if(Flag_Bit.CorrectKey)
			{
				Flag_Bit.CorrectKey=0;
			   	switch(CorrectNum)
				{
					case 0:
						CorrectNum++;
					case 1:
						if((XADValue[CorrectNum]>100&&XADValue[CorrectNum]<2000)&&(YADValue[CorrectNum]>100&&YADValue[CorrectNum]<2000))
						 	CorrectNum++;
						break;
					case 2:
						if((XADValue[CorrectNum]>XADValue[1])&&(YADValue[CorrectNum]>100&&YADValue[CorrectNum]<2000))
							CorrectNum++;										   
						break;                  
					case 3:
						if((XADValue[CorrectNum]>XADValue[1])&&(YADValue[CorrectNum]>YADValue[1]))
							CorrectNum++;
						break;
					case 4:
						if((XADValue[CorrectNum]<XADValue[2])&&(YADValue[CorrectNum]>YADValue[1]))
						CorrectNum++;
						break;
				}
				
				flag_pass_updata=1;
				if(CorrectNum>=5)
				{
					Flag_Bit.CorrectTouch=0;
					menu_page=NORMAL_STDBY_SCR;//切换到主界面

					XTLeft_Value=(XADValue[1]+XADValue[4])/2;
					YTLeft_Value=(YADValue[1]+YADValue[2])/2;
					XBRight_Value=(XADValue[2]+XADValue[3])/2;
					YBRight_Value=(YADValue[3]+YADValue[4])/2;

					XBRight_Value=XBRight_Value+(XBRight_Value-XTLeft_Value)*5/118;
					if(XTLeft_Value>(XBRight_Value-XTLeft_Value)*5/118)
						XTLeft_Value=XTLeft_Value-(XBRight_Value-XTLeft_Value)*5/118;
					else
						XTLeft_Value=10;
					if(XTLeft_Value<10)
						XTLeft_Value=10;

					YBRight_Value=YBRight_Value+(YBRight_Value-YTLeft_Value)/13;
					if(YTLeft_Value>(YBRight_Value-YTLeft_Value)*2/13)
						YTLeft_Value=YTLeft_Value-(YBRight_Value-YTLeft_Value)/13;
					else
						YTLeft_Value=10;

					if(YTLeft_Value<10)
						YTLeft_Value=10;
						
					GUI_TOUCH_Calibrate(GUI_COORD_X,0,1024,XTLeft_Value,XBRight_Value); 		
					GUI_TOUCH_Calibrate(GUI_COORD_Y,0,600,YTLeft_Value,YBRight_Value);
					set_param();
				}
			}
		}
		if(Flag_Bit.TouchDown)
		{
			if(spk_num)
			{
				spk_num=0;
				ctrl_spk(0);
			}
		}
		if(Flag_Bit.TouchDown&&(menu_page==NORMAL_STDBY_SCR))
		{
			Flag_Bit.TouchDown=0;

			NullTouchNum++;
			TouchTimer=3;
			if(NullTouchNum>20)
			{
				menu_page=CALIBRATE_SCR;//切换到坐标校准界面
				Flag_Bit.CorrectTouch=1;
				Flag_Bit.CorrectKey=0;
				CorrectNum=0;
				NullTouchNum=0;
			}
		}
//		else if(Flag_Bit.TouchDown&&menu_page==ERROR_SCR)
//		{
//			Flag_Bit.TouchDown=0;
//			if(flag_error_val)
//			{
//				flag_error_val=0;
//				spk_num=0;
//				ctrl_spk(0);
//			}
//		}
		else if(menu_page!=NORMAL_STDBY_SCR)
		{
			Flag_Bit.TouchDown=0;
			TouchTimer=0;
			NullTouchNum=0;
		}
		if(TouchTimer)
		{
		 	TouchTimer--;
		}
		else
		{
			NullTouchNum=0;
		}
	}
//	if(TouchState.Pressed)
	if(flag_touch)
	{
		Backlight_cnt=0;
		if(falg_Backlight)
		{
			TFTLCD_Brightness(100);
			falg_Backlight=0;
		}
		i=0;
		if(flag_btn_press==0)
		{
			while(keyboard[i].id)
			{
				if((keyboard[i].page==menu_page)&&keyboard[i].enable&&((xPhys>keyboard[i].x1)&&(xPhys<keyboard[i].x1+keyboard[i].width))&&((yPhys>keyboard[i].y1)&&(yPhys<keyboard[i].y1+keyboard[i].height)))
				{
					key_num=keyboard[i].id;
					flag_btn_press=1;
					keyboard[i].up=0;
					keyboard[i].updata=1;
					if(keyboard[i].types<250)
						flag_buf_spk=1;
					break;
				}
				i++;
			}
			i=0;
			while(textbtn[i].id)
			{
				if((textbtn[i].page==menu_page)&&textbtn[i].enable&&((xPhys>textbtn[i].x1)&&(xPhys<textbtn[i].x1+textbtn[i].width))&&((yPhys>textbtn[i].y1)&&(yPhys<textbtn[i].y1+textbtn[i].height)))
				{
					key_num=textbtn[i].id;
					flag_btn_press=1; 
					if(textbtn[i].types<250)
						flag_buf_spk=1;
					break;
				}
				i++;
			}
			i=0;
			while(table_btn[i].id)
			{
				if((table_btn[i].page==menu_page)&&table_btn[i].enable&&((xPhys>table_btn[i].x1)&&(xPhys<table_btn[i].x1+table_btn[i].width))&&((yPhys>table_btn[i].y1)&&(yPhys<table_btn[i].y1+table_btn[i].height)))
				{
					key_num=table_btn[i].id;
					if(table_btn[i].types<10)//横向列表
					{
						table_x=table_btn[i].x1;
						for(j=0;j<table_btn[i].member_amount;j++)
						{
							table_x+=table_btn[i].wpunit[j];
							if(xPhys<table_x)
							{
								table_val=j;
								break;
							}
						}
					}
					else//纵向列表
					{
						table_x=table_btn[i].y1;
						for(j=0;j<table_btn[i].member_amount;j++)
						{
							table_x+=table_btn[i].wpunit[j];
							if(yPhys<table_x)
							{
								table_val=j;
								break;
							}
						}
					}
					flag_btn_press=1; 
					flag_buf_spk=1;
					NullTouchNum=0;
					break;
				}
				i++;
			}
		}
		screen_saver_cnt=0;
		if(flag_screen_saver)
		{
			flag_screen_saver=0;
			flag_btn_press=1;
			menu_page=NORMAL_STDBY_SCR;
		}
	}
	else
	{
		flag_btn_press=0;
		i=0;
		while(keyboard[i].id)
		{
			if(keyboard[i].up==0)
			{
				keyboard[i].up=1;
				keyboard[i].updata=1;
			}
			i++;
		}
	}
}
//types:0:无小数，1:一位小数
void kbd_init(uint16_t code,double min,double max,uint8_t types)
{
	input_types=types;
	kbd_max_val=max;
	kbd_min_val=min;
	key_code=code;
	kbd_value=0;
	if(menu_page!=KBD_SCR)
		menu_fore=menu_page;
	menu_page=KBD_SCR;	
}
//num 字符个数,最大30
void kbd2_init(uint16_t code,uint8_t num)
{
	uint8_t i;
	flag_minuscule=0;
		keyboard[KBD_OCK-KBD_ST_NUM].value=flag_minuscule;
	for(i=KBD_q;i<=KBD_m;i++)
	{
		keyboard[i-KBD_ST_NUM].str=majusculeText[i-KBD_q];
	}
	char_num=num;
	if(char_num>30)
	{
		char_num=30;
	}
	key_code=code;
	if(menu_page!=FULL_KBD_SCR)
		menu_fore=menu_page;
	menu_page=FULL_KBD_SCR;	
}

char itoc(int num)
{
	return(num+48);
}
//char itoc2(int num)
//{
//	return(num+3);
//}

double atof_mine(char *strfloat)
{
	double numfloat = 0;     
	int i = 0;     
	double t = 10;     
	while(strfloat[i] != '\0')     
	{          
		if(strfloat[i] >= '0' && strfloat[i] <= '9')         
		{             
			if( t == 10)             
				numfloat = numfloat * t + strfloat[i] - 48;             
			else            
			{                 			
				numfloat += ( strfloat[i] - 48 ) * t;                 
				t = t*0.1;             
			}         
		}         
		if( strfloat[i] == '.' )         
		{             
			t = 0.1; 
		}         
		i++;     
	}     
	if( strfloat[0] == '-' )         
	numfloat = 0 - numfloat;
	return numfloat; 
}

void menu1_action(void)
{
	uint8_t i;
	int len,x;
	char c;
	DEF_U16 temp_16;
	switch(key_num)
	{
		case KEY_1:
		case KEY_2:
		case KEY_3:
		case KEY_4:
		case KEY_5:
		case KEY_6:
		case KEY_7:
		case KEY_8:
		case KEY_9:
		case KEY_0:
			if(strlen(sring_input)<8)
			{
				c=itoc(key_num);
				if(key_num==KEY_0)
					c='0';
				if(input_types>=10)
				{
					if((sring_input[0]=='0')&&(strlen(sring_input)==1)&&(flag_kbd_input==0))	//如果是第一个字符
						sring_input[0]=c;
					else	  //将0-9加入到字符串最后
					{
					//	strcat(sring_input,&c);
						len=strlen(sring_input);
						sring_input[len]=c;
						sring_input[len+1]='\0';
					}
				}
				else
				{
					if((sring_input[0]=='0')&&(strlen(sring_input)==1))	//如果是第一个字符
						sring_input[0]=c;
					else	  //将0-9加入到字符串最后
					{
						len=strlen(sring_input);
						sring_input[len]=c;
						sring_input[len+1]='\0';
					}
					//	strcat(sring_input,&c);
				}
				flag_pass_updata=1;
				flag_kbd_input=1;
			}
			break;
		case KEY_ESC:
			strcpy(sring_input,"0");
		
			if(key_code==PASSWORD_P3)
				menu_page=SET_SCR;
			else if(key_code==PASSWORD_P4)
				menu_page=SET_SCR2;
			else if(key_code==PASSWORD_P5)
				menu_page=SET_SCR3;
			else if(key_code==PASSWORD_P8)
				menu_page=ROTOR_SCR1;
			else
			{
				menu_page=menu_fore;
			}
		
		//	menu_page=menu_fore;
			kbd_value=0;
			key_code=0;
			password_step=0;
			flag_sub_page=1;
			set_stage=0;
			break;
		case KEY_SUB:
			if((strlen(sring_input)<9)&&(input_types<10))
			{
				char c;
				if((sring_input[0]=='0')&&(strlen(sring_input)==1))	//如果为第一个字符
				{
					c='-';
					sring_input[0]=c;
				}
				else if(sring_input[0]=='-')  //第一个字符为'-'  ，去掉'-'
				{
					len=strlen(sring_input);
					for(x=0;x<=len-2;x++)
					{
						sring_input[x]=sring_input[x+1];
					}
					sring_input[len-1]='\0';	
				}
				else if(strlen(sring_input)<8)  //在字符串开始插入-号
				{
					c='-';
					len=strlen(sring_input);
					for(x=len-1;x>=0;x--)
					{
						sring_input[x+1]=sring_input[x];
					}
					sring_input[0]=c;
					sring_input[len+1]='\0';	
				}
				flag_pass_updata=1;
			}
			break;
		case KEY_CLR:	 //去掉最后一位
			len=strlen(sring_input);
			if(len>1)
			{
				sring_input[len-1]='\0';
			}
			else if(len==1)
			{
				strcpy(sring_input,"0");
				flag_kbd_input=0;
			}
			flag_pass_updata=1;
			break;
		case KEY_DOT:	 //小数点
			if((strlen(sring_input)<8)&&(input_types<10))
			{
				c='.';
				if(!strchr(sring_input,c))	//如果字符串中不包含'.'
				{
				//	strcat(sring_input,&c);
					len=strlen(sring_input);
					sring_input[len]=c;
					sring_input[len+1]='\0';
				}
				flag_pass_updata=1;
			}
			break;
		case KEY_OK: 
			if(input_types>=10)
			{
				if(flag_kbd_input)
				{
		
					switch(key_code)
					{
						case CLR_RECORD:
							if((atoi(sring_input)==8765))
							{
								Record_Amount=0;
								New_Record=0;
								temp_16.Word=0;
								eeprom_buffer_write(temp_16.Byte,addrrec-4,2);
								eeprom_buffer_write(temp_16.Byte,addrrec-2,2);
								Flag_Record_Updata=1;
							}
							else if((atoi(sring_input)==5950))
							{
								uint8_t i;
								for(i=0;i<27;i++)
								{
									run_record.Byte[i]=0;
								}
								Flag_Set.adjust_run_record=1;
								flag_stage_save=1;
							}
							break;
						case DATA_P5:
							if(strlen(sring_input)>6)
								sring_input[6]='\0';
							strcpy(sell_data,sring_input);
							flag_para_adjust=1;
							break;
						case NUMBER_P5:
							strcpy(product_num,sring_input);
							flag_para_adjust=1;
							break;
						case ENTRE_P2:
							if(strlen(sring_input)==strlen(password1)&&(atoi(sring_input)==atoi(password1)))	//密码1
							{
//								menu_page=SET_SCR;
//								menu_fore=SET_SCR;
								menu_page=SET_SCR10;
								menu_fore=SET_SCR10;
							}
							else if(strlen(sring_input)==strlen(password2)&&(atoi(sring_input)==atoi(password2)))//密码2
							{
								menu_page=SET_SCR2;
								menu_fore=SET_SCR2;
							}
							else if(strlen(sring_input)==strlen(password3)&&(atoi(sring_input)==atoi(password3)))//密码3
							{
								menu_page=SET_SCR3;
								menu_fore=SET_SCR3;
							}
							else if(strlen(sring_input)==strlen(password4)&&(atoi(sring_input)==atoi(password4)))//密码3
							{
								menu_page=ROTOR_SCR1;
								menu_fore=ROTOR_SCR1;
							}
							else if((atoi(sring_input)==5950))//
							{
								menu_page=PAS_SCR;
								menu_fore=PAS_SCR;
							}
							else if((atoi(sring_input)==6))//
							{
								menu_page=SET_SCR4;
								menu_fore=SET_SCR4;
							}
							else if((atoi(sring_input)==5))
							{
								USB_UPDATA(0);
							}	
							else if((atoi(sring_input)==10))
							{
								flag_v_acent=!flag_v_acent;
							}
							break;
							case PASSW_P2:
							if((atoi(sring_input)==1))
							{
								menu_page=PAS_SCR;
								menu_fore=PAS_SCR;
							}
							else if((atoi(sring_input)==2))
							{
								USB_UPDATA(0);
							}
							break;
						case PASSWORD_P3:
							if(password_step==1)
							{
								if(strlen(sring_input)==strlen(password1)&&(atoi(sring_input)==atoi(password1)))	//密码1
								{
									input_types=14;
									menu_page=1;
										menu_fore=1;
									password_step=2;
									flag_kbd_input=0;
								}
								else
								{
									menu_page=3;
									menu_fore=3;
									password_step=0;
								}
							}
							else if(password_step==2)
							{
								if(strlen(sring_input)>4)
									sring_input[4]='\0';
								strcpy(password1,sring_input);
								flag_para_adjust=1;
								menu_page=3;
								menu_fore=3;
								password_step=0;
							}
							break;
						case PASSWORD_P4:
							if(password_step==1)
							{
								if(strlen(sring_input)==strlen(password2)&&(atoi(sring_input)==atoi(password2)))	//密码1
								{
									input_types=14;
									menu_page=1;
									menu_fore=1;
									password_step=2;
									flag_kbd_input=0;
								}
								else
								{
									menu_page=4;
									menu_fore=4;
									password_step=0;
								}
							}
							else if(password_step==2)
							{
								if(strlen(sring_input)>4)
								sring_input[4]='\0';
								strcpy(password2,sring_input);
								flag_para_adjust=1;
								menu_page=4;
								menu_fore=4;
								password_step=0;
							}
							break;
						case PASSWORD_P5:
							if(password_step==1)
							{
								if(strlen(sring_input)==strlen(password3)&&(atoi(sring_input)==atoi(password3)))	//密码1
								{
									input_types=14;
									menu_page=1;
									menu_fore=1;
									password_step=2;
									flag_kbd_input=0;
								}
								else
								{
									menu_page=5;
									menu_fore=5;
									password_step=0;
								}
							}
							else if(password_step==2)
							{
								if(strlen(sring_input)>4)
									sring_input[4]='\0';
								strcpy(password3,sring_input);
								flag_para_adjust=1;
								menu_page=5;
								menu_fore=5;
								password_step=0;
							}
							break;
						case PASSWORD_P8:
							if(password_step==1)
							{
								if(strlen(sring_input)==strlen(password4)&&(atoi(sring_input)==atoi(password4)))	//密码1
								{
									input_types=14;
									menu_page=1;
									menu_fore=1;
									password_step=2;
									flag_kbd_input=0;
								}
								else
								{
									menu_page=8;
									menu_fore=8;
									password_step=0;
								}
							}
							else if(password_step==2)
							{
								if(strlen(sring_input)>4)
									sring_input[4]='\0';
								strcpy(password4,sring_input);
								flag_para_adjust=1;
								menu_page=8;
								menu_fore=8;
								password_step=0;
							}
							break;
						default:
							break;
					}
					strcpy(sring_input,"0");
					flag_pass_updata=1;
					if(flag_para_adjust)
						flag_para_save=1;
					flag_para_adjust=0;
				}
				
			}
			else //if(input_types<10)
			{
			//	key_input_val=atof(sring_input);
				kbd_value=atof_mine(sring_input);

				strcpy(sring_input,"0");
				flag_pass_updata=1;

				if((kbd_value>=kbd_min_val)&&(kbd_value<=kbd_max_val)&&flag_kbd_input)
				{
					switch(menu_fore)
					{
						case NORMAL_STDBY_SCR://主界面			
							switch(key_code)
							{
								case KEY_ROT:   
									if(r_set_val!=kbd_value)
									{
										r_set_val=kbd_value;
										v_set_max=v_max[r_set_val];
										v_error_max=v_set_max+500;
										rcf_set_max=rcf_max[r_set_val];
										getk();
										if(pre_cool_v>v_set_max)
										{
											pre_cool_v=v_set_max;
										}
										v_set_val=v_set_max;
										rcf_set_val=rcf_set_max;
										Flag_Set.adjust_v_rcf=1;
										Flag_Set.adjust_rot=1;
										flag_para_adjust=1;
									}
									break;
								case KEY_SPEED:
									if(!flag_acent)
									{
										if(v_set_val!=kbd_value)
										{
											v_set_val=kbd_value;
											rcf_set_val=vtorcf(v_set_val,0);	//转化成RCF
											
											//serial_sent();
											flag_v_adjust=1;
											Flag_Set.adjust_v_rcf=1;
											flag_para_adjust=1;
										}
									}
									else
									{
										if(rcf_set_val!=kbd_value)
										{
											rcf_set_val=kbd_value;
											v_set_val=rcftov(rcf_set_val);	//转化成转速
											
											//serial_sent();
											flag_v_adjust=1;
											
											Flag_Set.adjust_v_rcf=1;
											flag_para_adjust=1;
										}
									}
									break;
								case KEY_TMIN:		   
								//	if(t_set_val!=kbd_value)
									{
										t_set_val=kbd_value;

										Flag_Set.adjust_min=1;
										flag_para_adjust=1;
										if((sec_set_val==0)&&(t_set_val==0))
										{
											sec_set_val=1;
											Flag_Set.adjust_sec=1;
										}
										
										if(flag_time_unit)
										{
											h_disp_val=t_set_val;
											t_disp_val=sec_set_val;
											sec_disp_val=59;
										}
										else 
										{
											h_disp_val=0;
											t_disp_val=t_set_val;
											sec_disp_val=sec_set_val;
										}
										
									}
									break;
								case KEY_TSEC:		   
								//	if(sec_set_val!=kbd_value)
									{
										sec_set_val=kbd_value;
										if((sec_set_val==0)&&(t_set_val==0))
										{
											sec_set_val=1;
										}
										Flag_Set.adjust_sec=1;
										flag_para_adjust=1;
										
										
										if(flag_time_unit)
										{
											h_disp_val=t_set_val;
											t_disp_val=sec_set_val;
											sec_disp_val=59;
										}
										else 
										{
											h_disp_val=0;
											t_disp_val=t_set_val;
											sec_disp_val=sec_set_val;
										}
										
									}
									break;
								case KEY_TEMP:
									if(temp_set_val!=kbd_value*10+400)
									{
										temp_set_val=kbd_value*10+400;
										temp_ctrl(1,temp_set_val,diff_high,diff_low,temp_measure);
										Flag_Set.adjust_temper=1;
										flag_para_adjust=1;
									}
									break;
								case KEY_ACC:
									if(acc_set_val!=kbd_value)
									{
										acc_set_val=kbd_value;
										Flag_Set.adjust_acc=1;
										flag_para_adjust=1;
									}
									break;
								case KEY_DEC:
									if(dec_set_val!=kbd_value)
									{
										dec_set_val=kbd_value;
										Flag_Set.adjust_dec=1;
										flag_para_adjust=1;
									}
									break;
								case KEY_PROG:
									if(pre_set_val!=kbd_value)
									{
										pre_set_val=kbd_value;
										flag_para_adjust=1;
										Flag_Set.adjust_pre=1;
										pre_para_get();
									}
									break;
								default:
									break;
							}
							
							if(flag_para_adjust)
							{
								flag_stage_save=1;
								if(pre_set_val!=100)
								{
									pre_set_val=100;
									Flag_Set.adjust_pre=1;
								}
							}
							flag_para_adjust=0;
							break;
						case NORMAL_RUN_SCR://运行界面
							switch(key_code)
							{
								case KEY_SPEED2:
									if(!flag_acent)
									{
										if(v_set_val!=kbd_value)
										{
											v_set_val=kbd_value;
											rcf_set_val=vtorcf(v_set_val,0);	//转化成RCF
											
												//serial_sent();
											flag_v_adjust=1;
											Flag_Set.adjust_v_rcf=1;
											flag_para_adjust=1;
										}
									}
									else
									{
										if(rcf_set_val!=kbd_value)
										{
											rcf_set_val=kbd_value;
											v_set_val=rcftov(rcf_set_val);	//转化成转速
											
											//serial_sent();
											flag_v_adjust=1;
											Flag_Set.adjust_v_rcf=1;
											flag_para_adjust=1;
										}
									}
									break;
								case KEY_TMIN2:		   
								//	if(t_set_val!=kbd_value)
									{
										t_set_val=kbd_value;
										Flag_Set.adjust_min=1;
										flag_para_adjust=1;
										if((sec_set_val==0)&&(t_set_val==0))
										{
											sec_set_val=1;
											Flag_Set.adjust_sec=1;
										}
										if(flag_time_unit)
										{
											h_disp_val=t_set_val;
											t_disp_val=sec_set_val;
											sec_disp_val=59;
										}
										else 
										{
											h_disp_val=0;
											t_disp_val=t_set_val;
											sec_disp_val=sec_set_val;
										}
									}
									break;
								case KEY_TSEC2:		   
								//	if(sec_set_val!=kbd_value)
									{
										sec_set_val=kbd_value;
										Flag_Set.adjust_sec=1;
										flag_para_adjust=1;
										if((sec_set_val==0)&&(t_set_val==0))
										{
											sec_set_val=1;
										}
										if(flag_time_unit)
										{
											h_disp_val=t_set_val;
											t_disp_val=sec_set_val;
											sec_disp_val=59;
										}
										else 
										{
											h_disp_val=0;
											t_disp_val=t_set_val;
											sec_disp_val=sec_set_val;
										}
										
									}
									break;
								case KEY_TEMP2:
									if(temp_set_val!=kbd_value*10+400)
									{
										temp_set_val=kbd_value*10+400;
										temp_ctrl(1,temp_set_val,diff_high,diff_low,temp_measure);
										Flag_Set.adjust_temper=1;
										flag_para_adjust=1;
									}
									break;
								case KEY_ACC2:
									if(acc_set_val!=kbd_value)
									{
										acc_set_val=kbd_value;
										Flag_Set.adjust_acc=1;
										flag_para_adjust=1;
										acc_time=(uint16_t)acc1_set_p8[r_set_val-1]+(9-acc_set_val)*(uint16_t)adc1_set_p8[r_set_val-1];
										if(comm_mode==3)//变频器
										{
											uart_bit.sent_acc=1; 
										}
										else
										{
											flag_send=1;
											if(comm_mode==1)
											{
												uart_tran.cmd=cmd_w_datas;
												uart_tran.reg_addr=P0001;
												uart_tran.data_amount=1;
												UART_Transition(uart_tran,&uart_dispatch);
											}
										}
									}
									break;
								case KEY_DEC2:
									if(dec_set_val!=kbd_value)
									{
										dec_set_val=kbd_value;
										Flag_Set.adjust_dec=1;
										flag_para_adjust=1;
										dec_time=(uint16_t)dec1_set_p8[r_set_val-1]+(9-dec_set_val)*(uint16_t)ddc1_set_p8[r_set_val-1];
										if(comm_mode==3)//变频器
										{
											uart_bit.sent_dec=1; 
										}
										else
										{
											flag_send=1;
											if(comm_mode==1)
											{
												uart_tran.cmd=cmd_w_datas;
												uart_tran.reg_addr=P0002;
												uart_tran.data_amount=1;
												UART_Transition(uart_tran,&uart_dispatch);
											}
										}
										if(run_state==2)//降速过程中
										{
											if(dec_set_val)
											{
												key_brk(0);
											}
											else
											{
												key_brk(1);
											}
										}
									}
									break;
								default:
									break;
							}
							
							if(flag_para_adjust)
							{
								flag_stage_save=1;
								if(pre_set_val!=100)
								{
									pre_set_val=100;
									Flag_Set.adjust_pre=1;
								}
							}
							flag_para_adjust=0;
							break;
						case PROG_EDIT_SCR:
							switch(key_code)
							{
								case TABLE_PROG1:
								case TABLE_PROG2:
								case TABLE_PROG3:
								case TABLE_PROG4:
								case TABLE_PROG5:
								case TABLE_PROG6:
								case TABLE_PROG7:
								case TABLE_PROG8:
								case TABLE_PROG9:
								case TABLE_PROG10:
									flag_para_corrent=1;
									if(set_stage%10==1)
									{
										if(!flag_rcf)
										{
											if((kbd_value==0)||(kbd_value>=300))
											{
												v_stage_val[key_code-TABLE_PROG1]=kbd_value;
												rcf_stage_val[key_code-TABLE_PROG1]=vtorcf(kbd_value,0);
												Flag_Set.adjust_v=1;
											}
											else
											{
												flag_para_corrent=0;
											}
										}
										else
										{
											if((kbd_value==0)||(kbd_value>=30))
											{
												rcf_stage_val[key_code-TABLE_PROG1]=kbd_value;
												v_stage_val[key_code-TABLE_PROG1]=rcftov(kbd_value);
												Flag_Set.adjust_v=1;
											}
											else
											{
												flag_para_corrent=0;
											}
										}
									}
									else if(set_stage%10==2)
									{
										temp_stage_val[key_code-TABLE_PROG1]=400+kbd_value*10;
										Flag_Set.adjust_temp=1;
									}
									else if(set_stage%10==3)
									{
										process_t_val[key_code-TABLE_PROG1]=kbd_value;
										Flag_Set.adjust_proct=1;
									}
									else if(set_stage%10==4)
									{
										process_s_val[key_code-TABLE_PROG1]=kbd_value;
										Flag_Set.adjust_procs=1;
									}
									else if(set_stage%10==5)
									{
										t_stage_val[key_code-TABLE_PROG1]=kbd_value;
										Flag_Set.adjust_tmin=1;
									}
									else// if(set_stage%10==6)
									{
										sec_stage_val[key_code-TABLE_PROG1]=kbd_value;
										Flag_Set.adjust_tsec=1;
									}
									
									
									if((set_stage>10)||(set_stage==3)||(set_stage==5))//连续设置
									{
										if(flag_para_corrent)
										{
											set_stage++;
											flag_text_updata=1;
											flag_pass_updata=1;
											if((!cool_sel)&&(set_stage%10==2))
											{
												set_stage++;
											}
											if(set_stage%10==2)//设定温度
												kbd_init(key_code,-20,40,1);
											else if(set_stage%10==3)//设定PROCESS分钟
												kbd_init(key_code,0,9,0);
											else if(set_stage%10==4)//设定PROCESS秒钟
												kbd_init(key_code,0,59,0);
											else if(set_stage%10==5)//设定时间分钟
												kbd_init(key_code,0,99,0);
											else if(set_stage%10==6)//设定时间秒钟
												kbd_init(key_code,0,59,0);
											
											if(set_stage%10 > 6)
											{
												if(set_stage>10)
												{
													flag_stage_date.Word |= 0x01<<(key_code-TABLE_PROG1);
													Flag_Set.adjust_en=1;
												}
												set_stage=0;
												flag_text_updata=0;
											}
										}
									}
									else 
									{
										set_stage=0;
									}
									break;
								case KEY_ROTOR:
									r_set_val=kbd_value;
									v_set_max=v_max[r_set_val];
									rcf_set_max=rcf_max[r_set_val];
									v_error_max=v_set_max+500;
									getk();
									Flag_Set.adjust_flag=1;
									//判断转速是否在可设定范围内
									for(i=0;i<10;i++)
									{
										if(v_stage_val[i]>v_set_max)
										{
											v_stage_val[i]=v_set_max;
											rcf_stage_val[i]=vtorcf(v_stage_val[i],0);
											Flag_Set.adjust_v=1;
										}
									}
									break;
								default:
									break;
							}
							break;
						case CURVE_SCR://运行界面
							switch(key_code)
							{
								case KEY_SPEED3:
									if(!flag_acent)
									{
										if(v_set_val!=kbd_value)
										{
											v_set_val=kbd_value;
											rcf_set_val=vtorcf(v_set_val,0);	//转化成RCF
											//serial_sent();
											flag_v_adjust=1;
											Flag_Set.adjust_v_rcf=1;
											flag_para_adjust=1;
										}
									}
									else
									{
										if(rcf_set_val!=kbd_value)
										{
											rcf_set_val=kbd_value;
											v_set_val=rcftov(rcf_set_val);	//转化成转速
											//serial_sent();
											flag_v_adjust=1;
											Flag_Set.adjust_v_rcf=1;
											flag_para_adjust=1;
										}
									}
									break;
								case KEY_TMIN3:		   
								//	if(t_set_val!=kbd_value)
									{
										t_set_val=kbd_value;
	
										Flag_Set.adjust_min=1;
										flag_para_adjust=1;
										if((sec_set_val==0)&&(t_set_val==0))
										{
											sec_set_val=1;
											Flag_Set.adjust_sec=1;
										}
										if(flag_time_unit)
										{
											h_disp_val=t_set_val;
											t_disp_val=sec_set_val;
											sec_disp_val=59;
										}
										else 
										{
											h_disp_val=0;
											t_disp_val=t_set_val;
											sec_disp_val=sec_set_val;
										}
									}
									break;
								case KEY_TSEC3:		   
								//	if(sec_set_val!=kbd_value)
									{
										sec_set_val=kbd_value;
										Flag_Set.adjust_sec=1;
										flag_para_adjust=1;
										if((sec_set_val==0)&&(t_set_val==0))
										{
											sec_set_val=1;
										}
										if(flag_time_unit)
										{
											h_disp_val=t_set_val;
											t_disp_val=sec_set_val;
											sec_disp_val=59;
										}
										else 
										{
											h_disp_val=0;
											t_disp_val=t_set_val;
											sec_disp_val=sec_set_val;
										}
									}
									break;
								case KEY_TEMP3:
									if(temp_set_val!=kbd_value*10+400)
									{
										temp_set_val=kbd_value*10+400;
										temp_ctrl(1,temp_set_val,diff_high,diff_low,temp_measure);
										Flag_Set.adjust_temper=1;
										flag_para_adjust=1;
									}
									break;
								case KEY_ACC3:
									if(acc_set_val!=kbd_value)
									{
										acc_set_val=kbd_value;
										Flag_Set.adjust_acc=1;
										flag_para_adjust=1;
										acc_time=(uint16_t)acc1_set_p8[r_set_val-1]+(9-acc_set_val)*(uint16_t)adc1_set_p8[r_set_val-1];
										if(comm_mode==3)//变频器
										{
											uart_bit.sent_acc=1; 
										}
										else
										{
											flag_send=1;
											if(comm_mode==1)
											{
												uart_tran.cmd=cmd_w_datas;
												uart_tran.reg_addr=P0001;
												uart_tran.data_amount=1;
												UART_Transition(uart_tran,&uart_dispatch);
											}
										}
									}
									break;
								case KEY_DEC3:
									if(dec_set_val!=kbd_value)
									{
										dec_set_val=kbd_value;
										Flag_Set.adjust_dec=1;
										flag_para_adjust=1;
										dec_time=(uint16_t)dec1_set_p8[r_set_val-1]+(9-dec_set_val)*(uint16_t)ddc1_set_p8[r_set_val-1];
										if(comm_mode==3)//变频器
										{
											uart_bit.sent_dec=1; 
										}
										else
										{
											flag_send=1;
											if(comm_mode==1)
											{
												uart_tran.cmd=cmd_w_datas;
												uart_tran.reg_addr=P0002;
												uart_tran.data_amount=1;
												UART_Transition(uart_tran,&uart_dispatch);
											}
										}
										if(run_state==2)//降速过程中
										{
											if(dec_set_val)
											{
												key_brk(0);
											}
											else
											{
												key_brk(1);
											}
										}
									}
									break;
								default:
									break;
							}
							
							if(flag_para_adjust)
							{
								flag_stage_save=1;
								flag_stage_save=1;
								if(pre_set_val!=100)
								{
									pre_set_val=100;
									Flag_Set.adjust_pre=1;
								}  
							}
							flag_para_adjust=0;
							break;
						case COOL_SET_SCR://主界面			
							switch(key_code)
							{
								case PID_P:
									if(temp_seve_Kp!=kbd_value)
									{
										temp_seve_Kp=kbd_value;
										flag_para_adjust=1;
									}
									break;
								case PID_I:
									if(temp_seve_Ki!=kbd_value)
									{
										temp_seve_Ki=kbd_value;
										flag_para_adjust=1;
									}
									break;
								case PID_N:
									if(temp_seve_N!=kbd_value)
									{
										temp_seve_N=kbd_value;
										flag_para_adjust=1;
									}
									break;
								case COOL_V_SET:
									if(pre_cool_v!=kbd_value)
									{
										pre_cool_v=kbd_value;
										flag_para_adjust=1;
									}
									break;
								case COOL_MIN_SET:		   
									if(pre_cool_t!=kbd_value)
									{
										pre_cool_t=kbd_value;
										flag_para_adjust=1;
									}
									break;
								case COOL_SEC_SET:		   
									if(pre_cool_sec!=kbd_value)
									{
										pre_cool_sec=kbd_value;
										flag_para_adjust=1;
									}
									break;
								case COOL_TEMP_SET:
									if(pre_cool_temp!=kbd_value*10+400)
									{
										pre_cool_temp=kbd_value*10+400;
										flag_para_adjust=1;
									}
									break;
								default:
									break;
							}
							
							if(flag_para_adjust)
								flag_para_save=1;
							flag_para_adjust=0;
							break;
						case RTC_SCR:
							switch(key_code)
							{
								case RTC_YEAR:
									time_init.year=kbd_value-2000;
									break;
								case RTC_MONTH:
									time_init.month=kbd_value;
									break;
								case RTC_DATE:
									time_init.day=kbd_value;
									break;
								case RTC_HOUR:
									time_init.hour=kbd_value;
									break;
								case RTC_MINUTE:
									time_init.minute=kbd_value;
									break;
								default:
									break;
							}
							break;
						case SET_SCR10:
						{
							switch(key_code)
							{
								case OPEN_TIME:
									if(open_time!=kbd_value)
									{
										open_time=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case START_DEG:
									if(start_angle!=kbd_value)
									{
										start_angle=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case STEP_DEG:
									if(angle_diff!=kbd_value)
									{
										angle_diff=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case BOOT_TIME:
									if(boot_time!=kbd_value)
									{
										boot_time=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case SCREEN_SAVER:
									if(screen_saver_time!=kbd_value)
									{
										screen_saver_time=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								default:
									break;
							}
						}
							break;
						case SET_SCR11:
						{
							switch(key_code)
							{
								case B_KSP_P3:
									if(ksp!=kbd_value)
									{
										ksp=kbd_value;
										flag_para_adjust=1;
									}
									break;
								case B_KSI_P3:
									if(ksi!=kbd_value)
									{
										ksi=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case START_PWM:
									if(star_pwm!=kbd_value)
									{
										star_pwm=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case KP:
									if(Kp_spd!=kbd_value)
									{
										Kp_spd=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case KI:
									if(Ki_spd!=kbd_value)
									{
										Ki_spd=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case FREQ_RATA:
									if(freq_rata!=kbd_value)
									{
										freq_rata=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case START_FREQ:
									if(star_freq!=kbd_value)
									{
										star_freq=kbd_value;
										flag_para_adjust=1;
									}
									break;
								case START_VOLT:
									if(star_volt!=kbd_value)
									{
										star_volt=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case BRK_PWM:
									if(brk_pwm!=kbd_value)
									{
										brk_pwm=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case BRK_TIME:
									if(brk_time!=kbd_value)
									{
										brk_time=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case GEAR_RATIO:
									kbd_value=kbd_value*1000;
									if(gear_ratio!=kbd_value)
									{
										gear_ratio=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case HELP_NUM:
									if(help_num!=kbd_value)
									{
										help_num=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case LH_TIME:
									if(lh_time!=kbd_value)
									{
										lh_time=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								default:
									break;
							}
						}
							break;
						case SET_SCR:
						{
							switch(key_code)
							{
								case LID_CHECK:
									if(erre3_check!=kbd_value)
									{
										erre3_check=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case LOCK_MODE:
									if(lock_mode!=kbd_value)
									{
										lock_mode=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case OPEN_TIME:
									if(open_time!=kbd_value)
									{
										open_time=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case BOOT_TIME:
									if(boot_time!=kbd_value)
									{
										boot_time=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								default:
									break;
							}
						}
						break;
						case SET_SCR2:
						{
							switch(key_code)
							{
								case SPEED_REF:
									if(speed_ref!=kbd_value)
									{
										speed_ref=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case KP:
									if(Kp_spd!=kbd_value)
									{
										Kp_spd=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case KI:
									if(Ki_spd!=kbd_value)
									{
										Ki_spd=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case B_KSP_P3:
									if(ksp!=kbd_value)
									{
										ksp=kbd_value;
										flag_para_adjust=1;
									}
									break;
								case B_KSI_P3:
									if(ksi!=kbd_value)
									{
										ksi=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								default:
									break;
							}
						}
						break;
					case SET_SCR4:
						{
							switch(key_code)
							{
								case FREEZR_TYPE:
									if(signal_polar!=kbd_value)
									{
										signal_polar=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case DISP_RATE:
									if(rate_disp!=kbd_value)
									{
										rate_disp=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case DIFF_HIGH:
									if(diff_high!=kbd_value)
									{
										diff_high=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case DIFF_LOW:
									if(diff_low!=kbd_value)
									{
										diff_low=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case HEAT_TIMES:
									if(heat_time!=kbd_value)
									{
										heat_time=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case TIMP_DEVI:
									if(temp_devi!=kbd_value+5)
									{
										temp_devi=kbd_value+5;
										flag_para_adjust=1;
									}
									break;
								case COOL_CTRL:
									if(cool_mode!=kbd_value)
									{
										cool_mode=kbd_value;
										temp_ctrl(1,temp_set_val,diff_high,diff_low,temp_measure);
										flag_para_adjust=1;
									}
									break;
								case PRO_DELAY:
									if(comp_pro_dalay!=kbd_value)
									{
										comp_pro_dalay=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case OPEN_DELAY:
									if(comp_open_dalay!=kbd_value)
									{
										comp_open_dalay=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case CLOSE_DELAY:
									if(comp_close_dalay!=kbd_value)
									{
										comp_close_dalay=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								case STANDBY_DELAY:
									if(comp_standby_dalay!=kbd_value)
									{
										comp_standby_dalay=kbd_value;
										flag_para_adjust=1;
									}	 
									break;
								default:
									break;
							}
						}
						break;
						case ROTOR_SCR1:
							switch(key_code)
							{
								case ROTOR_NUM_P8:
									if(rot_num_p8!=kbd_value)
									{
										rot_num_p8=kbd_value;					
										flag_para_adjust=1;
									}
									break;
								case SP1_P8:
								case SP2_P8:
								case SP3_P8:
								case SP4_P8:
									if(sp1_set_p8[key_code-SP1_P8]!=kbd_value)
									{
										sp1_set_p8[key_code-SP1_P8]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								case RCF1_P8:
								case RCF2_P8:
								case RCF3_P8:
							  case RCF4_P8:
									if(rcf1_set_p8[key_code-RCF1_P8]!=kbd_value)
									{
										rcf1_set_p8[key_code-RCF1_P8]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								case ACC1_P8:
								case ACC2_P8:
								case ACC3_P8:
							  case ACC4_P8:
									if(acc1_set_p8[key_code-ACC1_P8]!=kbd_value)
									{
										acc1_set_p8[key_code-ACC1_P8]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								case ADC1_P8:
								case ADC2_P8:
								case ADC3_P8:
							  case ADC4_P8:
									if(adc1_set_p8[key_code-ADC1_P8]!=kbd_value)
									{
										adc1_set_p8[key_code-ADC1_P8]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								case DEC1_P8:
								case DEC2_P8:
								case DEC3_P8:
							  case DEC4_P8:
									if(dec1_set_p8[key_code-DEC1_P8]!=kbd_value)
									{
										dec1_set_p8[key_code-DEC1_P8]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								case DDC1_P8:
								case DDC2_P8:
								case DDC3_P8:
							  case DDC4_P8:
									if(ddc1_set_p8[key_code-DDC1_P8]!=kbd_value)
									{
										ddc1_set_p8[key_code-DDC1_P8]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								case ID1_P8:
								case ID2_P8:
								case ID3_P8:
							  case ID4_P8:
									if(id1_set_p8[key_code-ID1_P8]!=kbd_value)
									{
										id1_set_p8[key_code-ID1_P8]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								default:
									break;
							}
							break;
						case ROTOR_SCR2:
							switch(key_code)
							{
								case SP5_P8:
								case SP6_P8:
								case SP7_P8:
								case SP8_P8:
								case SP9_P8:
									if(sp1_set_p8[key_code-SP1_P8+rot_Page*5]!=kbd_value)
									{
										sp1_set_p8[key_code-SP1_P8+rot_Page*5]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								case RCF5_P8:
								case RCF6_P8:
								case RCF7_P8:
							  case RCF8_P8:
								case RCF9_P8:
									if(rcf1_set_p8[key_code-RCF1_P8+rot_Page*5]!=kbd_value)
									{
										rcf1_set_p8[key_code-RCF1_P8+rot_Page*5]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								case ACC5_P8:
								case ACC6_P8:
								case ACC7_P8:
							  case ACC8_P8:
								case ACC9_P8:
									if(acc1_set_p8[key_code-ACC1_P8+rot_Page*5]!=kbd_value)
									{
										acc1_set_p8[key_code-ACC1_P8+rot_Page*5]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								case ADC5_P8:
								case ADC6_P8:
								case ADC7_P8:
							  case ADC8_P8:
								case ADC9_P8:
									if(adc1_set_p8[key_code-ADC1_P8+rot_Page*5]!=kbd_value)
									{
										adc1_set_p8[key_code-ADC1_P8+rot_Page*5]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								case DEC5_P8:
								case DEC6_P8:
								case DEC7_P8:
							  case DEC8_P8:
								case DEC9_P8:
									if(dec1_set_p8[key_code-DEC1_P8+rot_Page*5]!=kbd_value)
									{
										dec1_set_p8[key_code-DEC1_P8+rot_Page*5]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								case DDC5_P8:
								case DDC6_P8:
								case DDC7_P8:
							  case DDC8_P8:
								case DDC9_P8:
									if(ddc1_set_p8[key_code-DDC1_P8+rot_Page*5]!=kbd_value)
									{
										ddc1_set_p8[key_code-DDC1_P8+rot_Page*5]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								case ID5_P8:
								case ID6_P8:
								case ID7_P8:
							  case ID8_P8:
								case ID9_P8:
									if(id1_set_p8[key_code-ID1_P8+rot_Page*5]!=kbd_value)
									{
										id1_set_p8[key_code-ID1_P8+rot_Page*5]=kbd_value;					
										flag_para_adjust=2;
									}
									break;
								default:
									break;
							}
							break;
						case HIS_REC_SCR:
							switch(key_code)
							{
								case START_ITEM:
									start_item=kbd_value;
									textbtn[START_ITEM-TBT_ST_NUM].value=start_item;
									textbtn[START_ITEM-TBT_ST_NUM].updata=1;
									break;
								case END_ITEM:
									end_item=kbd_value;
									textbtn[END_ITEM-TBT_ST_NUM].value=end_item;
									textbtn[END_ITEM-TBT_ST_NUM].updata=1;
									break;
								default:
									break;
							}
							break;
						default:
							break;
					}
					if(flag_para_adjust==2)
						flag_rot_save=1;
					else if(flag_para_adjust)
						flag_para_save=1;
					flag_para_adjust=0;
				}
			}
			kbd_value=0;
			if(set_stage==0)
			{
				menu_page=menu_fore;
				flag_kbd_input=0;
				if(password_step!=2)
					key_code=0;
				flag_sub_page=1;
			}
			break;
		default:
			break;	
	}
}

void menu2_action(void)
{
	uint8_t i;
	int len;
	char c;
	switch(key_num)
	{
		case KBD_1:
		case KBD_2:
		case KBD_3:
		case KBD_4:
		case KBD_5:
		case KBD_6:
		case KBD_7:
		case KBD_8:
		case KBD_9:
		case KBD_0:
		case KBD_q:case KBD_w:case KBD_e:case KBD_r:case KBD_t:case KBD_y:case KBD_u:case KBD_i:case KBD_o:case KBD_p:case KBD_a:case KBD_s:case KBD_d:case KBD_f:case KBD_g:case KBD_h:case KBD_j:case KBD_k:case KBD_l:case KBD_z:case KBD_x:case KBD_c:case KBD_v:case KBD_b:case KBD_n:case KBD_m:
		case KBD_ADD:case KBD_SUB:case KBD_MUL:case KBD_DIV:case KBD_PAH:case KBD_DOT:
		if(strlen(sring2_input)<char_num)
			{
//				c=itoc2(key_num);
//				if(key_num==KBD_0)
//					c='0';
				c=keyboard[key_num-KBD_ST_NUM].str[0];
				len=strlen(sring2_input);
				sring2_input[len]=c;
				sring2_input[len+1]='\0';


				flag_pass_updata=1;
				flag_kbd_input=1;
			}
			break;
		case KBD_OCK:
			flag_minuscule=!flag_minuscule;
			keyboard[KBD_OCK-KBD_ST_NUM].value=flag_minuscule;
			for(i=KBD_q;i<=KBD_m;i++)
			{
					if(flag_minuscule)
						keyboard[i-KBD_ST_NUM].str=minusculeText[i-KBD_q];
					else
						keyboard[i-KBD_ST_NUM].str=majusculeText[i-KBD_q];
					keyboard[i-KBD_ST_NUM].updata=1;
			}
			break;
		case KBD_ESC:
			strcpy(sring2_input,"");
		
			menu_page=menu_fore;
			kbd_value=0;
			key_code=0;
			password_step=0;
			break;
		case KBD_SPACE:
			if((strlen(sring2_input)<char_num)&&(strlen(sring2_input)!=0))
			{
				c=' ';

				len=strlen(sring2_input);
				if(sring2_input[len-1]!=c)
				{
					sring2_input[len]=c;
					sring2_input[len+1]='\0';
					flag_pass_updata=1;
					flag_kbd_input=1;
				}
			}
			break;
		case KBD_CLR:	 //去掉最后一位
			len=strlen(sring2_input);
			if(len>1)
			{
				sring2_input[len-1]='\0';
			}
			else if(len==1)
			{
				strcpy(sring2_input,"");
				flag_kbd_input=0;
			}
			flag_pass_updata=1;
			break;

		case KBD_OK: 
			len=strlen(sring2_input);
//			if(len)
			{
				switch(key_code)
				{
					case ENTRE_P2:
						if(!strcmp(password1, sring2_input))
						{
								menu_page=SET_SCR10;
								menu_fore=SET_SCR10;
						}
						else if(!strcmp(password2, sring2_input))
						{
							USB_UPDATA(0);
						}
						else if(!strcmp(super_password, sring2_input))
						{
							ctrl_spk(0);
							reset_rot_param();
							reset_param();
							prog_para_reset();
							pre_para_reset();
							prog_set_val=0;
							get_param();
							menu_page=CALIBRATE_SCR;//重新校准
							menu_fore=CALIBRATE_SCR;
							Flag_Bit.CorrectTouch=1;
							Flag_Bit.CorrectKey=0;
							CorrectNum=0;
							NullTouchNum=0;
						}
						flag_seed=0;
						break;
					case PASSWORD1_P6:
						strcpy(password1,sring2_input);
						flag_para_adjust=1;
						break;
					case PASSWORD2_P6:
						strcpy(password2,sring2_input);
						flag_para_adjust=1;
						break;
					case NUMBER_P5:
						strcpy(product_num,sring2_input);
						flag_para_adjust=1;
						break;
					case MODE_NAME:
						strcpy(model_name,sring2_input);
						flag_para_adjust=1;
						break;
					case PROG_NAME:
						strcpy((char*)prog_name,sring2_input);
						Flag_Set.adjust_name=1;
						break;
					case RNAME1_P8:
					case RNAME2_P8:
					case RNAME3_P8:
					case RNAME4_P8:
					case RNAME5_P8:
					case RNAME6_P8:
					case RNAME7_P8:
					case RNAME8_P8:
					case RNAME9_P8:
						GUI_SetFont(&GUI_Font32_ASCII);
						while(!(GUI_GetStringDistX(sring2_input)<=215))
						{
							len--;
							sring2_input[len]='\0';
						}
						strcpy(rname1_P8[key_code-RNAME1_P8+rot_Page*5],sring2_input);
						flag_para_adjust=2;
						break;
					case RTYPE1_P8:
					case RTYPE2_P8:
					case RTYPE3_P8:
					case RTYPE4_P8:
					case RTYPE5_P8:
					case RTYPE6_P8:
					case RTYPE7_P8:
					case RTYPE8_P8:
					case RTYPE9_P8:
						GUI_SetFont(&GUI_Font32_ASCII);
						while(!(GUI_GetStringDistX(sring2_input)<=215))
						{
							len--;
							sring2_input[len]='\0';
						}
						strcpy(rtope1_P8[key_code-RTYPE1_P8+rot_Page*5],sring2_input);
						flag_para_adjust=2;
						break;
				}
				flag_pass_updata=1;
				if(flag_para_adjust==2)
					flag_rot_save=1;
				else
					flag_para_save=1;
				flag_para_adjust=0;
			}
			strcpy(sring2_input,"");
			kbd_value=0;
			menu_page=menu_fore;
			flag_kbd_input=0;
			if(password_step!=2)
				key_code=0;
			break;
		default:
			break;	
	}
}


void do_touch(void)
{
	static uint16_t Backlight_buff;
	static uint8_t debounce_act_cnt=0;
	uint16_t y_pos;
	unsigned int lay_buff;
	uint32_t password_buff;
	uint8_t i=0,j=0;
//	if(key_num==ENTRE_P2)
//	{
//		debounce_act_cnt++;
//		if(debounce_act_cnt>=40)
//		{
//			debounce_act_cnt=0;
//			kbd_init(key_num,0,9999,14);
//		}
//	}
//	else 
		if(key_num==PASSW_P2)
	{
		debounce_act_cnt++;
		if(debounce_act_cnt>=40)
		{
			debounce_act_cnt=0;
			kbd_init(key_num,0,9999,14);
		}
	}
	else if(key_num==BRIG)
	{
		if(disp_x>295)
			Backlight_buff=(disp_x-295)/6;
		else
			Backlight_buff=0;
		if(Backlight_buff>100)
			Backlight_buff=100;
		if(Backlight_val!=Backlight_buff)
		{
			Backlight_val=Backlight_buff;
			TFTLCD_Brightness(Backlight_val);
			textbtn[BRIG-TBT_ST_NUM].x1=250+Backlight_val*6;
			LT768_DMA_24bit_Block(1,0,280,157,636,40,636,pic_Slider_bar_Addr);//静音
			LT768_DMA_24bit_Block(1,0,280+Backlight_val*6,161,33,32,33,pic_Slider_Addr);//静音
		}
	}
	if(!flag_btn_press)
	{
		switch(menu_page)
		{
			case KBD_SCR:
				menu1_action();
				break;
			case FULL_KBD_SCR:
				menu2_action();
				break;
			case SYS_SET_SCR:
				switch(key_num)
				{
					case PRE_COOL_SET:
						menu_page=COOL_SET_SCR;
						break;
					case SYS_TIME_SET:
						time_init=sysTime;
						menu_pre=menu_page;
						menu_page=RTC_SCR;
						break;
					case RECORD:
						menu_page=RUN_REC_SCR;
						break;
					case BRIG:
						flag_para_adjust=1;
						break;
					case VOICE_SET:
						spk_enable=!spk_enable;
						keyboard[VOICE_SET-KBD_ST_NUM].value=spk_enable;
						keyboard[VOICE_SET-KBD_ST_NUM].updata=1;
						flag_para_adjust=1;

						break;
					case TIME_MODE:
							start_time=!start_time;
							keyboard[TIME_MODE-KBD_ST_NUM].value=start_time;
							keyboard[TIME_MODE-KBD_ST_NUM].updata=1;
							flag_para_adjust=1;
						break;
					case AUTO_OPEN:
							auto_open=!auto_open;
							keyboard[AUTO_OPEN-KBD_ST_NUM].value=auto_open;
							keyboard[AUTO_OPEN-KBD_ST_NUM].updata=1;
							flag_para_adjust=1;
						break;
					case ENGLISH:
						flag_language=!flag_language;
						flag_pass_updata=1;
						keyboard[ENGLISH-KBD_ST_NUM].value=flag_language;
						keyboard[TIME_MODE-KBD_ST_NUM].updata=1;
						keyboard[AUTO_OPEN-KBD_ST_NUM].updata=1;
						textbtn[ENTRE_P2-TBT_ST_NUM].updata=1;
						textbtn[PRE_COOL_SET-TBT_ST_NUM].updata=1;
						textbtn[SYS_TIME_SET-TBT_ST_NUM].updata=1;
						textbtn[RECORD-TBT_ST_NUM].updata=1;
						flag_dispint=0xff;
						flag_para_adjust=1;
						if(flag_language)
						{
							textbtn[KEY_HELP-TBT_ST_NUM].str="Help";//帮助
							textbtn[KEY_HELP-TBT_ST_NUM].char_size=1;
						}
						else
						{
							textbtn[KEY_HELP-TBT_ST_NUM].str="\xE5\xB8\xAE\xE5\x8A\xA9";
							textbtn[KEY_HELP-TBT_ST_NUM].char_size=7;
						}
						textbtn[KEY_HELP-TBT_ST_NUM].updata=1;
						break;
					case ENTRE_P2:
						
//						kbd_init(key_num,0,9999,14);
						kbd2_init(key_num,20);
						flag_seed=1;//显示密码种子
						seed_code=mscounter;
						seed_code=(seed_code*100+OS_TimeMS)%1000000;
						Seed_B5=seed_code/100000;
						Seed_B4=(seed_code/10000)%10;
						Seed_B3=(seed_code/1000)%10;
						Seed_B2=(seed_code/100)%10;
						Seed_B1=(seed_code/10)%10;
						Seed_B0=seed_code%10;
							
						Seed_Y5=(((Seed_B5+1)*(Seed_B0+9)+(Seed_B4+8)+(Seed_B3+7)+(Seed_B2+6)+(Seed_B1+5))*9+1)%10;
						Seed_Y4=(((Seed_B4+2)*(Seed_B1+8)+(Seed_B3+3)+(Seed_B2+4)+(Seed_B0+5)+(Seed_B5+6))*8+2)%10;
						Seed_Y3=(((Seed_B3+3)*(Seed_B2+7)+(Seed_B1+6)+(Seed_B0+5)+(Seed_B5+4)+(Seed_B4+3))*7+3)%10;
						Seed_Y2=(((Seed_B5+4)*(Seed_B2+6)+(Seed_B4+5)+(Seed_B3+6)+(Seed_B1+7)+(Seed_B0+8))*6+1)%10;
						Seed_Y1=(((Seed_B4+5)*(Seed_B1+5)+(Seed_B3+4)+(Seed_B2+3)+(Seed_B0+2)+(Seed_B5+1))*5+2)%10;
						Seed_Y0=(((Seed_B3+6)*(Seed_B0+7)+(Seed_B2+8)+(Seed_B1+9)+(Seed_B5+1)+(Seed_B4+2))*4+3)%10;
							
						password_buff=Seed_Y5*100000+Seed_Y4*10000+Seed_Y3*1000+Seed_Y2*100+Seed_Y1*10+Seed_Y0;
						sprintf(super_password, "%06d", password_buff);
						break;
					case KEY_HELP:
						menu_page=HELP_SCR1;
						break;
					default:
						break;
				}
				if(flag_para_adjust)
					flag_para_save=1;
				flag_para_adjust=0;
				break;
			case RTC_SCR:
				switch(key_num)
				{
					case RTC_YEAR:
						kbd_init(key_num,2019,2099,0);
						break;
					case RTC_MONTH:
						kbd_init(key_num,1,12,0);
						break;
					case RTC_DATE:
						kbd_init(key_num,1,get_max_data(time_init.year,time_init.month),0);
						break;
					case RTC_HOUR:
						kbd_init(key_num,0,23,0);
						break;
					case RTC_MINUTE:
						kbd_init(key_num,0,59,0);
						break;
					case RTC_ENT:
						time_init.sec=0;
						time_init.week=CaculateWeekDay(time_init.year,time_init.month,time_init.day);
						RTC_WriteDate(&time_init);
						RTC_ReadDate(&sysTime);
						menu_page=SYS_SET_SCR;
						textbtn[LAB_RTC1-TBT_ST_NUM].updata=1;
						textbtn[LAB_RTC2-TBT_ST_NUM].updata=1;
						textbtn[LAB_RTC2-TBT_ST_NUM].str=Week_Disp[sysTime.week];
						break;
					default:
						break;
				}
				break;
			case ROT_SEL_SCR:
				switch(key_num)
				{
					case BACK_ROT:
						if(!flag_run_mode)
						{
							menu_page=NORMAL_STDBY_SCR;
						}
						else
						{
							menu_page=PROG_EDIT_SCR;
							flag_sub_page=0;
						}
						if(r_set_val!=r_sel_val)
						{
							r_set_val=r_sel_val;
							v_set_max=v_max[r_set_val];
							v_error_max=v_set_max+500;
							rcf_set_max=rcf_max[r_set_val];
							getk();
							v_set_val=v_set_max;
							rcf_set_val=rcf_set_max;
							if(!flag_run_mode)
							{
								Flag_Set.adjust_v_rcf=1;
								Flag_Set.adjust_rot=1;
								flag_stage_save=1;
								if(pre_cool_v>v_set_max)
								{
									pre_cool_v=v_set_max;
								}
								if(pre_set_val!=100)
								{
									pre_set_val=100;
									Flag_Set.adjust_pre=1;
								}
							}
							else
							{
								//判断转速是否在可设定范围内
								for(i=0;i<10;i++)
								{
									if(v_stage_val[i]>v_set_max||rcf_stage_val[i]>rcf_set_max)
									{
										v_stage_val[i]=v_set_max;
										rcf_stage_val[i]=rcf_set_max;
										Flag_Set.adjust_v=1;
									}
									else
									{
										if(flag_rcf)
											v_stage_val[i]=rcftov(rcf_stage_val[i]);
										else
											rcf_stage_val[i]=vtorcf(v_stage_val[i],0);
									}
								}
								Flag_Set.adjust_flag=1;
							}
						}
						break;
					case ROT_NEXT:
						if(rot_Page<((r_max-1)/10))
						{
							rot_Page++;
							for(i=0;i<10;i++)
							{
								textbtn[ROT_SEL1-TBT_ST_NUM+i].updata=1;
								if(i+1+rot_Page*10==r_sel_val)
								{
									textbtn[ROT_SEL1-TBT_ST_NUM+i].value=1;
								}
								else
								{
									textbtn[ROT_SEL1-TBT_ST_NUM+i].value=0;
								}
							}
						}
						break;
					case ROT_BACK:
						if(rot_Page)
						{
							rot_Page--;
							for(i=0;i<10;i++)
							{
								textbtn[ROT_SEL1-TBT_ST_NUM+i].updata=1;
								if(i+1+rot_Page*10==r_sel_val)
								{
									textbtn[ROT_SEL1-TBT_ST_NUM+i].value=1;
								}
								else
								{
									textbtn[ROT_SEL1-TBT_ST_NUM+i].value=0;
								}
							}
						}
						break;
					case ROT_SEL1:
					case ROT_SEL2:
					case ROT_SEL3:
					case ROT_SEL4:
					case ROT_SEL5:
					case ROT_SEL6:
					case ROT_SEL7:
					case ROT_SEL8:
					case ROT_SEL9:
					case ROT_SEL10:
						if((textbtn[key_num-TBT_ST_NUM].value!=1)&&((key_num-ROT_SEL1+1+rot_Page*10)<=r_max))
						{
							for(i=0;i<10;i++)
							{
								if(textbtn[ROT_SEL1-TBT_ST_NUM+i].value==1)
								{
									textbtn[ROT_SEL1-TBT_ST_NUM+i].value=0;
									textbtn[ROT_SEL1-TBT_ST_NUM+i].updata=1;
								}
							}
							textbtn[key_num-TBT_ST_NUM].value=1;
							textbtn[key_num-TBT_ST_NUM].updata=1;
							r_sel_val=key_num-ROT_SEL1+1+rot_Page*10;
						}
						break;
					default:
						break;
				}
				break;	
			case PRE_SEL_SCR:
				switch(key_num)
				{
					case PRE_REPLACE:
						menu_page=NORMAL_STDBY_SCR;
						if(pre_set_val!=pre_sel_val)
						{
							pre_set_val=pre_sel_val;
							Flag_Set.adjust_pre=1;
							Flag_Set.adjust_rot=1;
							Flag_Set.adjust_acent=1;
							Flag_Set.adjust_v_rcf=1;
							Flag_Set.adjust_min=1;
							Flag_Set.adjust_sec=1;
							Flag_Set.adjust_acc=1;
							Flag_Set.adjust_dec=1;
							Flag_Set.adjust_temper=1;
							pre_para_set();
						}
						break;
					case PRE_USE:
						menu_page=NORMAL_STDBY_SCR;
						if(pre_set_val!=pre_sel_val)
						{
							pre_set_val=pre_sel_val;
							pre_para_get();
							Flag_Set.adjust_pre=1;
							pre_para_set();
						}
						break;
					case BACK_ROT:
						menu_page=NORMAL_STDBY_SCR;
						break;
					case ROT_NEXT:
						if(rot_Page<((100-1)/9))
						{
							rot_Page++;
							pre_buff_get(rot_Page*9+1);
							for(i=0;i<9;i++)
							{
								textbtn[ROT_SEL1-TBT_ST_NUM+i].updata=1;
								if(i+1+rot_Page*9==pre_sel_val)
								{
									textbtn[ROT_SEL1-TBT_ST_NUM+i].value=1;
								}
								else
								{
									textbtn[ROT_SEL1-TBT_ST_NUM+i].value=0;
								}
							}
						}
						break;
					case ROT_BACK:
						if(rot_Page)
						{
							rot_Page--;
							pre_buff_get(rot_Page*9+1);
							for(i=0;i<10;i++)
							{
								textbtn[ROT_SEL1-TBT_ST_NUM+i].updata=1;
								if(i+1+rot_Page*9==pre_sel_val)
								{
									textbtn[ROT_SEL1-TBT_ST_NUM+i].value=1;
								}
								else
								{
									textbtn[ROT_SEL1-TBT_ST_NUM+i].value=0;
								}
							}
						}
						break;
					case ROT_SEL1:
					case ROT_SEL2:
					case ROT_SEL3:
					case ROT_SEL4:
					case ROT_SEL5:
					case ROT_SEL6:
					case ROT_SEL7:
					case ROT_SEL8:
					case ROT_SEL9:
					case ROT_SEL10:
						if((textbtn[key_num-TBT_ST_NUM].value!=1)&&((key_num-ROT_SEL1+1+rot_Page*9)<=100))
						{
							for(i=0;i<10;i++)
							{
								if(textbtn[ROT_SEL1-TBT_ST_NUM+i].value==1)
								{
									textbtn[ROT_SEL1-TBT_ST_NUM+i].value=0;
									textbtn[ROT_SEL1-TBT_ST_NUM+i].updata=1;
								}
							}
							textbtn[key_num-TBT_ST_NUM].value=1;
							textbtn[key_num-TBT_ST_NUM].updata=1;
							pre_sel_val=key_num-ROT_SEL1+1+rot_Page*9;
						}
						break;
					default:
						break;
				}
				break;	
			case NORMAL_STDBY_SCR:
				switch(key_num)
				{
					case KEY_SET:
						menu_page=SYS_SET_SCR;
						break;
					case NORMAL_PROG:
//						kbd2_init(key_num,6);
//						menu_page=CURVE_SCR;
						menu_page=PROG_STDBY_SCR;
						flag_run_mode=1;
						prog_para_get(prog_set_val);
						break;
					case KEY_ROT:
//						kbd_init(key_num,1,r_max,0);
						menu_page=ROT_SEL_SCR;
						r_sel_val=r_set_val;
						rot_Page=0;
						break;
					case KEY_SPEED:
						if(!flag_acent)
						{
							kbd_init(key_num,300,v_set_max,0);
						}
						else
						{
							kbd_init(key_num,30,rcf_set_max,0);
						}
						break;
					case NORMAL_RCF:
						flag_acent=!flag_acent;
						flag_rcf_up=1;
						flag_para_adjust=1;
						break;
					case RCF_V:
						if(flag_acent)
						{
							flag_acent=0;
							flag_rcf_up=1;
							keyboard[RCF_V-KBD_ST_NUM].value=flag_acent;
							keyboard[V_RCF-KBD_ST_NUM].value=!flag_acent;
							keyboard[RCF_V-KBD_ST_NUM].enable=flag_acent;
							keyboard[V_RCF-KBD_ST_NUM].enable=!flag_acent;
							keyboard[RCF_V-KBD_ST_NUM].updata=1;
							keyboard[V_RCF-KBD_ST_NUM].updata=1;
							Flag_Set.adjust_acent=1;
							flag_stage_save=1;
						}
						break;
					case V_RCF:
						if(!flag_acent)
						{
							flag_acent=1;
							keyboard[RCF_V-KBD_ST_NUM].value=flag_acent;
							keyboard[V_RCF-KBD_ST_NUM].value=!flag_acent;
							keyboard[RCF_V-KBD_ST_NUM].enable=flag_acent;
							keyboard[V_RCF-KBD_ST_NUM].enable=!flag_acent;
							keyboard[RCF_V-KBD_ST_NUM].updata=1;
							keyboard[V_RCF-KBD_ST_NUM].updata=1;
							flag_rcf_up=1;
							Flag_Set.adjust_acent=1;
							flag_stage_save=1;
						}
						break;
					case KEY_TMIN:
						kbd_init(key_num,0,99,0);
						break;
					case KEY_TSEC:
						kbd_init(key_num,0,59,0);
						break;
					case KEY_PROG:
//						kbd_init(key_num,1,100,0);
						menu_page=PRE_SEL_SCR;
						pre_sel_val=pre_set_val;
						rot_Page=0;
						pre_buff_get(rot_Page*9+1);
						break;
					case KEY_ACC:
						kbd_init(key_num,1,9,0);
						break;
					case KEY_TEMP:
						kbd_init(key_num,-20,40,1);
						break;
					case KEY_DEC:
						kbd_init(key_num,0,9,0);
						break;
					case NORMAL_SHORT:
						if((!run_state)&&(flag_error_val==0)&&(!key_code)&&(menu_page==NORMAL_STDBY_SCR)&&(!flag_start)&&(!flag_send))
						{
							flag_short=1;
							start();
							h_disp_val=0;
							t_disp_val=0;
							sec_disp_val=0;
							if(!flag_error_val)
								menu_page=NORMAL_SHORT_SCR;
							else
								flag_short=0;
						}
						break;
					case NORMAL_START:
						if((!run_state)&&(flag_error_val==0)&&(!key_code)&&(menu_page==NORMAL_STDBY_SCR)&&(!flag_start)&&(!flag_send))
						{
							start();
							if(!flag_error_val)
								menu_page=NORMAL_RUN_SCR;
						}
						break;
					case NORMAL_OPEN:
						if((!run_state)&&(v_measure<100))
						{
							if(!flag_open_door)
							{
								flag_open_door=1;
								Open_Door_Cnt=0;
								if(lock_mode<2)
								{
									ctrl_door(0);	  //开门
								}
								else
								{
									ctrl_error_door(0); 
								}
								run_record.Data.open_num++;
								Flag_Set.adjust_run_record=1;
								flag_stage_save=1;
							}
						}
						break;
					case NORMAL_COOL:
						if((!run_state)&&(v_measure<100)&&(!flag_error_val))
						{
							menu_page=PRE_COOL_SCR;
						}
						break;
					default:
						break;
				}
				if(flag_para_adjust)
					flag_para_save=1;
				flag_para_adjust=0;
				break;
			case NORMAL_RUN_SCR:
				switch(key_num)
				{
					case KEY_ACC2:
						kbd_init(key_num,1,9,0);
						break;
					case KEY_DEC2:
						kbd_init(key_num,0,9,0);
						break;
					case NORMAL_STOP:
						if(flag_error_val)
						{
							flag_error_val=0;
							spk_num=0;
							ctrl_spk(0);
						}
						else if(spk_num)
						{
							spk_num=0;
							ctrl_spk(0);
						}
						else
						{
							if(run_state==0)
							{
								menu_page=NORMAL_STDBY_SCR;
							}
							stop();
						}
						break;
					case KEY_SPEED2:
						if(!flag_acent)
						{
							kbd_init(key_num,300,v_set_max,0);
						}
						else
						{
							kbd_init(key_num,30,rcf_set_max,0);
						}
						break;
					case KEY_TEMP2:
						kbd_init(key_num,-20,40,1);
						break;
					case KEY_TMIN2:
						kbd_init(key_num,0,99,0);
						break;
					case KEY_TSEC2:
						kbd_init(key_num,0,59,0);
						break;
					case RUN_CURVE:
						menu_page=CURVE_SCR;
						break;
					default:
						break;
				}
				if(flag_para_adjust)
					flag_para_save=1;
				flag_para_adjust=0;
				break;
			case NORMAL_SHORT_SCR:
				switch(key_num)
				{
					case NORMAL_STOP:
						if(flag_error_val)
						{
							flag_error_val=0;
							spk_num=0;
							ctrl_spk(0);
						}
						else if(spk_num)
						{
							spk_num=0;
							ctrl_spk(0);
						}
						else
						{
							if(run_state==0)
							{
								menu_page=NORMAL_STDBY_SCR;
							}
							stop();
						}
						break;
					default:
						break;
				}
				if(flag_para_adjust)
					flag_para_save=1;
				flag_para_adjust=0;
				break;
		 case PROG_STDBY_SCR:
				switch(key_num)
				{
					case PROG_EDIT:
						menu_page=PROG_EDIT_SCR;
						prog_edit_val=prog_set_val;
						break;
					case SPEED_SEL:
						keyboard[key_num-KBD_ST_NUM].value = 1;
						keyboard[RCF_SEL-KBD_ST_NUM].value = 0;
						keyboard[RCF_SEL-KBD_ST_NUM].updata=1;
						flag_rcf=0;
						flag_rcf_up=1;
						for(i=0;i<10;i++)
						{
							table_btn[TABLE_PROG1-TABLE_ST_NUM+i].updata=1;
						}
						Flag_Set.adjust_flag=1;
						Flag_Set.adjust_v=1;
						flag_stage_save=1;
						break;
					case RCF_SEL:
						keyboard[key_num-KBD_ST_NUM].value = 1;
						keyboard[SPEED_SEL-KBD_ST_NUM].value = 0;
						keyboard[SPEED_SEL-KBD_ST_NUM].updata=1;
						flag_rcf=1;
						flag_rcf_up=1;
						for(i=0;i<10;i++)
						{
							table_btn[TABLE_PROG1-TABLE_ST_NUM+i].updata=1;
						}
						Flag_Set.adjust_flag=1;
						Flag_Set.adjust_v=1;
						flag_stage_save=1;
						break;
					case BTN_PROG_SEL:
						menu_pre=menu_page;
						menu_page=PROG_SEL_SCR;
						break;
					case KEY_START:
						if((!run_state)&&(v_measure<100)&&(!flag_error_val))
						{
							start2();
							//menu_page=PROG_RUN_SCR;
						}
						break;
					case KEY_OPEN:
						if((!run_state)&&(v_measure<100))
						{
							if(!flag_open_door)
							{
								flag_open_door=1;
								Open_Door_Cnt=0;
								if(lock_mode<2)
								{
									ctrl_door(0);	  //开门
								}
								else
								{
									ctrl_error_door(0); 
								}
								run_record.Data.open_num++;
								Flag_Set.adjust_run_record=1;
								flag_stage_save=1;
							}
						}
						break;
					case KEY_NORMAL:
						menu_page=NORMAL_STDBY_SCR;
						flag_run_mode=0;
						pre_para_get();
						flag_dispint=0xff;
						break;
					case PRE_IMPORT:
						USB_UPDATA(3);
						break;
					case PRE_EXPORT:
						USB_UPDATA(4);
						break;
					default:
						break;
				}
				break;
			case PROG_EDIT_SCR:
				switch(key_num)
				{
					case PROG_V:
						flag_rcf=0;
						flag_rcf_up=1;
						keyboard[PROG_V-KBD_ST_NUM].value=flag_rcf;
						keyboard[PROG_RCF-KBD_ST_NUM].value=!flag_rcf;
						keyboard[PROG_V-KBD_ST_NUM].enable=0;
						keyboard[PROG_RCF-KBD_ST_NUM].enable=1;
						keyboard[PROG_V-KBD_ST_NUM].updata=1;
						keyboard[PROG_RCF-KBD_ST_NUM].updata=1;
						for(i=0;i<10;i++)
						{
							table_btn[TABLE_PROG1-TABLE_ST_NUM+i].updata=1;
						}
						Flag_Set.adjust_flag=1;
						Flag_Set.adjust_v=1;
						break;
					case PROG_RCF:
						flag_rcf=1;
						flag_rcf_up=1;
						keyboard[PROG_V-KBD_ST_NUM].value=flag_rcf;
						keyboard[PROG_RCF-KBD_ST_NUM].value=!flag_rcf;
						keyboard[PROG_V-KBD_ST_NUM].enable=1;
						keyboard[PROG_RCF-KBD_ST_NUM].enable=0;
						keyboard[PROG_V-KBD_ST_NUM].updata=1;
						keyboard[PROG_RCF-KBD_ST_NUM].updata=1;
						for(i=0;i<10;i++)
						{
							table_btn[TABLE_PROG1-TABLE_ST_NUM+i].updata=1;
						}
						Flag_Set.adjust_flag=1;
						Flag_Set.adjust_v=1;
						break;
					case BTN_PROG_SEL:
						menu_pre=menu_page;
						menu_page=PROG_SEL_SCR;
						break;
					case PROG_NAME:
						kbd2_init(key_num,8);
						break;
					case KEY_ROTOR:
//						kbd_init(key_num,1,r_max,0);
						menu_page=ROT_SEL_SCR;
						r_sel_val=r_set_val;
						rot_Page=0;
						break;
					case PROG_DEL:
						if(prog_amount>1)
							menu_page=PROG_DELETE_SCR;
						else
						{
							menu_pre=menu_page;
							menu_page=REMINDER_SCR;//提示界面
							remind_val=1;//只有一个程序，不能删除
						}
						break;
					case EDIT_EXIT:
						Flag_Set.adjust_enable=0;
						Flag_Set.adjust_prog=0;
						Flag_Set.adjust_flag=0;
						Flag_Set.adjust_name=0;
						Flag_Set.adjust_v=0;
						Flag_Set.adjust_temp=0;
						Flag_Set.adjust_proct=0;
						Flag_Set.adjust_procs=0;
						Flag_Set.adjust_tmin=0;
						Flag_Set.adjust_tsec=0;
						Flag_Set.adjust_en=0;
					
						i=(prog_set_val-1)/32;
						j=(prog_set_val-1)%32;
						if(!(prog_enable[i] & (0x00000001<<j)))//无有效数据
						{
							uint8_t m,n;
							//当前设定的程序已删除，需另外找个程序，程序从当前程序号往前找，若没找到可用程序再从当前程序号往后找
							prog_temp_val=0;
							
							if(j)
							{
								for(n=j;n;n--)
								{
									if(prog_enable[i] & (0x00000001<<(n-1)))
									{
										prog_temp_val=i*32+n;
										break;
									}
								}
							}
							if(prog_temp_val==0)
							{
								if(i)
								{
									for(m=i;m;m--)
									{
										for(n=32;n;n--)
										{
											if(prog_enable[m-1] & (0x00000001<<(n-1)))
											{
												prog_temp_val=(m-1)*32+n;
												break;
											}
										}
										if(prog_temp_val)
											break;
									}
								}
							}
							if(prog_temp_val==0)
							{
								if(j<31)
								{
									for(n=j+1;n<32;n++)
									{
										if(prog_enable[i] & (0x00000001<<n))
										{
											prog_temp_val=i*32+n+1;
											break;
										}
									}
								}
								if(prog_temp_val==0)
								{
									if(i<3)
									{
										for(m=i+1;m<4;m++)
										{
											for(n=0;n<32;n++)
											{
												if(prog_enable[m] & (0x00000001<<n))
												{
													prog_temp_val=m*32+n+1;
													break;
												}
											}
											if(prog_temp_val)
												break;
										}
									}
								}
							}
							if(prog_temp_val)
							{
								prog_set_val=prog_temp_val;
								prog_para_get(prog_set_val);
								Flag_Set.adjust_prog=1;
								Flag_Set.adjust_en=1;
								flag_stage_save=1;
							}
						}//有有效数据
						else
						{
							prog_para_get(prog_set_val);
						}
						menu_page=PROG_STDBY_SCR;
						break;
					case PROG_SAVE:
						if(strlen(prog_name)==0)//程序名称未设置
						{
							menu_pre=menu_page;
							menu_page=REMINDER_SCR;
							remind_val=2;//未设置程序名称，不能保存
						}
						else if(r_set_val==0)//转子号未设置
						{
							menu_pre=menu_page;
							menu_page=REMINDER_SCR;
							remind_val=3;//未设置转子，不能保存
						}
						else if(flag_stage_date.Word==0)//没有有效数据
						{
							menu_pre=menu_page;
							menu_page=REMINDER_SCR;
							remind_val=4;//没有有效程序段，不能保存
						}
						else
						{
							if(prog_set_val!=prog_edit_val)
							{
								prog_set_val=prog_edit_val;
								Flag_Set.adjust_prog=1;
							}
							i=(prog_set_val-1)/32;
							if(!(prog_enable[i] & (0x00000001<<((prog_set_val-1)%32))))//无有效数据
							{
								prog_amount++;
								prog_enable[i] |= 0x00000001<<(prog_set_val-1)%32;
								Flag_Set.adjust_enable=1;
							}
							flag_stage_save=1;
							menu_page=PROG_STDBY_SCR;
						}
						break;
					case TABLE_PROG1:
					case TABLE_PROG2:
					case TABLE_PROG3:
					case TABLE_PROG4:
					case TABLE_PROG5:
					case TABLE_PROG6:
					case TABLE_PROG7:
					case TABLE_PROG8:
					case TABLE_PROG9:
					case TABLE_PROG10:
						if(flag_stage_date.Word & (0x01 << (key_num-TABLE_PROG1)))//有有效数据时只设定一个参数
						{
							if(table_val==3)
								set_stage=5;
							else
								set_stage=table_val+1;
								
							if(set_stage==1)
							{
								if(!flag_rcf)
									kbd_init(key_num,0,v_set_max,0);
								else 
									kbd_init(key_num,0,rcf_set_max,0);
							}
							else if(set_stage==2&&cool_sel)
								kbd_init(key_num,-20,40,1);
							else if(set_stage==3)
								kbd_init(key_num,0,9,0);
							else if(set_stage==5)
								kbd_init(key_num,0,99,0);
						}
						else//无有效数据时一次设定4个参数
						{
							if(r_set_val!=0)
							{
								if(!flag_rcf)
									kbd_init(key_num,0,v_set_max,0);
								else 
									kbd_init(key_num,0,rcf_set_max,0);
								set_stage=11;
							}
						}
						break;
					default:
						break;
				}
				break;
			case PROG_SEL_SCR:
				switch(key_num)
				{
					case BTN_PROG_SEL:
						menu_page=menu_pre;
						Canvas_image_width(LCD_XSIZE_TFT);
						Disable_PIP1();
						flag_sub_page=1;
						break;
					case PROG_ADD:
						if(prog_amount<100)
						{
							prog_edit_val=0;
							
							for(j=0;j<4;j++)
							{
								for(i=0;i<32;i++)
								{
									if(!(prog_enable[j] & (0x00000001<<i)))
									{
										prog_edit_val=j*32+i+1;
										break;
									}
								}
								if(prog_edit_val!=0)
									break;
							}
							
							/*
							for(i=0;i<32;i++)
							{
								if(!(prog_enable[0] & (0x00000001<<i)))
								{
									prog_edit_val=i+1;
									break;
								}
							}
							*/
							
							if(prog_edit_val!=0)
							{
								prog_para_init();
								menu_page=PROG_EDIT_SCR;
								Canvas_image_width(LCD_XSIZE_TFT);
								Disable_PIP1();
								if(menu_pre==PROG_EDIT_SCR)
									flag_sub_page=1;
							}
						}
						break;
					case PROG_UPP:
						if(start_prog>1)
						{	
							if(start_prog>9)
							{
								start_prog-=9;
							}
							else
							{
								start_prog=1;
							}
							y_pos=(start_prog-1)*37;
							lay_buff = layer7_start_addr+ 208*y_pos*3;
							BTE_Alpha_Blending(work_addr, 1024,754, 179, lay_buff, 208, 0, 0, layer6_start_addr, 260, 22, 7, 208,333, 30);
						}
						break;
					case PROG_DNP:
						if(start_prog<92)
						{
							if(start_prog<83)
							{
								start_prog+=9;
							}
							else
							{
								start_prog=92;
							}
							y_pos=(start_prog-1)*37;
							
							lay_buff = layer7_start_addr+ 208*y_pos*3;
							BTE_Alpha_Blending(work_addr, 1024,754, 179, lay_buff, 208, 0, 0, layer6_start_addr, 260, 22, 7, 208,333, 30);
						}
						break;
					case TABLE_SELECT:
						prog_temp_val=start_prog+table_val;
						i=(prog_temp_val-1)/32;
						if(prog_enable[i] & (0x00000001<<((prog_temp_val-1)%32)))//有有效数据
						{
							if(menu_pre==PROG_STDBY_SCR)//待机界面选择程序
							{
								if(prog_set_val!=prog_temp_val)
								{
									prog_set_val=prog_temp_val;
									prog_para_get(prog_temp_val);
									Flag_Set.adjust_prog=1;
									flag_stage_save=1;
								}
							}
							else
							{
								if(prog_edit_val!=prog_temp_val)
								{
									prog_edit_val=prog_temp_val;
									prog_para_get(prog_temp_val);
								}
							}
							menu_page=menu_pre;
							Canvas_image_width(LCD_XSIZE_TFT);
							Disable_PIP1();
							flag_sub_page=1;
						}
						else //无有效数据
						{
							if(menu_pre==PROG_EDIT_SCR)
							{
								prog_edit_val=prog_temp_val;
								prog_para_init();
								menu_page=menu_pre;
								Canvas_image_width(LCD_XSIZE_TFT);
								Disable_PIP1();
								flag_sub_page=1;
							}
						}
						break;
					default:
						break;
				}
				break;
			case PROG_DELETE_SCR:
				switch(key_num)
				{
					case DEL_YES:
						i=(prog_edit_val-1)/32;
						if(prog_enable[i] & (0x00000001<<((prog_edit_val-1)%32)))//有有效数据
						{
							prog_amount--;
							prog_enable[i] &= ~(0x00000001<<((prog_edit_val-1)%32));//有效变无效
							Flag_Set.adjust_enable=1;
							flag_stage_save=1;
						}
						prog_para_init();
						
						menu_page=PROG_EDIT_SCR;
						Disable_PIP2();
						flag_sub_page=1;
						break;
					case DEL_NO:
						menu_page=PROG_EDIT_SCR;
						Disable_PIP2();
						flag_sub_page=1;
						break;
					default:
						break;
				}
				break;
			case PRE_COOL_SCR:
				switch(key_num)
				{
					case COOL_ST:
						if((!run_state)&&(!flag_error_val)&&(!key_code)&&(v_measure<100)&&(!flag_start)&&(!flag_send))
						{
							flag_pre_cool=1;
							start();
							sec_disp_val=pre_cool_sec;
							t_disp_val=pre_cool_t;
							if(!flag_error_val)
							{
								menu_page=PRE_COOL2_SCR;
							}
							else
							{
								flag_pre_cool=0;
							}
						}
						break;
					case COOL_ESC:
						menu_page=NORMAL_STDBY_SCR;
						Disable_PIP2();
						break;
					default:
						break;
				}
				break;
			case PRE_COOL2_SCR:
				switch(key_num)
				{
					case COOL_SP:
						//menu_page=PRE_COOL3_SCR;
						//Disable_PIP2();
						stop();
						break;
					default:
						break;
				}
				break;
			case PRE_COOL3_SCR:
				switch(key_num)
				{
					case COOL_ESC:
						menu_page=NORMAL_STDBY_SCR;
						Disable_PIP2();
						break;
					default:
						break;
				}
				break;
			case COOL_SET_SCR:
				switch(key_num)
				{
					case KEY_START2:
						if((!run_state)&&(flag_error_val==0)&&(!key_code)&&(menu_page==COOL_SET_SCR)&&(!flag_start)&&(!flag_send))
						{
							flag_PID_run=1;
							start();
							if(flag_error_val)
							{
								flag_PID_run=0;
							}
						}
						break;
					case KEY_STOP2:
						if(flag_error_val)
						{
							flag_error_val=0;
							spk_num=0;
							ctrl_spk(0);
						}
						else if(spk_num)
						{
							spk_num=0;
							ctrl_spk(0);
						}
						else
						{
							stop();
						}
						break;
					case PID_P:
						if(PID_init)
							kbd_init(key_num,0.001,10,3);
						break;
					case PID_I:
						if(PID_init)
							kbd_init(key_num,0.001,10,3);
						break;
					case PID_N:
						if(PID_init)
							kbd_init(key_num,0.05,20,3);
						break;
					case COOL_V_SET:
						if(!run_state)
						{
							if(v_set_max>3000)
								kbd_init(key_num,300,3000,0);
							else
								kbd_init(key_num,300,v_set_max,0);
						}
						break;
					case COOL_TEMP_SET:
						if(!run_state&&PID_init)
							kbd_init(key_num,-20,40,1);
						break;
					case COOL_MIN_SET:
						if(!run_state)
							kbd_init(key_num,0,99,0);
						break;
					case COOL_SEC_SET:
						if(!run_state)
							kbd_init(key_num,0,59,0);
						break;
					default:
						break;
				}
				break;
			case SET_SCR4:
				switch(key_num)
				{
					case FREEZR_TYPE:
						kbd_init(key_num,0,1,0);
						break;
					case DISP_RATE:
						kbd_init(key_num,0,4,0);
						break;
					case DIFF_HIGH:
						kbd_init(key_num,1,4,0);
						break;
					case DIFF_LOW:
						kbd_init(key_num,1,4,0);
						break;
					case HEAT_TIMES:
						kbd_init(key_num,0,100,0);
						break;
					case TIMP_DEVI:
						kbd_init(key_num,-5,5,0);
						break;
					case COOL_CTRL:
						kbd_init(key_num,1,2,0);
						break;
					case COMP_PRO_SEL:
						comp_pro_sel++;
						if(comp_pro_sel>1)
							comp_pro_sel=0;
						textbtn[COMP_PRO_SEL-TBT_ST_NUM].str=switch_disp[flag_language][comp_pro_sel];
						textbtn[COMP_PRO_SEL-TBT_ST_NUM].updata=1;
						flag_para_adjust=1;
						break;
					case PRO_DELAY:
						kbd_init(key_num,1,600,0);
						break;
					case OPEN_DELAY:
						kbd_init(key_num,0,1200,0);
						break;
					case CLOSE_DELAY:
						kbd_init(key_num,0,1200,0);
						break;
					case STANDBY_DELAY:
						kbd_init(key_num,0,1200,0);
						break;
					case KEY_DEFROST:
						flag_defrost++;
						if(flag_defrost>1)
							flag_defrost=0;
						textbtn[KEY_DEFROST-TBT_ST_NUM].str=switch_disp[flag_language][flag_defrost];
						textbtn[KEY_DEFROST-TBT_ST_NUM].updata=1;
						flag_para_adjust=1;
						break;
					default:
						break;
				}
				if(flag_para_adjust)
					flag_para_save=1;
				flag_para_adjust=0;
				break;
			case SET_SCR10:
				switch(key_num)
				{
					case MODE_NAME:
						kbd2_init(key_num,9);
						break;
					case COOL_MODE:
						cool_sel++;
						if(cool_sel>1)
							cool_sel=0;
						flag_dispint=0xff;
						textbtn[COOL_MODE-TBT_ST_NUM].str=switch_disp[flag_language][cool_sel];
						textbtn[COOL_MODE-TBT_ST_NUM].updata=1;
						flag_para_adjust=1;
						break;
					case LOCK_MODE:
						lock_mode++;
						if(lock_mode>2)
							lock_mode=0;
						flag_open_door=0;
						Open_Door_Cnt=0;
						ctrl_door(1);
						if(lock_mode==2)
						{
							gpio_init(GPIOA, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_8);//error_door
							ctrl_error_door(1);
						}
						else
						{
							gpio_init(GPIOA, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_8);//error_door
						}
						textbtn[LOCK_MODE-TBT_ST_NUM].str=lock_mode_disp[flag_language][lock_mode];
						textbtn[LOCK_MODE-TBT_ST_NUM].updata=1;
						flag_para_adjust=1;
						flag_pass_updata=1;
						break;
					case OPEN_TIME:
						kbd_init(key_num,1,2000,0);
						break;
					case LID_CHECK:
						erre3_open++;
						if(erre3_open>1)
							erre3_open=0;
						textbtn[LID_CHECK-TBT_ST_NUM].str=switch_disp[flag_language][erre3_open];
						textbtn[LID_CHECK-TBT_ST_NUM].updata=1;
						flag_para_adjust=1;
						break;
					case ALARM_STATE:
						erre3_check++;
						if(erre3_check>1)
							erre3_check=0;
						textbtn[ALARM_STATE-TBT_ST_NUM].str=lid_mode_disp[flag_language][erre3_check];
						textbtn[ALARM_STATE-TBT_ST_NUM].updata=1;
						flag_para_adjust=1;
						break;
					case TIMER_UNIT:
						flag_time_unit++;
						if(flag_time_unit>1)
							flag_time_unit=0;
						textbtn[TIMER_UNIT-TBT_ST_NUM].str=time_unit_disp[flag_time_unit];
						textbtn[TIMER_UNIT-TBT_ST_NUM].updata=1;
						flag_para_adjust=1;
						break;
					case BOOT_TIME:
						kbd_init(key_num,0,10,0);
						break;
					case SCREEN_SAVER:
						kbd_init(key_num,0,60,0);
						break;
					case ROTOR_ID:
						flag_rot_apart++;
						if(flag_rot_apart>2)
							flag_rot_apart=0;
						textbtn[ROTOR_ID-TBT_ST_NUM].str=rotor_id_disp[flag_language][flag_rot_apart];
						textbtn[ROTOR_ID-TBT_ST_NUM].updata=1;
						flag_para_adjust=1;
						flag_pass_updata=2;
						break;
					case START_DEG:
						kbd_init(key_num,30,60,0);
						break;
					case STEP_DEG:
						kbd_init(key_num,10,60,0);
						break;
					case DEBUG_MODE:
						if(mode_choose)
						 {
							 mode_choose=0;
							 flag_dispint=0xff;
							 flag_v_acent=0;
						 }
						 else
						 {
							 mode_choose=1;
							 flag_mode_choose=1;
							 flag_v_acent=1;
						 }
						textbtn[DEBUG_MODE-TBT_ST_NUM].str=switch_disp[flag_language][mode_choose];
						textbtn[DEBUG_MODE-TBT_ST_NUM].updata=1;
						flag_para_adjust=1;
						break;
					case NUMBER_P5:
						kbd2_init(key_num,8);
						break;
					case ROTOR_SET:
						menu_page=ROTOR_SCR1;
						rot_Page=0;
						break;
					case COOL_SET:
						menu_page=SET_SCR4;
						break;
					case PASSWORD_SET:
						menu_page=PAS_SCR;
						break;
					case KEY_IMPORT:
						USB_UPDATA(1);
						break;
					case KEY_EXPORT:
						USB_UPDATA(2);
						break;
					default:
						break;
				}
				if(flag_para_adjust)
					flag_para_save=1;
				flag_para_adjust=0;
				break;
			case SET_SCR11:
				switch(key_num)
				{
					case DRIVER_MODE:
						if(comm_mode<3)
							 comm_mode++;
						 else
							 comm_mode=0;
						textbtn[DRIVER_MODE-TBT_ST_NUM].str=Cmode_disp[comm_mode];
						textbtn[DRIVER_MODE-TBT_ST_NUM].updata=1;
						 flag_pass_updata=1;
						flag_para_adjust=1;
						break;
					case VFD_MODE:
						if(vfd_model<(VDF_NUM-1))
							 vfd_model++;
						 else
							 vfd_model=0;
						textbtn[VFD_MODE-TBT_ST_NUM].str=VFD_model_disp[vfd_model];
						textbtn[VFD_MODE-TBT_ST_NUM].updata=1;
//						 flag_pass_updata=1;
						switch (vfd_model)
						{
							case VFD_B:
								UART0_INIT(USART_STB_2BIT);
								break;
							case VFD_MS300:
							case VFD_E550:
							case HLP_C100:
								UART0_INIT(USART_STB_1BIT);
								break;
							default:
								break;
						}
						flag_para_adjust=1;
						break;
					case B_KSP_P3:
						kbd_init(key_num,5,250,0);
						break;
					case B_KSI_P3:
						kbd_init(key_num,5,80,0);
						break;
					case START_PWM:
						kbd_init(key_num,10,200,0);
						break;
					case KP:
						kbd_init(key_num,500,5000,0);
						break;
					case KI:
						kbd_init(key_num,2,200,0);
						break;
					case FREQ_RATA:
						kbd_init(key_num,40,400,0);
						break;
					case START_FREQ:
						kbd_init(key_num,1,100,0);
						break;
					case START_VOLT:
						kbd_init(key_num,1,30,0);
						break;
					case BRK_PWM:
						kbd_init(key_num,0,15,0);
						break;
					case BRK_TIME:
						kbd_init(key_num,0,15,0);
						break;
					case GEAR_RATIO:
						kbd_init(key_num,0.9,3,3);
						break;
					case HELP_NUM:
						kbd_init(key_num,0,3,0);
						break;
					case DRIVER_VER:
						//读取版本号
						if(comm_mode==1)
						{
							uart_tran.cmd=cmd_read;
							uart_tran.reg_addr=P0203;
							uart_tran.data_amount=1;
							UART_Transition(uart_tran,&uart_dispatch);
						} 
						break;
					case PIC_IMPORT:
						USB_UPDATA(5);
						break;
					case PIC_IMPORT2:
						USB_UPDATA(6);
						break;
					case PIC_IMPORT3:
						USB_UPDATA(7);
						break;
					case FLAG_LH:
						if(flag_lh)
						{
							flag_lh=0;
						}
						else
						{
							flag_lh=1;
						}
						textbtn[FLAG_LH-TBT_ST_NUM].str=switch_disp[flag_language][flag_lh];
						textbtn[FLAG_LH-TBT_ST_NUM].updata=1;
						break;
					case LH_TIME:
						kbd_init(key_num,10,600,0);
						break;
					case KEY_HL_SW:
						HL_switch_sel++;
						if(HL_switch_sel>2)
							HL_switch_sel=0;
						flag_H_L=0;
						if(HL_switch_sel==1)
						{
							ctrl_H_L(0);
//							flag_H_L=0;
						}
						else
						{
//							ctrl_comp(0);
							ctrl_comp(!flag_comp_pro);
						}
						textbtn[KEY_HL_SW-TBT_ST_NUM].str=HL_switch_disp[flag_language][HL_switch_sel];
						textbtn[KEY_HL_SW-TBT_ST_NUM].updata=1;
						flag_para_adjust=1;
						break;
					default:
						break;
				}
				if(flag_para_adjust)
					flag_para_save=1;
				flag_para_adjust=0;
				break;
			case PAS_SCR:
				switch(key_num)
				{
					case PASSWORD1_P6:
					case PASSWORD2_P6:
						kbd2_init(key_num,6);
						break;
					default:
						break;
				}
				break;
			case ROTOR_SCR1:
				switch(key_num)
				{
					case MODE_NAME:
						kbd2_init(key_num,9);
						break;
					case ROTOR_NUM_P8:
						kbd_init(key_num,1,99,0);
						break;
					case SP1_P8:
					case SP2_P8:
					case SP3_P8:
					case SP4_P8:
						kbd_init(key_num,1000,25000,0);
						break;
					case RCF1_P8:
					case RCF2_P8:
					case RCF3_P8:
					case RCF4_P8:
						kbd_init(key_num,100,65500,0);
						break;
					case ACC1_P8:
					case ACC2_P8:
					case ACC3_P8:
					case ACC4_P8:
					case DEC1_P8:
					case DEC2_P8:
					case DEC3_P8:
					case DEC4_P8:
						kbd_init(key_num,2,1500,0);
						break;
					case ADC1_P8:
					case ADC2_P8:
					case ADC3_P8:
					case ADC4_P8:
					case DDC1_P8:
					case DDC2_P8:
					case DDC3_P8:
					case DDC4_P8:
						kbd_init(key_num,2,150,0);
						break;
					case ID1_P8:
					case ID2_P8:
					case ID3_P8:
					case ID4_P8:
						kbd_init(key_num,1,99,0);
						break;
					case RNAME1_P8:
					case RNAME2_P8:
					case RNAME3_P8:
					case RNAME4_P8:
						kbd2_init(key_num,10);
						break;
					case RTYPE1_P8:
					case RTYPE2_P8:
					case RTYPE3_P8:
					case RTYPE4_P8:
						kbd2_init(key_num,14);
						break;
					case SET_MODE_P8:
						break;
					default:
						break;
				}
				if(flag_para_adjust)
					flag_para_save=1;
				flag_para_adjust=0;
				break;
			case ROTOR_SCR2:
				switch(key_num)
				{
					case SP5_P8:
					case SP6_P8:
					case SP7_P8:
					case SP8_P8:
					case SP9_P8:
						kbd_init(key_num,1000,25000,0);
						break;
					case RCF5_P8:
					case RCF6_P8:
					case RCF7_P8:
					case RCF8_P8:
					case RCF9_P8:
						kbd_init(key_num,100,65500,0);
						break;
					case ACC5_P8:
					case ACC6_P8:
					case ACC7_P8:
					case ACC8_P8:
					case ACC9_P8:
					case DEC5_P8:
					case DEC6_P8:
					case DEC7_P8:
					case DEC8_P8:
					case DEC9_P8:
						kbd_init(key_num,2,1500,0);
						break;
					case ADC5_P8:
					case ADC6_P8:
					case ADC7_P8:
					case ADC8_P8:
					case ADC9_P8:
					case DDC5_P8:
					case DDC6_P8:
					case DDC7_P8:
					case DDC8_P8:
					case DDC9_P8:
						kbd_init(key_num,2,150,0);
						break;
					case ID5_P8:
					case ID6_P8:
					case ID7_P8:
					case ID8_P8:
					case ID9_P8:
						kbd_init(key_num,1,99,0);
						break;
					case RNAME5_P8:
					case RNAME6_P8:
					case RNAME7_P8:
					case RNAME8_P8:
					case RNAME9_P8:
						kbd2_init(key_num,10);
						break;
					case RTYPE5_P8:
					case RTYPE6_P8:
					case RTYPE7_P8:
					case RTYPE8_P8:
					case RTYPE9_P8:
						kbd2_init(key_num,14);
						break;
					default:
						break;
				}
				break;
			case RUN_REC_SCR:
				switch(key_num)
				{
					case HIS_RECORD:
						menu_page=HIS_REC_SCR;
						flag_sub_page=0;
						break;
					case CURVE_RECORD:
						menu_page=CURVE_REC_SCR;
						break;
					default:
						break;
				}
				break;
			case HIS_REC_SCR:
				switch(key_num)
				{
					case REC_EXPORT:
						if(Record_Amount)
						{
							menu_pre=menu_page;
							menu_page=REMINDER_SCR;
							remind_val=6;//询问U盘是否连接好
						}
						break;
					case REC_PRINT:
						if(Record_Amount)
						{
							uint16_t i;
							for(i=start_item;i<=end_item;i++)
							{
								print_task(i);
							}
						}
						break;
					case REC_UPP:
						if(Record_Page>1)
						{
							Record_Page--;
							Flag_Record_Updata=1;
						}	
						break;
					case REC_DNP:	
						if(Record_Page*5<Record_Amount)
						{
							Record_Page++;
							Flag_Record_Updata=1;
						}				
						break;
					case START_ITEM:
						if(Record_Amount)
						{
							kbd_init(key_num,1,end_item,0);
							flag_sub_page=1;
						}
						break;
					case CLR_RECORD:
						kbd_init(key_num,0,9999,10);
						break;
					case END_ITEM:
						if(Record_Amount)
						{
							kbd_init(key_num,start_item,Record_Amount,0);
							flag_sub_page=1;
						}
						break;
					case REC_ESC:
						menu_page=RUN_REC_SCR;
						break;
					default:
						break;
				}
				break;
			case REMINDER_SCR:
				switch(key_num)
				{
					case REMIND_ENT:
						flag_usb_write=1;
						flag_pass_updata=1;
						remind_val=7;//提示正在导出数据
						keyboard[REMIND_ENT-KBD_ST_NUM].page=IDLE_SCR;
						break;
					case REMIND_ESC:
						menu_page=menu_pre;
						Disable_PIP2();
						flag_sub_page=1;
						break;
					default:
						break;
				}
				break;
			case CURVE_SCR:
				switch(key_num)
				{
					case KEY_ACC3:
						kbd_init(key_num,1,9,0);
						break;
					case KEY_DEC3:
						kbd_init(key_num,0,9,0);
						break;
					case NORMAL_STOP:
						flag_lh=0;
						flag_first_start=0;
						if(!run_state)
							menu_page=NORMAL_STDBY_SCR;
						else
							stop();
						break;
					case CURVE_RUN:
						if((!run_state)&&(!flag_lh))
							menu_page=NORMAL_STDBY_SCR;
						else
							menu_page=NORMAL_RUN_SCR;
						break;
					case V_CURVE:
						flag_v_curve_disp=!flag_v_curve_disp;
						flag_curve_updata=1;
						keyboard[V_CURVE-KBD_ST_NUM].value=!flag_v_curve_disp;
						break;
					case TEMP_CURVE:
						flag_temp_curve_disp=!flag_temp_curve_disp;
						flag_curve_updata=1;
						keyboard[TEMP_CURVE-KBD_ST_NUM].value=!flag_temp_curve_disp;
						break;
					case KEY_SPEED3:
						if(!flag_acent)
						{
							kbd_init(key_num,300,v_set_max,0);
						}
						else
						{
							kbd_init(key_num,30,rcf_set_max,0);
						}
						break;
					case KEY_TMIN3:
						kbd_init(key_num,0,99,0);
						break;
					case KEY_TSEC3:
						kbd_init(key_num,0,59,0);
						break;
					case KEY_TEMP3:
						kbd_init(key_num,-20,40,1);
						break;
					default:
						break;
				}
				break;
			case CURVE_REC_SCR:
				switch(key_num)
				{
					case REC_V_CURVE:
						flag_v_rec_disp=!flag_v_rec_disp;
						if(flag_v_rec_disp)
						{
							flag_temp_rec_disp=0;
							flag_acc_rec_disp=0;
							flag_dec_rec_disp=0;
						}
						flag_curve_updata=1;
						keyboard[REC_V_CURVE-KBD_ST_NUM].value=!flag_v_rec_disp;
						keyboard[REC_TEMP_CURVE-KBD_ST_NUM].value=!flag_temp_rec_disp;
						keyboard[REC_ACC_CURVE-KBD_ST_NUM].value=!flag_acc_rec_disp;
						keyboard[REC_DEC_CURVE-KBD_ST_NUM].value=!flag_dec_rec_disp;
						keyboard[REC_V_CURVE-KBD_ST_NUM].updata=1;
						keyboard[REC_TEMP_CURVE-KBD_ST_NUM].updata=1;
						keyboard[REC_ACC_CURVE-KBD_ST_NUM].updata=1;
						keyboard[REC_DEC_CURVE-KBD_ST_NUM].updata=1;
						break;
					case REC_TEMP_CURVE:
						flag_temp_rec_disp=!flag_temp_rec_disp;
						if(flag_temp_rec_disp)
						{
							flag_v_rec_disp=0;
							flag_acc_rec_disp=0;
							flag_dec_rec_disp=0;
						}
						flag_curve_updata=1;
						keyboard[REC_V_CURVE-KBD_ST_NUM].value=!flag_v_rec_disp;
						keyboard[REC_TEMP_CURVE-KBD_ST_NUM].value=!flag_temp_rec_disp;
						keyboard[REC_ACC_CURVE-KBD_ST_NUM].value=!flag_acc_rec_disp;
						keyboard[REC_DEC_CURVE-KBD_ST_NUM].value=!flag_dec_rec_disp;
						keyboard[REC_V_CURVE-KBD_ST_NUM].updata=1;
						keyboard[REC_TEMP_CURVE-KBD_ST_NUM].updata=1;
						keyboard[REC_ACC_CURVE-KBD_ST_NUM].updata=1;
						keyboard[REC_DEC_CURVE-KBD_ST_NUM].updata=1;
						break;
					case REC_ACC_CURVE:
						flag_acc_rec_disp=!flag_acc_rec_disp;
						if(flag_acc_rec_disp)
						{
							flag_v_rec_disp=0;
							flag_temp_rec_disp=0;
							flag_dec_rec_disp=0;
						}
						flag_curve_updata=1;
						keyboard[REC_V_CURVE-KBD_ST_NUM].value=!flag_v_rec_disp;
						keyboard[REC_TEMP_CURVE-KBD_ST_NUM].value=!flag_temp_rec_disp;
						keyboard[REC_ACC_CURVE-KBD_ST_NUM].value=!flag_acc_rec_disp;
						keyboard[REC_DEC_CURVE-KBD_ST_NUM].value=!flag_dec_rec_disp;
						keyboard[REC_V_CURVE-KBD_ST_NUM].updata=1;
						keyboard[REC_TEMP_CURVE-KBD_ST_NUM].updata=1;
						keyboard[REC_ACC_CURVE-KBD_ST_NUM].updata=1;
						keyboard[REC_DEC_CURVE-KBD_ST_NUM].updata=1;
						break;
					case REC_DEC_CURVE:
						flag_dec_rec_disp=!flag_dec_rec_disp;
						if(flag_dec_rec_disp)
						{
							flag_v_rec_disp=0;
							flag_temp_rec_disp=0;
							flag_acc_rec_disp=0;
						}
						flag_curve_updata=1;
						keyboard[REC_V_CURVE-KBD_ST_NUM].value=!flag_v_rec_disp;
						keyboard[REC_TEMP_CURVE-KBD_ST_NUM].value=!flag_temp_rec_disp;
						keyboard[REC_ACC_CURVE-KBD_ST_NUM].value=!flag_acc_rec_disp;
						keyboard[REC_DEC_CURVE-KBD_ST_NUM].value=!flag_dec_rec_disp;
						keyboard[REC_V_CURVE-KBD_ST_NUM].updata=1;
						keyboard[REC_TEMP_CURVE-KBD_ST_NUM].updata=1;
						keyboard[REC_ACC_CURVE-KBD_ST_NUM].updata=1;
						keyboard[REC_DEC_CURVE-KBD_ST_NUM].updata=1;
						break;
					default:
						break;
				}
				break;
			case PROG_RUN_SCR:
				switch(key_num)
				{
					case PROG_DETAILS:
						flag_details=!flag_details;
						if(flag_details)
						{
							LT768_PIP_Init(1,2,layer1_start_addr,20,112,LCD_XSIZE_TFT,190,150,644,327);
						}
						else
						{
							Disable_PIP2();
						}
						keyboard[PROG_DETAILS-KBD_ST_NUM].value=!flag_details;
						keyboard[PROG_DETAILS-KBD_ST_NUM].updata=1;
						break;
					default:
						break;
				}
				break;
			case ROT_HINT_SCR:
				switch(key_num)
				{
					case ROT_HINT_ST:
						menu_page=menu_rot;
						if((menu_rot!=PRE_COOL_SCR)&&(menu_rot!=PRE_COOL2_SCR)&&(menu_rot!=PRE_COOL3_SCR))//预冷不消失
							Disable_PIP2();
						flag_v_adjust=2;//转子识别完成后升速
						break;
					case ROT_HINT_SP:
						menu_page=menu_rot;
						if((menu_rot!=PRE_COOL_SCR)&&(menu_rot!=PRE_COOL2_SCR)&&(menu_rot!=PRE_COOL3_SCR))//预冷不消失
							Disable_PIP2();
//						flag_error_val=16;	   //转子设置错误
//						spk_num=10;
						stop();
						break;
					default:
						break;
				}
				break;
			default:
				break;
		}
		switch(key_num)
		{
			case PID_INIT:
				if(PID_init)
				{
					if(!flag_temp_error)
					{
						PID_init=0;
						temp_ctrl(1,pre_cool_temp,diff_high,diff_low,temp_measure);
					}
					else
					{
						flag_error_val=10;	//测温故障
						spk_num=10;
					}
				}
				else 
				{
					PID_init=1;
					flag_pass_updata=1;
					temp_ctrl(1,temp_set_val,diff_high,diff_low,temp_measure);
				}
				break;
			case BACK_COOL:
				if(PID_init&&(!run_state))//非自整定且未运行才能退出
				{
					menu_page=SYS_SET_SCR;
					flag_PID_run=0;
				}
				break;
			case BACK_HELP:
				if(menu_page<(HELP_SCR1+help_num-1))
					menu_page++;
				else
					menu_page=SYS_SET_SCR;
				break;
			case ERROR_ESC:
				if(flag_error_val)
				{
					flag_error_val=0;
					spk_num=0;
					ctrl_spk(0);
				}
				break;
			case BACK_SYS:
				menu_page=NORMAL_STDBY_SCR;
				break;
			case BACK_SET:
			case BACK_RTC:
//			case BACK_COOL:
			case BACK_RUN:
			case BACK_P3:
			case BACK_P4:
			case BACK_P5:
			case BACK_P6:
				menu_page=SYS_SET_SCR;
				break;
			case BACK_CURVE:
				menu_page=RUN_REC_SCR;
				break;
			case SET_NEXT:
				menu_page=SET_SCR11;
				break;
			case BACK_P10:
			case SET_BACK:
			case PAS_BACK:
				menu_page=SET_SCR10;
				break;
			case BACK_P8:
				para_rot_init();
				menu_page=SET_SCR10;
				if(flag_rot_save)
				{
					flag_rot_save=0;
					set_rot_para1();
					set_rot_para2();
				}
				break;
			case NEXT_P8:
				rot_Page=0;
				menu_page=ROTOR_SCR2;
				break;
			case BACK_P9:
				if(rot_Page)
				{
					rot_Page--;
					flag_pass_updata=1;
				}
				else
				{
					menu_page=ROTOR_SCR1;
				}
				break;
			case NEXT_P9:
				if(rot_Page<18)
				{
					rot_Page++;
					flag_pass_updata=1;
				}
				break;
			case PASSWORD_P3:
			case PASSWORD_P4:
			case PASSWORD_P5:
			case PASSWORD_P8:
				password_step=1;
				kbd_init(key_num,0,9999,14);
				break;
			case KEY_STOP:
				if(flag_details)
				{
					flag_details=0;
					Disable_PIP2();
					keyboard[PROG_DETAILS-KBD_ST_NUM].value=!flag_details;
					keyboard[PROG_DETAILS-KBD_ST_NUM].updata=1;
				}
				stop();
				//menu_page=PROG_STDBY_SCR;
				break;
			case PROG_S1://每段前的选框
			case PROG_S2:
			case PROG_S3:
			case PROG_S4:
			case PROG_S5:
			case PROG_S6:
			case PROG_S7:
			case PROG_S8:
			case PROG_S9:
			case PROG_S10:
				if(keyboard[key_num-KBD_ST_NUM].value)
				{
					uint8_t en_amount=0,i=0;
					for(i=0;i<10;i++)
					{
						if(keyboard[PROG_S1-KBD_ST_NUM+i].value)
							en_amount++;
					}
					if(en_amount>=2)
					{
						keyboard[key_num-KBD_ST_NUM].value = 0;
						flag_stage_en.Word &= ~(0x01 << (key_num-PROG_S1));
						Flag_Set.adjust_en=1;
						if(menu_page==PROG_STDBY_SCR)//在待机界面时才保存，编辑界面按下保存键后再保存
							flag_stage_save=1;
					}
				}
				else
				{
					if(flag_stage_date.Word & (0x01<<(key_num-PROG_S1)))
					{
						keyboard[key_num-KBD_ST_NUM].value = 1;
						flag_stage_en.Word |= 0x01<<(key_num-PROG_S1);
						Flag_Set.adjust_en=1;
						if(menu_page==PROG_STDBY_SCR)//在待机界面时才保存，编辑界面按下保存键后再保存
							flag_stage_save=1;
					}
				}
				break;
			default:
				break;
		}
		debounce_act_cnt=0;
		key_num=0;
	}
}


