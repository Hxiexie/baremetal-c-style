#include "Clock.h"
#include "Board.h"
#include "Key.h"

int main(void)
{
	uint8_t LightOn = 0;

	Clock_Init();
	Board_Init();
	Key_Init();

	while(1)
	{
		if(Key_Pressed(Tick_GetMs()))
		{
			LightOn = !LightOn;
			LED_Set(LightOn);
		}
	}
}
