#include "Common.h"
#include "Collision.h"
#include "Vec2.h"
#include "Object.h"
#include "Log.h"

struct R {
	int x0;
	int y0;
	int x1;
	int y1;
};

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

bool Collision::Check(Object *obj, Collision &info)
{
	for (int i = 0; i < MAX_OBJECTS; ++i)
	{
		Object *o = Object::objects[i];
		if (o == NULL)
			continue;
		if (o == obj)
			continue;
		bool clsn = false;
		if ((obj->collisionType == CT_RECT) && (o->collisionType == CT_RECT))
			clsn = RectRect(obj, o);
		if (clsn)
		{
			info.hit = o;
			return true;
		}
	}
	return false;
}
