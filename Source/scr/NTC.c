#include "stdint.h"
#include "NTC.h"
#include "adc.h"

const uint16_t NTC_TempVal[153]=
{
3980 ,3972 ,3964 ,3955 ,3946 ,3936 ,3926 ,3915 ,3904 ,3892 ,//-40->-31
3879 ,3866 ,3853 ,3838 ,3823 ,3807 ,3790 ,3773 ,3755 ,3736 ,//-30->-21
3716 ,3696 ,3674 ,3652 ,3629 ,3605 ,3580 ,3554 ,3527 ,3500 ,//-20->-11
3471 ,3442 ,3411 ,3380 ,3348 ,3315 ,3281 ,3247 ,3211 ,3174 ,//-10->-1
3137 ,3099 ,3060 ,3021 ,2981 ,2940 ,2906 ,2856 ,2814 ,2770 ,//0-9 
2727 ,2683 ,2638 ,2593 ,2549 ,2503 ,2458 ,2412 ,2366 ,2321 ,//10-19
2275 ,2229 ,2184 ,2138 ,2093 ,2048 ,2003 ,1959 ,1915 ,1871 ,//20-29
1828 ,1785 ,1742 ,1700 ,1659 ,1618 ,1578 ,1538 ,1499 ,1461 ,//30-39
1423 ,1386 ,1350 ,1314 ,1280 ,1245 ,1212 ,1179 ,1147 ,1115 ,//40-49
1085 ,1055 ,1026 , 997 , 969 , 942 , 915 , 890 , 864 , 821 ,//50-59
 816 , 793 , 771 , 749 , 727 , 705 , 685 , 666 , 646 , 627 ,//60-69
 609 , 591 , 574 , 557 , 540 , 525 , 510 , 494 , 480 , 467 ,//70-79
 452 , 439 , 427 , 413 , 402 , 390 , 378 , 367 , 357 , 346 ,//80-89
 336 , 327 , 316 , 307 , 299 , 289 , 281 , 272 , 264 , 257 ,//90-99		 95度AD为300
 249 , 242 , 235 , 227 , 221 , 215 , 210 , 204 , 199 , 193 ,//100-109
 188 , 183 , 178 ,												//110-111
};

 //返回温度精度为0.01度
int16_t Get_NTCtemp(uint16_t ADVal)
{
	int32_t fTem,iTem; 
	signed long fLowRValue,fHighRValue; 
	uint8_t i;
	uint16_t cBottom, cTop;
	
	if (ADVal > NTC_TempVal[5])
	{ 
		return NTC_LOW_LIMITE; 
	} 
	
	if (ADVal < NTC_TempVal[150])
	{ 
		return NTC_UP_LIMITE; 
	} 
	
	cBottom = 0;  
	cTop    = 150; 
	
	for (i=(cTop + cBottom)/2; (cTop-cBottom)!=1; )
	{ 
		if (ADVal < NTC_TempVal[i]) 
		{ 
			cBottom = i; 
			i = (cTop + cBottom) / 2; 		
		} 
		else if (ADVal > NTC_TempVal[i]) 
		{ 
			cTop = i; 
			i = (cTop + cBottom) / 2; 
		} 
		else 
		{ 
			iTem = i ;
			iTem = (iTem-40)*100;
			fTem = iTem; 
			
			return (int16_t)(fTem); 
		} 
	} 

	iTem =i;
	iTem=(iTem-40)*100;
	
	fLowRValue  = NTC_TempVal[cBottom]; 
	fHighRValue = NTC_TempVal[cTop]; 
	
	fTem = (((fLowRValue-ADVal)*100+ iTem*(fLowRValue -fHighRValue))/ (fLowRValue -fHighRValue));

	return (int16_t)(fTem);
}

int16_t Temp_Calculate(uint16_t adc_val)
{
	static int16_t TM7705_TempFilterBuf[8]={0,0,0,0,0,0,0,0};
	static uint8_t TM7705_TempFilterCnt=0;
	static unsigned char flag_adcinit_wait=1;
	int32_t TM7705_TempTotal=0;
	int16_t TM7705_TempVal;
	uint8_t i;


	TM7705_TempFilterBuf[TM7705_TempFilterCnt]=	Get_NTCtemp(adc_val);
	if(flag_adcinit_wait==1)
	{
		flag_adcinit_wait=0;
		for(i=0;i<8;i++)
		{
			TM7705_TempFilterBuf[i]=TM7705_TempFilterBuf[TM7705_TempFilterCnt];	
		}
	}
	TM7705_TempFilterCnt++;
	if(TM7705_TempFilterCnt>7)
	{
		TM7705_TempFilterCnt=0;
	}
	TM7705_TempTotal=0;
	for(i=0;i<8;i++)
	{
		TM7705_TempTotal += TM7705_TempFilterBuf[i];
	}
	TM7705_TempVal=(int16_t)(TM7705_TempTotal>>3);

	return (TM7705_TempVal);
}
