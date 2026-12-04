#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Collision.h"
#include "Vec2.h"
#include "Object.h"
#include "Log.h"

struct R {
	Dist x0;
	Dist y0;
	Dist x1;
	Dist y1;
};

struct P {
	Dist x;
	Dist y;
};

static Dist Clamp(Dist v, Dist v0, Dist v1)
{
	if (v < v0)
		return v0;
	if (v > v1)
		return v1;
	return v;
}

static bool RectRect(Object *o1, Object *o2)
{
	R r1;
	o1->GetRect(r1.x0, r1.y0, r1.x1, r1.y1);
	R r2;
	o2->GetRect(r2.x0, r2.y0, r2.x1, r2.y1);
	if (r1.x1 < r2.x0)
		return false;
	if (r1.x0 > r2.x1)
		return false;
	if (r1.y1 < r2.y0)
		return false;
	if (r1.y0 > r2.y1)
		return false;
	return true;
}

static Time RectRectFuture(Object *o1, Object *o2)
{
	Vec2 vel = o1->GetVel() - o2->GetVel();
	if ((vel.x == 0) && (vel.y == 0))
		return 1000;
	R r1;
	o1->GetRect(r1.x0, r1.y0, r1.x1, r1.y1);
	R r2;
	o2->GetRect(r2.x0, r2.y0, r2.x1, r2.y1);
	//
	Vec2 m1;
	m1.x = (r1.x0 + r1.x1) / 2;
	m1.y = (r1.y0 + r1.y1) / 2;
	Vec2 m2;
	m2.x = (r2.x0 + r2.x1) / 2;
	m2.y = (r2.y0 + r2.y1) / 2;
	//
	Vec2 c1;
	c1.x = Clamp(m2.x, r1.x0, r1.x1);
	c1.y = Clamp(m2.y, r1.y0, r1.y1);
	Vec2 c2;
	c2.x = Clamp(m1.x, r2.x0, r2.x1);
	c2.y = Clamp(m1.y, r2.y0, r2.y1);
	//
	Dist speed = Mag(vel);
	Vec2 dir = vel / speed;
	Vec2 diff = c2 - c1;
	Dist dist = Dot(diff, dir);
	//
	Time t = dist / speed;
	if (t < 0)
		return 1000;
	const float minStep = 1/120.0f;
	if (t < minStep)
		return minStep;
	return t;
}

bool Collision::Check(Object *obj, Collision &info)
{
	info.obj = NULL;
	info.dt = 10;
	for (int i = 0; i < Objects::count; ++i)
	{
		Object *o = Objects::Get(i);
		if (o == NULL)
			continue;
		if (o == obj)
		{
			o->Unlock();
			continue;
		}
		bool clsn = false;
		if ((obj->GetClsnType() == CT_RECT) && (o->GetClsnType() == CT_RECT))
			clsn = RectRect(obj, o);
		if (clsn)
		{
			info.obj = o;
			return true;
		}
		else
		{
			Time dt = 10;
			if ((obj->GetClsnType() == CT_RECT) && (o->GetClsnType() == CT_RECT))
				dt = RectRectFuture(obj, o);
			if (dt < info.dt)
			{
				if (info.obj)
					info.obj->Unlock();
				info.dt = dt;
				info.obj = o;
			}
			else
			{
				o->Unlock();
			}
		}
	}
	return false;
}
