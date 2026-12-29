#include "Serial.h"
#include "SerialPort.h"
#include <string.h>

#define RX_SIZE     64U
#define TX_SIZE    256U

volatile SerialStats_t SerialStats;

/* 接收由中断写、前台读。发送只在前台进行。各保留一格区分空和满。 */
static volatile uint8_t Rx[RX_SIZE];
static volatile uint16_t RxRead;
static volatile uint16_t RxWrite;
static uint8_t Tx[TX_SIZE];
static uint16_t TxRead;
static uint16_t TxWrite;

void Serial_PushFromIRQ(uint8_t Byte)
{
	uint16_t Next = (RxWrite + 1U) % RX_SIZE;

	if(Next == RxRead)
	{
		SerialStats.RxDropped++;
		return;
	}
	Rx[RxWrite] = Byte;
	RxWrite = Next;
}

uint8_t Serial_Pop(uint8_t *Byte)
{
	if(RxRead == RxWrite)
	{
		return 0;
	}
	*Byte = Rx[RxRead];
	RxRead = (RxRead + 1U) % RX_SIZE;
	return 1;
}

uint8_t Serial_Send(const char *Text)
{
	uint16_t Free = (TxRead + TX_SIZE - TxWrite - 1U) % TX_SIZE;

	if(strlen(Text) > Free)
	{
		SerialStats.TxDropped++;
		return 0;
	}
	while(*Text != 0)
	{
		Tx[TxWrite] = (uint8_t)*Text++;
		TxWrite = (TxWrite + 1U) % TX_SIZE;
	}
	return 1;
}

void Serial_ProcessTx(void)
{
	if(TxRead != TxWrite && SerialPort_TryWrite(Tx[TxRead]))
	{
		TxRead = (TxRead + 1U) % TX_SIZE;
	}
}
