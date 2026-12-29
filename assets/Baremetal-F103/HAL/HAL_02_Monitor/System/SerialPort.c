#include "stm32f1xx_hal.h"
#include "SerialPort.h"
#include "Serial.h"
#include "InterruptConfig.h"

#define SERIAL_BAUD    115200U

static UART_HandleTypeDef Port;

void Serial_Init(void)
{
	GPIO_InitTypeDef Pin = {0};

	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_USART1_CLK_ENABLE();

	Pin.Pin = GPIO_PIN_9;
	Pin.Mode = GPIO_MODE_AF_PP;
	Pin.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOA, &Pin);
	Pin.Pin = GPIO_PIN_10;
	Pin.Mode = GPIO_MODE_INPUT;
	Pin.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOA, &Pin);

	Port.Instance = USART1;
	Port.Init.BaudRate = SERIAL_BAUD;
	Port.Init.WordLength = UART_WORDLENGTH_8B;
	Port.Init.StopBits = UART_STOPBITS_1;
	Port.Init.Parity = UART_PARITY_NONE;
	Port.Init.Mode = UART_MODE_TX_RX;
	Port.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	Port.Init.OverSampling = UART_OVERSAMPLING_16;
	if(HAL_UART_Init(&Port) != HAL_OK)
	{
		while(1)
		{
		}
	}
	HAL_NVIC_SetPriority(USART1_IRQn, IRQ_PRIO_SERIAL, 0);
	HAL_NVIC_EnableIRQ(USART1_IRQn);
	__HAL_UART_ENABLE_IT(&Port, UART_IT_RXNE);
}

uint8_t SerialPort_TryWrite(uint8_t Byte)
{
	if(!__HAL_UART_GET_FLAG(&Port, UART_FLAG_TXE))
	{
		return 0;
	}
	Port.Instance->DR = Byte;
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
