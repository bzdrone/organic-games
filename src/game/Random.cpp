#include "Common.h"
#include "Random.h"
#include "Clock.h"

/*
 this module should have an initilization function. should the main app init call this init function?
 should the library as a whole have an init function? if so how do you prevent lib modules that are not
 used from being linked in?
*/

float Rand(void)
{
	static bool first = true;
	if (first)
	{
		first = false;
		srand((unsigned int)Clock::GetTime());
	}
	int n = rand();
	float ratio = (float)n / RAND_MAX;
	return ratio;
}
