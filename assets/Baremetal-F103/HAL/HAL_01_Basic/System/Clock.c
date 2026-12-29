#include "stm32f1xx_hal.h"
#include "InterruptConfig.h"
#include "Clock.h"

void Clock_Init(void)
{
	RCC_OscInitTypeDef Osc = {0};
	RCC_ClkInitTypeDef Bus = {0};

	/* HAL_Init 已设置分组 4，时基沿用 HAL 的 SysTick。 */
	HAL_Init();
	Osc.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	Osc.HSEState = RCC_HSE_ON;
	Osc.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
	Osc.PLL.PLLState = RCC_PLL_ON;
	Osc.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	Osc.PLL.PLLMUL = RCC_PLL_MUL9;
	if(HAL_RCC_OscConfig(&Osc) != HAL_OK)
	{
		/* 检查外部 8 MHz 晶振，失败时尚未启用输出。 */
		while(1)
		{
		}
	}

	Bus.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK |
	                RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
	Bus.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	Bus.AHBCLKDivider = RCC_SYSCLK_DIV1;
	Bus.APB1CLKDivider = RCC_HCLK_DIV2;
	Bus.APB2CLKDivider = RCC_HCLK_DIV1;
	if(HAL_RCC_ClockConfig(&Bus, FLASH_LATENCY_2) != HAL_OK)
	{
		while(1)
		{
		}
	}
}

void SysTick_Handler(void)
{
	HAL_IncTick();
}

uint32_t Tick_GetMs(void)
{
	return HAL_GetTick();
}
