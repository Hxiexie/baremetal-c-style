#include "stm32f10x.h"
#include "SerialPort.h"
#include "Serial.h"
#include "InterruptConfig.h"

#define SERIAL_BAUD    115200U

void Serial_Init(void)
{
	GPIO_InitTypeDef Pin;
	USART_InitTypeDef Port;
	NVIC_InitTypeDef Irq;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1, ENABLE);
	Pin.GPIO_Pin = GPIO_Pin_9;
	Pin.GPIO_Mode = GPIO_Mode_AF_PP;
	Pin.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &Pin);
	Pin.GPIO_Pin = GPIO_Pin_10;
	Pin.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(GPIOA, &Pin);

	USART_StructInit(&Port);
	Port.USART_BaudRate = SERIAL_BAUD;
	USART_Init(USART1, &Port);
	Irq.NVIC_IRQChannel = USART1_IRQn;
	Irq.NVIC_IRQChannelPreemptionPriority = IRQ_PRIO_SERIAL;
	Irq.NVIC_IRQChannelSubPriority = 0;
	Irq.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&Irq);
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
	USART_Cmd(USART1, ENABLE);
}

uint8_t SerialPort_TryWrite(uint8_t Byte)
{
	if(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET)
	{
		return 0;
	}
	USART_SendData(USART1, Byte);
	return 1;
}

/* F1 先读 SR 再读 DR。此向量独占接收，不同时调用另一套接收回调。 */
void USART1_IRQHandler(void)
{
	uint32_t Status = USART1->SR;
	uint8_t Byte = (uint8_t)USART1->DR;

	if(Status & (USART_SR_ORE | USART_SR_NE | USART_SR_FE | USART_SR_PE))
	{
		SerialStats.RxErrors++;
	}
	else if(Status & USART_SR_RXNE)
	{
		Serial_PushFromIRQ(Byte);
	}
}
