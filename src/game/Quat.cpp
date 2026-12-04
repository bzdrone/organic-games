#include "Common.h"

#include "Quat.h"
#include "Hooks.h"

static void Test(void)
{
}

struct QuatTest {
	QuatTest()
	{
		AddHook(HT_INIT, Test, HS_ANY);
	}
} quatTest;
