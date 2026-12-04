#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "DynamicObject.h"
#include "Controls.h"
#include "Brain.h"
#include "Sprite.h"
#include "Video.h"
#include "World.h"
#include "Camera.h"


static void SetBulletDestroyHook(Object *bullet, Object *soldier);

class Soldier : public DynamicObject {
public:
	Soldier(void)
	{
		classId = 'SLDR';
		sLeft = Sprite::Alloc("soldier_left");
		sRight = Sprite::Alloc("soldier_right");
		sId = sLeft;
	}

	~Soldier()
	{
		if (brain)
			delete brain;
		Sprite::Free("soldier_left");
		Sprite::Free("soldier_right");
	}

	void Init(Dist x, Dist y)
	{
		Object::Init(x, y);
		clsnType = Collision::CT_RECT;
		brain = Brain::Create("soldier");
		brain->Init(this);
		bulletReady = 0;
		bulletCount = 0;
	}

	virtual Controls *GetControls(void)
	{
		return &controls;
	}

	virtual void Draw(void)
	{
		Vec2 sPos = camera->Transform(pos);
		video->DrawSprite(sId, (int)sPos.x, (int)sPos.y, true);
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
		// check for fire
		if (controls.fire)
			FireBullet();
		// see if we hit something
		Collision info;
		if (Collision::Check(this, info))
		{
			Object *hit = info.obj;
			if (hit != NULL)
			{
			}
		}
		Vec2 vel;
		if (controls.right)
		{
			vel = Vec2(4, 0);
			sId = sRight;
		}
		else if (controls.left)
		{
			vel = Vec2(-4, 0);
			sId = sLeft;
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
			bulletReady = thisTime + MS2T(500);
			DynamicObject *bullet = (DynamicObject *)Object::Create("bullet");
			Vec2 diff = dir / Dist(1);
			Vec2 start = pos + diff * Dist(10) + Vec2(0, Dist(2));
			bullet->Init(start.x, start.y);
			bullet->SetVel(diff * Dist(14));
			// the bullet inherits my team
			bullet->SetTeam(team);
			// count bullets
			++bulletCount;
			SetBulletDestroyHook(bullet, this);
		}
	}

	void OnBulletDestroy(Object *bullet)
	{
		--bulletCount;
	}

	void GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1)
	{
		Dist width = Dist(1);
		Dist height = Dist(2);
		x0 = pos.x - width / 2;
		y0 = pos.y;
		x1 = x0 + width;
		y1 = y0 + height;
	}

	int sId;
	int sLeft, sRight;
	Controls controls;
	Brain *brain;
	Time bulletReady;
	int bulletCount;
};

Object *CreateSoldier(void)
{
	return new Soldier();
}

static void BulletDestroyed(Object *bullet, int param)
{
	Soldier *me = (Soldier *)param;
	me->OnBulletDestroy(bullet);
}

void Bullet_SetDestroyInfo(Object *bullet, void (*onDestroy)(Object *, int), int param);

static void SetBulletDestroyHook(Object *bullet, Object *soldier)
{
	Bullet_SetDestroyInfo(bullet, BulletDestroyed, (int)soldier);
}
