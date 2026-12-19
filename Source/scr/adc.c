#include "system_define.h"
#include "adc.h"

extern void Delay_ms(uint16_t time);

uint16_t adc_value;
uint8_t flag_adc_adjust;

void ADC_INIT(uint8_t adc_channel)
{
    rcu_periph_clock_enable(RCU_ADC1);
		//dma_config();
    /* config ADC clock */
    rcu_adc_clock_config(RCU_CKADC_CKAPB2_DIV6);
		
		/* reset ADC */
    adc_deinit(ADC1);
    /* ADC mode config */
    adc_mode_config(ADC_MODE_FREE);
    /* ADC contineous function enable */
    adc_special_function_config(ADC1, ADC_CONTINUOUS_MODE, ENABLE);
    /* ADC scan mode disable */
    adc_special_function_config(ADC1, ADC_SCAN_MODE, DISABLE);
    /* ADC data alignment config */
    adc_data_alignment_config(ADC1, ADC_DATAALIGN_RIGHT);
    /* ADC channel length config */
    adc_channel_length_config(ADC1, ADC_REGULAR_CHANNEL, 1);
 
    /* ADC regular channel config */
//    adc_regular_channel_config(ADC1, 0, ADC_CHANNEL_15, ADC_SAMPLETIME_55POINT5);
		adc_regular_channel_config(ADC1, 0, adc_channel, ADC_SAMPLETIME_55POINT5);
	
    /* ADC trigger config */
    adc_external_trigger_source_config(ADC1, ADC_REGULAR_CHANNEL, ADC0_1_2_EXTTRIG_REGULAR_NONE);
    adc_external_trigger_config(ADC1, ADC_REGULAR_CHANNEL, ENABLE);
    
    /* enable ADC interface */
    adc_enable(ADC1);
    Delay_ms(1);
    /* ADC calibration and reset calibration */
    adc_calibration_enable(ADC1);

    /* ADC DMA function enable */
  //  adc_dma_mode_enable(ADC0);
    /* ADC software trigger enable */
    adc_software_trigger_enable(ADC1, ADC_REGULAR_CHANNEL);
	
		flag_adc_adjust=0;
}

void get_temp(void)
{
	static uint16_t adc_acc=0;
	static uint8_t adc_cnt=0;//
	uint16_t adc_val;

	adc_val =adc_regular_data_read(ADC1)&0xfff;

	adc_val=adc_val>>2;

	adc_acc+=adc_val;	
	adc_cnt++;
	if(adc_cnt>63)
	{
		adc_cnt=0;
		adc_value=adc_acc>>4;
		adc_acc=0;
		flag_adc_adjust=1;
	}
}
