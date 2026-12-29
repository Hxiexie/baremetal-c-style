#include "stm32f10x.h"
#include "Board.h"

/* PC13 低电平点亮。先置高，再切换输出模式。 */
void Board_Init(void)
{
	GPIO_InitTypeDef Pin;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC, ENABLE);
	GPIO_SetBits(GPIOC, GPIO_Pin_13);
	Pin.GPIO_Pin = GPIO_Pin_13;
	Pin.GPIO_Mode = GPIO_Mode_Out_PP;
	Pin.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_Init(GPIOC, &Pin);

	Pin.GPIO_Pin = GPIO_Pin_1;
	Pin.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(GPIOB, &Pin);
}

void LED_Set(uint8_t On)
{
	GPIO_WriteBit(GPIOC, GPIO_Pin_13, On ? Bit_RESET : Bit_SET);
}

uint8_t Key_IsDown(void)
{
	return GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == Bit_RESET;
}
