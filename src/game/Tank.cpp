#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "DynamicObject.h"
#include "Sprite.h"
#include "Camera.h"
#include "World.h"
#include "Team.h"
#include "Video.h"
#include "Brain.h"
#include "Controls.h"

class Tank : public DynamicObject {
public:
	Tank(void)
	{
		classId = 'TANK';
		sLeft = Sprite::Alloc("tank_left");
		sRight = Sprite::Alloc("tank_right");
		sId = sLeft;
	}

	~Tank()
	{
		if (brain)
			delete brain;
		Sprite::Free("tank_left");
		Sprite::Free("tank_right");
	}

	void Init(Dist x, Dist y)
	{
		Object::Init(x, y);
		clsnType = Collision::CT_RECT;
		hitPoints = 600;
		brain = Brain::Create("tank");
		brain->Init(this);
		bulletReady = 0;
	}

	Controls *GetControls(void)
	{
		return &controls;
	}

	virtual void Think(void)
	{
		brain->Think();
	}

	virtual void Move(void)
	{
		// see if we left the world
		if (
			(pos.x < world->bounds.p0.x) ||
			(pos.x > world->bounds.p1.x)
			)
		{
			Object::Destroy(this);
			return;
		}
		if (controls.fire)
			FireBullet();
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
		if (controls.right)
		{
			vel = Vec2(4, 0);
			sId = sRight;
			dir = Vec2::right;
		}
		else if (controls.left)
		{
			vel = Vec2(-4, 0);
			sId = sLeft;
			dir = Vec2::right * -1;
		}
		else
		{
			vel = Vec2(0, 0);
		}
		// move
		Time dt = world->GetDelta();
		Vec2 diff = vel * dt;
		pos = pos + diff;
	}

	void FireBullet(void)
	{
		Time thisTime = world->GetTime();
		if (thisTime >= bulletReady)
		{
			bulletReady = thisTime + MS2T(300);
			DynamicObject *bullet = (DynamicObject *)Object::Create("bullet");
			Vec2 diff = dir;
			Vec2 start = pos + diff * Dist(10) + Vec2(0, Dist(2));
			bullet->Init(start.x, start.y);
			bullet->SetVel(diff * Dist(14));
			// the bullet inherits my team
			bullet->SetTeam(team);
		}
	}

	virtual void Draw(void)
	{
		Vec2 sPos = camera->Transform(pos);
		video->DrawSprite(sId, (int)sPos.x, (int)sPos.y, true);
	}

	void GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1)
	{
		Dist width = Dist(8);
		Dist height = Dist(5);
		x0 = pos.x - width / 2;
		y0 = pos.y;
		x1 = x0 + width;
		y1 = y0 + height;
	}

	virtual void GetTargetCircle(Vec2 &center, Dist &radius)
	{
		center = Vec2(0, Dist(4));
		center = center + (dir * 5);
		radius = Dist(2);
	}

	int sId;
	int sLeft, sRight;
	Controls controls;
	Brain *brain;
	Time bulletReady;
};

Object *CreateTank(void)
{
	return new Tank();
}
