#include "stm32f10x.h"
#include "Drive.h"

/* TIM2 时钟 72 MHz，3600 个计数对应 20 kHz。上电比较值为 0。 */
#define PWM_COUNTS    3600U

void Drive_Init(void)
{
	TIM_TimeBaseInitTypeDef Timer;
	TIM_OCInitTypeDef Out;
	GPIO_InitTypeDef Pin;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	TIM_TimeBaseStructInit(&Timer);
	Timer.TIM_Period = PWM_COUNTS - 1U;
	TIM_TimeBaseInit(TIM2, &Timer);
	TIM_OCStructInit(&Out);
	Out.TIM_OCMode = TIM_OCMode_PWM1;
	Out.TIM_OutputState = TIM_OutputState_Enable;
	Out.TIM_Pulse = 0;
	TIM_OC1Init(TIM2, &Out);
	TIM_OC1PreloadConfig(TIM2, TIM_OCPreload_Enable);
	TIM_Cmd(TIM2, ENABLE);

	Pin.GPIO_Pin = GPIO_Pin_0;
	Pin.GPIO_Speed = GPIO_Speed_50MHz;
	Pin.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &Pin);
}

void Drive_SetDuty(uint16_t Permille)
{
	TIM_SetCompare1(TIM2, (uint16_t)(Permille * PWM_COUNTS / 1000U));
}
