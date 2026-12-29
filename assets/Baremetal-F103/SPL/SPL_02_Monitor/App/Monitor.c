#include <stdio.h>
#include "Monitor.h"
#include "Sensor.h"
#include "Serial.h"

#define ADC_REFERENCE_MV    3300U
#define ADC_FULL_SCALE      4095U

static uint8_t StreamOn = 1;
static uint8_t SampleValid;
static uint16_t Raw;
static uint32_t VoltageMv;

void Monitor_Sample(void)
{
	SampleValid = Sensor_Read(&Raw);
	if(SampleValid)
	{
		VoltageMv = (Raw * ADC_REFERENCE_MV + ADC_FULL_SCALE / 2U) / ADC_FULL_SCALE;
	}
}

static void SendSample(void)
{
	char Line[64];

	if(!SampleValid)
	{
		Serial_Send("ADC NOT READY\r\n");
		return;
	}

	sprintf(Line, "ADC=%u MV=%lu STREAM=%u\r\n", (unsigned)Raw,
	        (unsigned long)VoltageMv, (unsigned)StreamOn);
	Serial_Send(Line);
}

static void SetStream(uint8_t On)
{
	StreamOn = On;
	Serial_Send(On ? "STREAM ON\r\n" : "STREAM OFF\r\n");
}

void Monitor_Toggle(void)
{
	SetStream(!StreamOn);
}

/* 每轮取一个字符，不等下一字节。问号不改变自动上报开关。 */
void Monitor_Command(void)
{
	uint8_t Cmd;

	if(!Serial_Pop(&Cmd))
	{
		return;
	}

	switch(Cmd)
	{
		case '?':
			SendSample();
			break;

		case '1':
		case '0':
			SetStream(Cmd == '1');
			break;

		case '\r':
		case '\n':
			break;

		default:
			Serial_Send("ERR CMD\r\n");
			break;
	}
}

void Monitor_Report(void)
{
	if(StreamOn)
	{
		SendSample();
	}
}
