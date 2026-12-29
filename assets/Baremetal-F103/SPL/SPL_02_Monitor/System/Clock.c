#include "stm32f10x.h"
#include "InterruptConfig.h"
#include "Clock.h"

static volatile uint32_t TickMs;

void Clock_Init(void)
{
	/* Start 中的 SystemInit 已用 8 MHz HSE 配置 72 MHz。 */
	SystemCoreClockUpdate();
	if(SystemCoreClock != 72000000U)
	{
		/* 晶振启动失败时不启用依赖 72 MHz 的外设。 */
		while(1)
		{
		}
	}

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	SysTick_Config(SystemCoreClock / 1000U);
	NVIC_SetPriority(SysTick_IRQn, IRQ_PRIO_TICK);
}

void SysTick_Handler(void)
{
	TickMs++;
}

uint32_t Tick_GetMs(void)
{
	return TickMs;
}
