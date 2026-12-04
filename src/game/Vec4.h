#ifndef VEC4_H
#define VEC4_H

class Vec4 {
public:
	Dist x;
	Dist y;
	Dist z;
	Dist w;

	Vec4(void)
	{
	}

	Vec4(Dist x0, Dist y0, Dist z0, Dist w0)
		: x(x0), y(y0), z(z0), w(w0)
	{
	}

};

#endif
