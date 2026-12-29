#include "Feedback.h"
#include "ControlConfig.h"

#if USE_ENCODER
#include "stm32f10x.h"

static uint16_t PreviousCount;

void Feedback_Init(void)
{
	GPIO_InitTypeDef Pin;
	TIM_TimeBaseInitTypeDef Timer;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	Pin.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
	Pin.GPIO_Mode = GPIO_Mode_IPU;
	Pin.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_Init(GPIOA, &Pin);

	TIM_TimeBaseStructInit(&Timer);
	Timer.TIM_Period = 65535U;
	TIM_TimeBaseInit(TIM3, &Timer);
	TIM_EncoderInterfaceConfig(TIM3, TIM_EncoderMode_TI12,
	                           TIM_ICPolarity_Rising, TIM_ICPolarity_Rising);
	TIM_Cmd(TIM3, ENABLE);
	PreviousCount = TIM_GetCounter(TIM3);
}

float Feedback_ReadRPM(uint16_t LastDuty, uint32_t ElapsedMs)
{
	uint16_t Count = TIM_GetCounter(TIM3);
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
