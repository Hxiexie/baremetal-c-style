#ifndef CONTROL_H
#define CONTROL_H

#include <stdint.h>

void Control_Toggle(uint32_t Now);
void Control_Command(uint32_t Now);
void Control_Process(uint32_t Now, uint32_t ElapsedMs);
void Control_Report(void);

#endif
