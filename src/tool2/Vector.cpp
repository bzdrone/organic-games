#include "Common.h"
#include "Vector.h"

Vector::Vector(void)
{
	x = 0;
	y = 0;
	z = 0;
}

Vector::Vector(float xx, float yy, float zz)
{
	x = xx;
	y = yy;
	z = zz;
}

float Vector::Dot(const Vector &v)
{
	float r = x * v.x + y * v.y + z * v.z;
	return r;
}

Vector Vector::Plus(const Vector &v)
{
	Vector r(x + v.x, y + v.y, z + v.z);
	return r;
}

Vector Vector::Minus(const Vector &v)
{
	Vector r(x - v.x, y - v.y, z - v.z);
	return r;
}

Vector Vector::Scale(float s)
{
	Vector r(x * s, y * s, z * s);
	return r;
}

Vector Vector::Normal(void)
{
	float dSq = Dot(*this);
	if (dSq == 0)
		dSq = 0.000001f;
	float invSqrt = 1.0f / (float)sqrt(dSq);
	return Scale(invSqrt);
}
