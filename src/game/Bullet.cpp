#include "Common.h"
#include "Bullet.h"
#include "Collision.h"
#include "Clock.h"
#include "Sprite.h"
#include "World.h"
#include "Timer.h"
#include "Video.h"
#include "Camera.h"
#include "Log.h"

Bullet::Bullet(void)
{
	classId = 'BUL\0';
	sId = Sprite::Alloc("bullet");
}

Bullet::~Bullet()
{
	Sprite::Free("bullet");
}

void Bullet::Init(int x, int y, int d)
{
	Object::Init(x, y, d);
	vel = Vec2(0, 0);
	ttl = S2MS(5);
	collisionType = Collision::CT_RECT;
}

void Bullet::Move(void)
{
	// see if we hit something
	Collision info;
	if (Collision::Check(this, info))
	{
		Object *hit = info.hit;
		if (hit != NULL)
		{
			if (hit->team != team)
			{
				hit->Hit(100, this);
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
	// see if we timed out
	int dt = World::timer->GetDelta();
	ttl -= dt;
	if (ttl < 0)
	{
		Object::Destroy(this);
		return;
	}
	// move
	Vec2 diff = (vel * dt) / 1000;
	pos = pos + diff;
}

void Bullet::Draw(void)
{
	if (sId < 0)
		return;
	Vec2 sPos = camera->Transform(pos);
	video->Draw(sId, sPos.x, sPos.y, true);
}

void Bullet::GetRect(int &x0, int &y0, int &x1, int &y1)
{
	int width = M2CM(1) / 4;
	int height = M2CM(1) / 4;
	x0 = pos.x - width / 2;
	y0 = pos.y - height / 2;
	x1 = x0 + width;
	y1 = y0 + height;
}
