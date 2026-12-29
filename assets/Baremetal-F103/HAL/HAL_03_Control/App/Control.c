#include <stdio.h>
#include "Control.h"
#include "ControlConfig.h"
#include "Feedback.h"
#include "Drive.h"
#include "SpeedPID.h"
#include "Serial.h"
#include "Board.h"

typedef enum
{
	STOPPED,
	LOW_SPEED,
	HIGH_SPEED,
	TIMING_FAULT
} RunState_t;

static RunState_t State;
static uint32_t StartMs;
static uint16_t TargetRPM;
static float MeasuredRPM;
static uint16_t Duty;

static void Stop(RunState_t NextState, const char *Message)
{
	Duty = 0;
	Drive_SetDuty(0);
	TargetRPM = 0;
	State = NextState;
	LED_Set(0);
	Serial_Send(Message);
}

static void Start(uint32_t Now)
{
	if(State != STOPPED)
	{
		Serial_Send(State == TIMING_FAULT ? "FAULT SEND X\r\n" : "BUSY\r\n");
		return;
	}

	SpeedPID_Reset(MeasuredRPM);
	StartMs = Now;
	State = LOW_SPEED;
	TargetRPM = LOW_SPEED_RPM;
	LED_Set(1);
	Serial_Send("START\r\n");
}

void Control_Toggle(uint32_t Now)
{
	if(State == STOPPED)
	{
		Start(Now);
	}
	else
	{
		Stop(STOPPED, "STOP\r\n");
	}
}

void Control_Process(uint32_t Now, uint32_t ElapsedMs)
{
	uint32_t RunMs = Now - StartMs;

	MeasuredRPM = Feedback_ReadRPM(Duty, ElapsedMs);
	if(State == STOPPED || State == TIMING_FAULT)
	{
		return;
	}

	if(ElapsedMs > CONTROL_MAX_GAP_MS)
	{
		Stop(TIMING_FAULT, "FAULT TIMING\r\n");
		return;
	}

	if(RunMs >= LOW_STAGE_MS + HIGH_STAGE_MS)
	{
		Stop(STOPPED, "DONE\r\n");
		return;
	}
	if(State == LOW_SPEED && RunMs >= LOW_STAGE_MS)
	{
		State = HIGH_SPEED;
		TargetRPM = HIGH_SPEED_RPM;
	}

	Duty = SpeedPID_Update(TargetRPM, MeasuredRPM, ElapsedMs);
	Drive_SetDuty(Duty);
}

void Control_Report(void)
{
	static const char *const Names[] = {"IDLE", "LOW", "HIGH", "FAULT"};
	char Line[80];

	sprintf(Line, "%s %s REF=%u RPM=%ld PWM=%u\r\n",
	        USE_ENCODER ? "ENC" : "SIM", Names[State], (unsigned)TargetRPM,
	        (long)MeasuredRPM, (unsigned)Duty);
	Serial_Send(Line);
}

void Control_Command(uint32_t Now)
{
	uint8_t Cmd;

	if(!Serial_Pop(&Cmd))
	{
		return;
	}
	switch(Cmd)
	{
		case 'G':
			Start(Now);
			break;

		case 'X':
			Stop(STOPPED, "STOP\r\n");
			break;

		case '?':
			Control_Report();
			break;

		case '\r':
		case '\n':
			break;

		default:
			Serial_Send("ERR CMD\r\n");
			break;
	}
}
