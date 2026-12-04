#include "Common.h"
#include "Random.h"
#include "Clock.h"

float Rand(void)
{
	static bool first = true;
	if (first)
	{
		first = false;
		srand(Clock::GetTime());
	}
	int n = rand();
	float ratio = (float)n / RAND_MAX;
	return ratio;
}
