#include "stm32f1xx_hal.h"
#include "Sensor.h"

static ADC_HandleTypeDef Input;
static uint8_t Ready;

void Sensor_Init(void)
{
	GPIO_InitTypeDef Pin = {0};
	ADC_ChannelConfTypeDef Channel = {0};

	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_ADC_CONFIG(RCC_ADCPCLK2_DIV6);
	__HAL_RCC_ADC1_CLK_ENABLE();
	Pin.Pin = GPIO_PIN_1;
	Pin.Mode = GPIO_MODE_ANALOG;
	HAL_GPIO_Init(GPIOA, &Pin);

	Input.Instance = ADC1;
	Input.Init.ScanConvMode = ADC_SCAN_DISABLE;
	Input.Init.ContinuousConvMode = ENABLE;
	Input.Init.DiscontinuousConvMode = DISABLE;
	Input.Init.ExternalTrigConv = ADC_SOFTWARE_START;
	Input.Init.DataAlign = ADC_DATAALIGN_RIGHT;
	Input.Init.NbrOfConversion = 1;

	Channel.Channel = ADC_CHANNEL_1;
	Channel.Rank = ADC_REGULAR_RANK_1;
	Channel.SamplingTime = ADC_SAMPLETIME_55CYCLES_5;
	if(HAL_ADC_Init(&Input) == HAL_OK &&
	   HAL_ADC_ConfigChannel(&Input, &Channel) == HAL_OK &&
	   HAL_ADCEx_Calibration_Start(&Input) == HAL_OK)
	{
		Ready = HAL_ADC_Start(&Input) == HAL_OK;
	}
}

uint8_t Sensor_Read(uint16_t *Value)
{
	if(!Ready || !__HAL_ADC_GET_FLAG(&Input, ADC_FLAG_EOC))
	{
		return 0;
	}
	*Value = (uint16_t)HAL_ADC_GetValue(&Input);
	return 1;
}
