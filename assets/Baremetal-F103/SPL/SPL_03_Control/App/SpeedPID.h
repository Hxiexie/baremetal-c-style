#ifndef SPEEDPID_H
#define SPEEDPID_H

#include <stdint.h>

void SpeedPID_Reset(float MeasuredRPM);
uint16_t SpeedPID_Update(float TargetRPM, float MeasuredRPM, uint32_t ElapsedMs);

#endif
