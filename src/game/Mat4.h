#ifndef MAT4_H
#define MAT4_H

#include "Vec4.h"
#include "Vec3.h"

class Mat4 {
public:
	Vec4 x;
	Vec4 y;
	Vec4 z;
	Vec4 w;

	Mat4(void)
	{
	}

	void Identity(void);
	void RotX(Angle t);
	void RotY(Angle t);
	void RotZ(Angle t);
	void Translation(Dist dx, Dist dy, Dist dz);
	void Scaling(Dist s);
	void Perspective(Dist d);
	void Transform(Vec3 &r, const Vec3 &v);
	void Transform(Vec4 &r, const Vec4 &v);
};

#endif
