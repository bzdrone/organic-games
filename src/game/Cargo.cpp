#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "StaticObject.h"
#include "World.h"

class Cargo : public StaticObject {
public:
	Cargo(void);
	virtual void Cargo::Init(Dist x, Dist y);
	virtual void GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1);
};

Object *CreateCargo(void)
{
	return new Cargo();
}

Cargo::Cargo(void)
{
	classId = 'CRGO';
	spriteName = "cargo";
}

void Cargo::Init(Dist x, Dist y)
{
	StaticObject::Init(x, y);
	clsnType = Collision::CT_RECT;
}

void Cargo::GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1)
{
	Dist width = Dist(3);
	Dist height = Dist(3);
	x0 = pos.x - width / 2;
	y0 = pos.y;
	x1 = x0 + width;
	y1 = y0 + height;
}
