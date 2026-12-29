#include "Clock.h"
#include "Board.h"
#include "Key.h"
#include "Serial.h"
#include "Drive.h"
#include "Feedback.h"
#include "Control.h"
#include "ControlConfig.h"

#define KEY_PERIOD_MS       5U
#define REPORT_PERIOD_MS  100U

int main(void)
{
	uint32_t Now;
	uint32_t ControlTime;
	uint32_t KeyTime;
	uint32_t ReportTime;
	uint32_t ElapsedMs;

	Clock_Init();
	Board_Init();
	Key_Init();
	Drive_Init();
	Feedback_Init();
	Serial_Init();

	Now = Tick_GetMs();
	ControlTime = Now;
	KeyTime = Now;
	ReportTime = Now;

	while(1)
	{
		Now = Tick_GetMs();
		if(Now - KeyTime >= KEY_PERIOD_MS)
		{
			KeyTime = Now;
			if(Key_Pressed(Now))
			{
				Control_Toggle(Now);
			}
		}

		Control_Command(Now);
		ElapsedMs = Now - ControlTime;
		if(ElapsedMs >= CONTROL_PERIOD_MS)
		{
			/* 只计算一次，使用实际间隔，跳过已经错过的采样点。 */
			ControlTime = Now;
			Control_Process(Now, ElapsedMs);
		}

		if(Now - ReportTime >= REPORT_PERIOD_MS)
		{
			ReportTime = Now;
			Control_Report();
		}

		Serial_ProcessTx();
	}
}
