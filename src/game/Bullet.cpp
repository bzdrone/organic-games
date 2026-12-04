#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "DynamicObject.h"
#include "Collision.h"
#include "Clock.h"
#include "Sprite.h"
#include "World.h"
#include "Timer.h"
#include "Video.h"
#include "Camera.h"
#include "Log.h"
#include "App.h"

class Bullet : public DynamicObject {
public:
	Bullet(void);
	~Bullet();

	virtual void Init(Dist x, Dist y);

	virtual void Save(void);
	virtual void Load(void);

	virtual void Move(void);
	virtual void Draw(void);

	virtual void GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1);

	void Destroy(void);

	// id of my sprite
	int sId;

	// time to live
	Time ttl;

	void (*onDestroy)(Object *bullet, int param);
	int onDestroyParam;
};

Bullet::Bullet(void)
{
	classId = 'BULT';
	sId = Sprite::Alloc("bullet");
}

Bullet::~Bullet()
{
	Sprite::Free("bullet");
}

Object *CreateBullet(void)
{
	return new Bullet();
}

void Bullet::Init(Dist x, Dist y)
{
	Object::Init(x, y);
	vel = Vec2(0, 0);
	ttl = S2T(5);
	clsnType = Collision::CT_RECT;
	onDestroy = NULL;
}

void Bullet::Save(void)
{
	DynamicObject::Save();
	StoreData(ttl);
}

void Bullet::Load(void)
{
	DynamicObject::Load();
	StoreData(ttl);
}

void Bullet::Move(void)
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
				hit->Hit(100, this);
				Destroy();
				return;
			}
		}
		else
		{
			// should we be able to hit something that is
			// not an object?
			Destroy();
			return;
		}
	}
	// see if we timed out
	Time dt = world->timer->GetDelta();
	ttl -= dt;
	if (ttl < 0)
	{
		Destroy();
		return;
	}
	// move
	Vec2 diff = vel * dt;
	pos = pos + diff;
}

void Bullet::Draw(void)
{
	if (sId < 0)
		return;
	Vec2 sPos = camera->Transform(pos);
	video->DrawSprite(sId, (int)sPos.x, (int)sPos.y, true);
}

void Bullet::GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1)
{
	Dist width = Dist(1) / 4;
	Dist height = Dist(1) / 4;
	x0 = pos.x - width / 2;
	y0 = pos.y - height / 2;
	x1 = x0 + width;
	y1 = y0 + height;
}

void Bullet::Destroy(void)
{
	if (onDestroy)
		onDestroy(this, onDestroyParam);
	Object::Destroy(this);
}

void Bullet_SetDestroyInfo(Object *bullet, void (*onDestroy)(Object *, int), int param)
{
	Bullet *b = (Bullet *)bullet;
	b->onDestroy = onDestroy;
	b->onDestroyParam = param;
}
