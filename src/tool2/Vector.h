#ifndef _Vector_
#define _Vector_

class Vector {
public:
	Vector(void);
	Vector(float x, float y, float z);

	Vector Plus(const Vector &v);
	Vector Minus(const Vector &v);
	Vector Neg(void);
	float Dot(const Vector &v);
	Vector Cross(const Vector &v);
	Vector Normal(void);
	Vector Scale(float s);

	Vector operator+(const Vector &v)
	{
		return Plus(v);
	}
	Vector operator-(const Vector &v)
	{
		return Minus(v);
	}
	Vector operator*(float s)
	{
		return Scale(s);
	}

	float x;
	float y;
	float z;
};

#endif
