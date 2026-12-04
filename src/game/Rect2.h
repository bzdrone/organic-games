#ifndef RECT2_H
#define RECT2_H

#include "Vec2.h"

class Rect2 {
public:
	Rect2(void)
	{
	}

	Rect2(Dist x0, Dist y0, Dist x1, Dist y1)
	{
		p0.x = x0;
		p0.y = y0;
		p1.x = x1;
		p1.y = y1;
	}

	Vec2 p0;
	Vec2 p1;
};

#endif
