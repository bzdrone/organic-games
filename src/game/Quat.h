#ifndef QUAT_H
#define QUAT_H

#include "Vec3.h"

class Mat3;

class Quat {
public:
	Vec3 A;
	Angle theta;
	Dist x, y, z, w;

	Quat(const Mat3 &mat);
};

#endif
