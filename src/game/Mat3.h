#ifndef MAT3_H
#define MAT3_H

#include "Vec3.h"

class Mat3 {
public:
	Vec3 x;
	Vec3 y;
	Vec3 z;

	Mat3(void)
	{
	}

	Mat3(const Vec3 &x0, const Vec3 &y0, const Vec3 &z0)
		: x(x0), y(y0), z(z0)
	{
	}

	void Rotation(Angle dx, Angle dy, Angle dz);
};

#endif
