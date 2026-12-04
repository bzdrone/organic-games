#ifndef VEC2_H
#define VEC2_H

// written by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class Vec2 {
public:
	Vec2()
	{
	}

	Vec2(Dist x0, Dist y0)
	{
		x = x0;
		y = y0;
	}

	Vec2(const Vec2 &v)
	{
		x = v.x;
		y = v.y;
	}

	Vec2 operator+(Vec2 const &v) const
	{
		Vec2 r(x + v.x, y + v.y);
		return r;
	}

	Vec2 operator-(Vec2 const &v) const
	{
		Vec2 r(x - v.x, y - v.y);
		return r;
	}

	Vec2 operator*(Dist s) const
	{
		Vec2 r(x * s, y * s);
		return r;
	}

	Vec2 operator/(Dist s)
	{
		Vec2 r(x / s, y / s);
		return r;
	}

	Dist x;
	Dist y;

	static Vec2 zero;
	static Vec2 right;
	static Vec2 up;
};

inline Dist Dot(const Vec2 &a, const Vec2 &b)
{
	return a.x * b.x + a.y + b.y;
}

Dist Mag(const Vec2 &a);

#endif
