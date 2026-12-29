#ifndef FEEDBACK_H
#define FEEDBACK_H

#include <stdint.h>

void Feedback_Init(void);
float Feedback_ReadRPM(uint16_t LastDuty, uint32_t ElapsedMs);

#endif
