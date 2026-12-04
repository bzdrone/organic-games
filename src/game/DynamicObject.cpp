#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "DynamicObject.h"
#include "Storage.h"

DynamicObject::DynamicObject(void)
{
}

void DynamicObject::Init(Dist x, Dist y)
{
	Object::Init(x, y);
	vel = Vec2(0, 0);
}

void DynamicObject::Save(void)
{
	Object::Save();
	StoreData(vel);
}

void DynamicObject::Load(void)
{
	Object::Load();
	StoreData(vel);
}
