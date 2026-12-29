#ifndef KEY_H
#define KEY_H

#include <stdint.h>

void Key_Init(void);

/* 每次稳定按下只返回一次 1，按住不重复触发。 */
uint8_t Key_Pressed(uint32_t NowMs);

#endif
