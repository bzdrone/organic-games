#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "DynamicObject.h"
#include "Sprite.h"
#include "Team.h"
#include "Brain.h"
#include "Player.h"
#include "World.h"
#include "Camera.h"
#include "Video.h"
#include "Clock.h"

class Missile : public DynamicObject {
public:
	Missile(void);
	~Missile();

	virtual void Init(Dist x, Dist y);

	// virtual void Save(void);
	// virtual void Load(void);

	virtual void Think(void);
	virtual void Move(void);
	virtual void Draw(void);

	virtual void GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1);

	virtual Controls *GetControls(void)
	{
		return &controls;
	}

	// id of my sprite
	int sId;
	int sLeft;
	int sRight;

	Time deadTime;

	Brain *brain;
	Controls controls;
};

Object *CreateMissile(void)
{
	return new Missile();
}

Missile::Missile(void)
{
	classId = 'MISL';
	sLeft = Sprite::Alloc("missile_left");
	sRight = Sprite::Alloc("missile_right");
	sId = sLeft;
	brain = NULL;
}

Missile::~Missile()
{
	if (brain)
		delete brain;
	Sprite::Free("missile_left");
	Sprite::Free("missile_right");
}

void Missile::Init(Dist x, Dist y)
{
	DynamicObject::Init(x, y);
	clsnType = Collision::CT_RECT;
	deadTime = world->GetTime() + S2T(6);
	brain = Brain::Create("missile");
	brain->Init(this);
}

void Missile::Think(void)
{
	brain->Think();
}

void Missile::Move(void)
{
	// see if we ran out of time
	if (world->GetTime() > deadTime)
		memset(&controls, 0, sizeof(controls));
	// see if we hit the ground
	if (pos.y < 0)
	{
		Object::Destroy(this);
		return;
	}
	// see if we hit something
	Collision info;
	if (Collision::Check(this, info))
	{
		Object *hit = info.obj;
		if (hit != NULL)
		{
			if (hit->GetTeam() != team)
			{
				hit->Hit(1000, this);
				Object::Destroy(this);
				return;
			}
		}
	}
	// use controls to determine target velocity
	Vec2 targetVel(0, -4);
	if (controls.right)
	{
		targetVel = targetVel + Vec2(7, 0);
		sId = sRight;
	}
	if (controls.left)
	{
		targetVel = targetVel + Vec2(-7, 0);
		sId = sLeft;
	}
	if (controls.up)
	{
		targetVel = targetVel + Vec2(0, 9);
	}
	if (controls.down)
	{
		targetVel = targetVel + Vec2(0, -5);
	}
	// filter velocity towards target velocity
	Time dt = world->GetDelta();
	vel.x = vel.x + ((targetVel.x - vel.x) * dt);
	vel.y = vel.y + ((targetVel.y - vel.y) * dt);
	// move
	Vec2 diff = vel * dt;
	pos = pos + diff;
}

void Missile::Draw(void)
{
	Vec2 sPos = camera->Transform(pos);
	video->DrawSprite(sId, (int)sPos.x, (int)sPos.y, true);
}

void Missile::GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1)
{
	Dist width = Dist(6);
	Dist height = Dist(3);
	x0 = pos.x - width / 2;
	y0 = pos.y;
	x1 = x0 + width;
	y1 = y0 + height;
}
