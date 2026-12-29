#ifndef SERIAL_H
#define SERIAL_H

#include <stdint.h>

typedef struct
{
	uint32_t RxErrors;
	uint32_t RxDropped;
	uint32_t TxDropped;
} SerialStats_t;

extern volatile SerialStats_t SerialStats;

void Serial_Init(void);
uint8_t Serial_Pop(uint8_t *Byte);
/* 仅主循环调用。空间不足时整行拒收、计数并返回 0。 */
uint8_t Serial_Send(const char *Text);
void Serial_ProcessTx(void);

#endif
