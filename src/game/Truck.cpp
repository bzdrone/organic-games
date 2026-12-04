#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "DynamicObject.h"
#include "Sprite.h"
#include "Camera.h"
#include "World.h"
#include "Team.h"
#include "Video.h"

class Truck : public DynamicObject {
public:
	Truck(void)
	{
		classId = 'TRUK';
		Set(sId, Sprite::Alloc("truck"));
	}

	~Truck()
	{
		Sprite::Free("truck");
	}

	void Init(Dist x, Dist y)
	{
		DynamicObject::Init(x, y);
		Set(clsnType, Collision::CT_RECT);
		Set(hitPoints, 200);
	}

	virtual void Move(void)
	{
		// see if we hit something
		Collision info;
		if (Collision::Check(this, info))
		{
			Object *hit = info.obj;
			if (hit != NULL)
			{
				if (hit->GetClassId() == 'BASE')
				{
					if (hit->GetTeam() != team)
					{
						hit->Hit(10000, this);
					}
				}
			}
		}
		Vec2 vel;
		if (team == 1)
			vel = Vec2(4, 0);
		else if (team == 2)
			vel = Vec2(-4, 0);
		else
		{
			// this shouldnt happen
			vel = Vec2(0, 2);
		}
		// move
		Time dt = world->GetDelta();
		Vec2 diff = vel * dt;
		pos = pos + diff;
	}

	virtual void Draw(void)
	{
		Vec2 sPos = camera->Transform(pos);
		video->DrawSprite(sId, (int)sPos.x, (int)sPos.y, true);
	}

	void GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1)
	{
		Dist width = Dist(7);
		Dist height = Dist(5);
		x0 = pos.x - width / 2;
		y0 = pos.y;
		x1 = x0 + width;
		y1 = y0 + height;
	}

	int sId;
};

Object *CreateTruck(void)
{
	return new Truck();
}
