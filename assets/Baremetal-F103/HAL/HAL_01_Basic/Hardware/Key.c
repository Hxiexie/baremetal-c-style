#include "Key.h"
#include "Board.h"

#define KEY_STABLE_MS       20U

static uint8_t Sample;
static uint8_t Stable;

void Key_Init(void)
{
	/* 上电已按住时先等松开，不把复位当成一次按键。 */
	Sample = Key_IsDown();
	Stable = Sample;
}

uint8_t Key_Pressed(uint32_t NowMs)
{
	static uint32_t ChangeMs;
	uint8_t Down = Key_IsDown();

	if(Down != Sample)
	{
		Sample = Down;
		ChangeMs = NowMs;
	}

	if(Sample != Stable && NowMs - ChangeMs >= KEY_STABLE_MS)
	{
		Stable = Sample;
		return Stable;
	}

	return 0;
}
