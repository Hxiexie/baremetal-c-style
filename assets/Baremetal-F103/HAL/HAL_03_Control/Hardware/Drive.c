#include "stm32f1xx_hal.h"
#include "Drive.h"

/* TIM2 时钟 72 MHz，3600 个计数对应 20 kHz。上电比较值为 0。 */
#define PWM_COUNTS    3600U

static TIM_HandleTypeDef Pwm;

void Drive_Init(void)
{
	TIM_OC_InitTypeDef Out = {0};
	GPIO_InitTypeDef Pin = {0};

	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_TIM2_CLK_ENABLE();
	Pwm.Instance = TIM2;
	Pwm.Init.Prescaler = 0;
	Pwm.Init.Period = PWM_COUNTS - 1U;
	Pwm.Init.CounterMode = TIM_COUNTERMODE_UP;
	Pwm.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	Out.OCMode = TIM_OCMODE_PWM1;
	Out.OCPolarity = TIM_OCPOLARITY_HIGH;
	Out.Pulse = 0;
	if(HAL_TIM_PWM_Init(&Pwm) != HAL_OK ||
	   HAL_TIM_PWM_ConfigChannel(&Pwm, &Out, TIM_CHANNEL_1) != HAL_OK ||
	   HAL_TIM_PWM_Start(&Pwm, TIM_CHANNEL_1) != HAL_OK)
	{
		while(1)
		{
		}
	}
	Pin.Pin = GPIO_PIN_0;
	Pin.Speed = GPIO_SPEED_FREQ_HIGH;
	Pin.Mode = GPIO_MODE_AF_PP;
	HAL_GPIO_Init(GPIOA, &Pin);
}

void Drive_SetDuty(uint16_t Permille)
{
	__HAL_TIM_SET_COMPARE(&Pwm, TIM_CHANNEL_1, Permille * PWM_COUNTS / 1000U);
}
