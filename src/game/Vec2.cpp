#include "Common.h"

#include "Vec2.h"
#include "Trig.h"

// todo - decide how to get rid of this dependency
#include "World.h"

Vec2 Vec2::zero(0, 0);
Vec2 Vec2::right(Dist(1), 0);
Vec2 Vec2::up(0, Dist(1));

Dist Mag(const Vec2 &a)
{
	Dist magSq = Dot(a, a);
	return Sqrt(magSq);
}
