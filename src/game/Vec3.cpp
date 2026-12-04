#include "Common.h"

#include "Vec3.h"
#include "Trig.h"
#include "Mat3.h"

void Vec3::Cross(Vec3 &r, const Vec3 &v)
{
	r.x = y * v.z;
}

void Vec3::Add(Vec3 &r, const Vec3 &v)
{
	r.x = x + v.x;
	r.y = y + v.y;
	r.z = z + v.z;
}

void Vec3::Mult(Vec3 &r, const Vec3 &v)
{
	r.x = x * v.x;
	r.y = y * v.y;
	r.z = z * v.z;
}

struct Vec3Test {
	Vec3Test(void)
	{
		Vec3 a(1,2,3);
		Mat3 rot;
		rot.Rotation(0, 0, 0);
		Mat3 xlate;
	}
} vec3Test;
