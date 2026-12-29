#include "stm32f10x.h"
#include "Sensor.h"
#include "Clock.h"

#define ADC_CAL_TIMEOUT_MS    10U

void Sensor_Init(void)
{
	GPIO_InitTypeDef Pin;
	ADC_InitTypeDef Input;
	uint32_t Start;

	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);
	Pin.GPIO_Pin = GPIO_Pin_1;
	Pin.GPIO_Mode = GPIO_Mode_AIN;
	Pin.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_Init(GPIOA, &Pin);

	ADC_StructInit(&Input);
	Input.ADC_ContinuousConvMode = ENABLE;
	Input.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
	ADC_Init(ADC1, &Input);
	ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 1, ADC_SampleTime_55Cycles5);
	ADC_Cmd(ADC1, ENABLE);

	/* 仅上电时等待 ADC 稳定并校准，运行时从不等待转换。 */
	Start = Tick_GetMs();
	while(Tick_GetMs() - Start < 2U)
	{
	}

	ADC_ResetCalibration(ADC1);
	while(ADC_GetResetCalibrationStatus(ADC1))
	{
		if(Tick_GetMs() - Start >= ADC_CAL_TIMEOUT_MS)
		{
			return;
		}
	}
	ADC_StartCalibration(ADC1);
	while(ADC_GetCalibrationStatus(ADC1))
	{
		if(Tick_GetMs() - Start >= ADC_CAL_TIMEOUT_MS)
		{
			return;
		}
	}
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);
}

uint8_t Sensor_Read(uint16_t *Value)
{
	if(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET)
	{
		return 0;
	}
	*Value = ADC_GetConversionValue(ADC1);
	return 1;
}
