#include "Clock.h"
#include "Board.h"
#include "Key.h"
#include "Sensor.h"
#include "Serial.h"
#include "Monitor.h"

#define KEY_PERIOD_MS        5U
#define SAMPLE_PERIOD_MS    20U
#define REPORT_PERIOD_MS   200U
#define BLINK_PERIOD_MS    500U

int main(void)
{
	uint32_t Now;
	uint32_t KeyTime;
	uint32_t SampleTime;
	uint32_t ReportTime;
	uint32_t BlinkTime;
	uint8_t LightOn = 0;

	Clock_Init();
	Board_Init();
	Key_Init();
	Serial_Init();
	Sensor_Init();

	Now = Tick_GetMs();
	KeyTime = Now;
	SampleTime = Now;
	ReportTime = Now;
	BlinkTime = Now;

	while(1)
	{
		Now = Tick_GetMs();

		if(Now - SampleTime >= SAMPLE_PERIOD_MS)
		{
			SampleTime = Now;
			Monitor_Sample();
		}

		if(Now - KeyTime >= KEY_PERIOD_MS)
		{
			KeyTime = Now;
			if(Key_Pressed(Now))
			{
				Monitor_Toggle();
			}
		}

		Monitor_Command();
		if(Now - ReportTime >= REPORT_PERIOD_MS)
		{
			ReportTime = Now;
			Monitor_Report();
		}

		if(Now - BlinkTime >= BLINK_PERIOD_MS)
		{
			BlinkTime = Now;
			LightOn = !LightOn;
			LED_Set(LightOn);
		}

		Serial_ProcessTx();
	}
}
