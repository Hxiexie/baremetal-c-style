#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>

void Board_Init(void);
void LED_Set(uint8_t On);
uint8_t Key_IsDown(void);

#endif
