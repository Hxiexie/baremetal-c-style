#ifndef SENSOR_H
#define SENSOR_H

#include <stdint.h>

void Sensor_Init(void);
/* 连续转换模式，尚无可用样本时返回 0。 */
uint8_t Sensor_Read(uint16_t *Value);

#endif
