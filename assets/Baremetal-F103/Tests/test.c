/* 主机端替代时钟与外设。应用、按键消抖、队列、控制算法直接编译固件源码。 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define main FirmwareMain
#include "main.c"
#undef main

static uint32_t Step;
static uint8_t Light;
static unsigned Transitions;
static uint8_t Button = 1;
static const uint32_t Origin = UINT32_MAX - 90U;

void Clock_Init(void) {}
void Board_Init(void) {}
uint8_t Key_IsDown(void) { return Button; }

void LED_Set(uint8_t On)
{
	if(Light != On)
	{
		Transitions++;
	}
	Light = On;
}

#if EXAMPLE > 1
#include "SerialPort.h"
static char Sent[16384];
static size_t Used;
void Serial_Init(void) {}
uint8_t SerialPort_TryWrite(uint8_t Byte)
{
	assert(Used + 1 < sizeof(Sent));
	Sent[Used++] = (char)Byte;
	Sent[Used] = 0;
	return 1;
}

static void CheckQueues(void)
{
	uint8_t i;
	uint8_t Byte;
	char Big[256];

	for(i = 0; i < 64; i++)
	{
		Serial_PushFromIRQ(i);
	}
	assert(SerialStats.RxDropped == 1);
	for(i = 0; i < 63; i++)
	{
		assert(Serial_Pop(&Byte) && Byte == i);
	}
	assert(!Serial_Pop(&Byte));
	memset(Big, 'A', sizeof(Big) - 1);
	Big[255] = 0;
	assert(Serial_Send(Big));
	assert(!Serial_Send("B"));
	assert(SerialStats.TxDropped == 1);
	for(i = 0; i < 255; i++)
	{
		Serial_ProcessTx();
	}
	assert(strcmp(Sent, Big) == 0);
	Used = 0;
	Sent[0] = 0;
}
#endif

#if EXAMPLE == 2
static unsigned Samples;

void Sensor_Init(void) {}
uint8_t Sensor_Read(uint16_t *Value)
{
	Samples++;
	*Value = 2048;
	return 1;
}
#elif EXAMPLE == 3
static uint16_t PWM;
static uint32_t ExtraMs;
void Drive_Init(void) { PWM = 0; }
void Drive_SetDuty(uint16_t Value)
{
	assert(Value <= DUTY_MAX);
	PWM = Value;
}
#endif

uint32_t Tick_GetMs(void)
{
	uint32_t T = Step++;
	Button = T < 30;

#if EXAMPLE == 1
	/* 复位时按住，松开后抖动，长按，再次按下。 */
	if(T == 70 || (T >= 80 && T < 300) || T >= 360)
	{
		Button = 1;
	}
	if(T == 100)
	{
		assert(Transitions == 0);
	}
	if(T == 101 || T == 350)
	{
		assert(Transitions == 1 && Light);
	}
	if(T == 400)
	{
		assert(Transitions == 2 && !Light);
		puts("PASS held-at-boot, bounce, hold, second press, tick wrap");
		exit(0);
	}
#elif EXAMPLE == 2
	if(T == 1 || T == 80)
	{
		Serial_PushFromIRQ('?');
	}
	if(T == 60)
	{
		Serial_PushFromIRQ('0');
	}
	if(T == 350)
	{
		assert(strstr(Sent, "ADC NOT READY\r\n"));
		assert(strstr(Sent, "STREAM OFF\r\n"));
		assert(strstr(Sent, "ADC=2048 MV=1650 STREAM=0\r\n"));
		assert(!strstr(Sent, "STREAM=1"));
	}
	if(T >= 400 && T < 470)
	{
		Button = 1;
	}
	if(T == 1070)
	{
		assert(strstr(Sent, "STREAM ON\r\n"));
		assert(strstr(Sent, "ADC=2048 MV=1650 STREAM=1\r\n"));
		assert(Samples == 53 && Transitions == 2);
		puts("PASS queues, ADC timing, stream commands, key, heartbeat, tick wrap");
		exit(0);
	}
#else
	if(T == 60 || T == 65 || T == 4300 || T == 4500 || T == 4640)
	{
		Serial_PushFromIRQ('G');
	}
	if(T == 60)
	{
		assert(PWM == 0 && !Light);
	}
	if(T == 150)
	{
		assert(Light && PWM > 0 && strstr(Sent, "BUSY\r\n"));
	}
	if(T == 2040)
	{
		assert(PWM >= 285 && PWM <= 315);
		assert(strstr(Sent, "SIM LOW REF=300"));
	}
	if(T == 4050)
	{
		assert(PWM >= 585 && PWM <= 615);
		assert(strstr(Sent, "SIM HIGH REF=600"));
	}
	if(T == 4200)
	{
		assert(!Light && PWM == 0 && strstr(Sent, "DONE\r\n"));
	}
	if(T == 4350 || T == 4700)
	{
		Serial_PushFromIRQ('X');
	}
	if(T == 4351)
	{
		assert(!Light && PWM == 0);
	}
	if(T == 4550)
	{
		ExtraMs = 45;
	}
	if(T == 4690)
	{
		assert(!Light && PWM == 0 && strstr(Sent, "FAULT TIMING\r\n"));
		assert(strstr(Sent, "FAULT SEND X\r\n"));
	}
	if(T == 4800)
	{
		Serial_PushFromIRQ('G');
	}
	if(T == 4870)
	{
		assert(Light && PWM > 0);
		puts("PASS queues, idle, start, busy, PID steps, done, stop, overrun, reset, wrap");
		exit(0);
	}
	return Origin + T + ExtraMs;
#endif
	return Origin + T;
}

int main(void)
{
#if EXAMPLE > 1
	CheckQueues();
#endif
	return FirmwareMain();
}
