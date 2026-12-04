#ifndef _Vec2_
#define _Vec2_

class Vec2 {
public:
	Vec2()
	{
	}

	Vec2(int ix, int iy)
	{
		x = ix;
		y = iy;
	}

	int x;
	int y;

	Vec2 operator+(Vec2 const &v)
	{
		Vec2 r(x + v.x, y + v.y);
		return r;
	}

	Vec2 operator*(int s)
	{
		Vec2 r(x * s, y * s);
		return r;
	}

	Vec2 operator/(int s)
	{
		Vec2 r(x / s, y / s);
		return r;
	}
};

#endif
