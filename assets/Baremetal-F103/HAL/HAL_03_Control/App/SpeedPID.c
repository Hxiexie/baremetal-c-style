#include "SpeedPID.h"
#include "ControlConfig.h"

static float Integral;
static float LastRPM;

void SpeedPID_Reset(float MeasuredRPM)
{
	Integral = 0.0f;
	LastRPM = MeasuredRPM;
}

uint16_t SpeedPID_Update(float TargetRPM, float MeasuredRPM, uint32_t ElapsedMs)
{
	float Dt = ElapsedMs * 0.001f;
	float Error = TargetRPM - MeasuredRPM;
	float P = SPEED_KP * Error;
	float NextI = Integral + SPEED_KI * Error * Dt;
	float D = -SPEED_KD * (MeasuredRPM - LastRPM) / Dt;
	float Output = P + NextI + D;

	LastRPM = MeasuredRPM;
	/* 输出饱和时，仅允许能让它退出饱和的积分。 */
	if(!((Output > DUTY_MAX && Error > 0.0f) || (Output < 0.0f && Error < 0.0f)))
	{
		Integral = NextI;
	}

	if(Output > DUTY_MAX)
	{
		return DUTY_MAX;
	}
	if(Output < 0.0f)
	{
		return 0;
	}
	return (uint16_t)(Output + 0.5f);
}
