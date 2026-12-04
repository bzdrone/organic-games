#ifndef VEC3_H
#define VEC3_H

// written by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Trig.h"
#include "Vec2.h"
#include "Vec4.h"

class Vec3 {
public:
	Dist x;
	Dist y;
	Dist z;

	Vec3(void)
	{
	}

	Vec3(Dist x0, Dist y0, Dist z0)
		: x(x0), y(y0), z(z0)
	{
	}

	Vec3(const Vec4 &v)
		: x(v.x), y(v.y), z(v.z)
	{
	}

	Vec3 &operator+=(const Vec3 &v)
	{
		x += v.x;
		y += v.y;
		z += v.z;
		return *this;
	}

	Vec3 &operator/=(Dist v)
	{
		x /= v;
		y /= v;
		z /= v;
		return *this;
	}

	Vec3 &operator*=(Dist v)
	{
		x *= v;
		y *= v;
		z *= v;
	}

	Dist Dot(const Vec3 &v)
	{
		return x * v.x + y * v.y + z * v.z;
	}

	void Cross(Vec3 &r, const Vec3 &v);
	void Add(Vec3 &r, const Vec3 &v);
	void Mult(Vec3 &r, const Vec3 &v);

	Dist Mag(void)
	{
		return Sqrt(x*x + y*y + z*z);
	}

	void Norm(Vec3 &r)
	{
		r = *this;
		r *= (1 / Mag());
	}
};

#endif
