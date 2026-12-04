#include "Common.h"

#include "Trig.h"

const Angle PI = (Angle)3.14159;
const Angle rad2Deg = (Angle)180 / PI;
const Angle deg2Rad = PI / (Angle)180;

static float chop(double d);

Dist Sin(Angle angle)
{
	double d = sin(angle);
	float f = chop(d);
	return f;
}

Dist Cos(Angle angle)
{
	double d = cos(angle);
	float f = chop(d);
	return f;
}

Dist Sqrt(Dist sq)
{
	double d = sqrt((double)sq);
	float f = chop(d);
	return f;
}

Dist LogN(Dist n)
{
	double d = log((double)n);
	float f = chop(d);
	return f;
}

static float chop(double d)
{
	float f = (float)d;
	return f;
}
