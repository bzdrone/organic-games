#ifndef TRIG_H
#define TRIG_H

extern const Angle PI;
extern const Angle rad2Deg;
extern const Angle deg2Rad;

inline Angle Rad2Deg(Angle v)
{
	return v * rad2Deg;
}

inline Angle Deg2Rad(Angle v)
{
	return v * deg2Rad;
}

Dist Sin(Angle angle);
Dist Cos(Angle angle);
Dist Sqrt(Dist v);
Dist LogN(Dist n);

#endif
