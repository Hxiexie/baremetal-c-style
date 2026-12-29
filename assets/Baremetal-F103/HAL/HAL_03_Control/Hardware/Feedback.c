#include "Feedback.h"
#include "ControlConfig.h"

#if USE_ENCODER
#include "stm32f1xx_hal.h"

static uint16_t PreviousCount;

static TIM_HandleTypeDef Encoder;

void Feedback_Init(void)
{
	GPIO_InitTypeDef Pin = {0};
	TIM_Encoder_InitTypeDef Input = {0};

	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_TIM3_CLK_ENABLE();
	Pin.Pin = GPIO_PIN_6 | GPIO_PIN_7;
	Pin.Mode = GPIO_MODE_INPUT;
	Pin.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOA, &Pin);
	Encoder.Instance = TIM3;
	Encoder.Init.Period = 65535U;
	Encoder.Init.CounterMode = TIM_COUNTERMODE_UP;
	Encoder.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	Input.EncoderMode = TIM_ENCODERMODE_TI12;
	Input.IC1Polarity = TIM_ICPOLARITY_RISING;
	Input.IC2Polarity = TIM_ICPOLARITY_RISING;
	Input.IC1Selection = TIM_ICSELECTION_DIRECTTI;
	Input.IC2Selection = TIM_ICSELECTION_DIRECTTI;
	Input.IC1Prescaler = TIM_ICPSC_DIV1;
	Input.IC2Prescaler = TIM_ICPSC_DIV1;
	if(HAL_TIM_Encoder_Init(&Encoder, &Input) != HAL_OK ||
	   HAL_TIM_Encoder_Start(&Encoder, TIM_CHANNEL_ALL) != HAL_OK)
	{
		while(1)
		{
		}
	}
	PreviousCount = (uint16_t)__HAL_TIM_GET_COUNTER(&Encoder);
}

float Feedback_ReadRPM(uint16_t LastDuty, uint32_t ElapsedMs)
{
	uint16_t Count = (uint16_t)__HAL_TIM_GET_COUNTER(&Encoder);
	int32_t Delta = (uint16_t)(Count - PreviousCount);

	(void)LastDuty;
	PreviousCount = Count;
	/* 相邻样本的计数差绝对值须小于 32768，可跨越计数器零点。 */
	if(Delta >= 32768)
	{
		Delta -= 65536;
	}
	return Delta * 60000.0f / ENCODER_COUNTS_PER_REV / ElapsedMs;
}

#else

static float ModelRPM;

void Feedback_Init(void)
{
	ModelRPM = 0.0f;
}

float Feedback_ReadRPM(uint16_t LastDuty, uint32_t ElapsedMs)
{
	float SteadyRPM = LastDuty * MODEL_FULL_RPM / 1000.0f;

	/* 一阶惯性模型。停机后反馈自然衰减，不冒充实测速度。 */
	ModelRPM += (SteadyRPM - ModelRPM) * ElapsedMs / (MODEL_TIME_MS + ElapsedMs);
	return ModelRPM;
}
#endif
