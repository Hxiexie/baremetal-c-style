#ifndef DRIVE_H
#define DRIVE_H

#include <stdint.h>

void Drive_Init(void);
/* 0 到 1000 对应 0 到 100% 的 PWM 指令。 */
void Drive_SetDuty(uint16_t Permille);

#endif
