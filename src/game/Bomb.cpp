////////////////////////////////////////////////////////////////////////////////
//
// Bomb.cpp
//
// Falling bomb module - mostly copied from bullet.cpp, then modified.
// The bomb leaves the ship and falls under gravity to the ground.
// Vertical velocity according to v=u+at, where v is velocity, u initial velocity,
// a acceleration and t time. Horizontal velocity v = u * cd  where cd is a 
// drag constant (Note: I think it should be v=u^2 * cd, but this way looks better !).
//
// Module based on Bullet.cpp created by Drone <uubp@earthlink.net> and
// placed in the public domain
//
// Bomb.cpp mods by [Steve] and placed in the
// public domain 23 Oct 2001.
/////////////////////////////////////////////////////////////////////////////////

#include "Common.h"
#include "Bomb.h"
#include "Collision.h"
#include "Clock.h"
#include "Sprite.h"
#include "World.h"
#include "Timer.h"
#include "Video.h"
#include "Camera.h"
#include "Log.h"
#include "App.h"

#define BOMB_LIFE S2T(3)

// Drag factor cd, as a percentage of 100

static const int bomb_cd = 95;

Bomb::Bomb(void)
{
	classId = 'BOMB';
	sId = Sprite::Alloc("bomb");
}

Bomb::~Bomb()
{
	Sprite::Free("bomb");
}

Object *CreateBomb(void)
{
	return new Bomb();
}

void Bomb::Init(Dist x, Dist y)
{
	DynamicObject::Init(x, y);
	vel = Vec2(0, 0);
	ttl = BOMB_LIFE;
	clsnType = Collision::CT_RECT;
}

void Bomb::Save(void)
{
	DynamicObject::Save();
	StoreData(ttl);
}

void Bomb::Load(void)
{
	DynamicObject::Load();
	StoreData(ttl);
}

void Bomb::Move(void)
{
	// see if we hit something
	Collision info;
	if (Collision::Check(this, info))
	{
		Object *hit = info.obj;
		if (hit != NULL)
		{
			if (hit->GetTeam() != team)
			{
				hit->Hit(300, this);
				Object::Destroy(this);
				return;
			}
		}
		else
		{
			// should we be able to hit something that is
			// not an object?
			Object::Destroy(this);
			return;
		}
	}

	// see if we hit the ground

	if (pos.y <= 0)
	{
		Object::Destroy(this);
		return;
	}

	// see if we timed out
	Time dt = world->timer->GetDelta();
	ttl -= dt;
	if (ttl < 0)
	{
		Object::Destroy(this);
		return;
	}
	// move

	Vec2 diff = vel * dt;
	pos = pos + diff;


	// horizontal v = u*cd

	vel.x = (vel.x * bomb_cd) / 100;

	// vertical v=u+at

//	vel.y -= ((BOMB_LIFE - ttl) * 10) / 100;
	vel.y -= ((BOMB_LIFE - ttl) * 10) * dt;

}

void Bomb::Draw(void)
{
	if (sId < 0)
		return;
	Vec2 sPos = camera->Transform(pos);
	video->DrawSprite(sId, (int)sPos.x, (int)sPos.y, true);
}

void Bomb::GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1)
{
	Dist width = Dist(1) / 4;
	Dist height = Dist(1) / 4;
	x0 = pos.x - width / 2;
	y0 = pos.y - height / 2;
	x1 = x0 + width;
	y1 = y0 + height;
}
