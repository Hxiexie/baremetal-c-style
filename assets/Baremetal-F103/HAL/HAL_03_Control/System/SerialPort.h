#ifndef SERIALPORT_H
#define SERIALPORT_H

#include <stdint.h>

uint8_t SerialPort_TryWrite(uint8_t Byte);
void Serial_PushFromIRQ(uint8_t Byte);

#endif
