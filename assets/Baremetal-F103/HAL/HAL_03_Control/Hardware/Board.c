#include "stm32f1xx_hal.h"
#include "Board.h"

/* PC13 低电平点亮。先置高，再切换输出模式。 */
void Board_Init(void)
{
	GPIO_InitTypeDef Pin = {0};

	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
	Pin.Pin = GPIO_PIN_13;
	Pin.Mode = GPIO_MODE_OUTPUT_PP;
	Pin.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOC, &Pin);

	Pin.Pin = GPIO_PIN_1;
	Pin.Mode = GPIO_MODE_INPUT;
	Pin.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOB, &Pin);
}

void LED_Set(uint8_t On)
{
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, On ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

uint8_t Key_IsDown(void)
{
	return HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1) == GPIO_PIN_RESET;
}
