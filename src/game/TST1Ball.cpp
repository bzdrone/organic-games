#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "DynamicObject.h"
#include "App.h"
#include "Camera.h"
#include "Sprite.h"
#include "Video.h"
#include "World.h"
#include "Timer.h"
#include "Collision.h"

#define WIDTH Dist(1)

class TST1Ball : public DynamicObject {
public:
	TST1Ball();
	~TST1Ball();

	virtual void Init(Dist x, Dist y);
	virtual void Move(void);

	virtual void Draw(void)
	{
		Vec2 sPos = camera->Transform(pos);
		video->DrawSprite(sId, (int)sPos.x, (int)sPos.y, true);
	}

	virtual void GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1);

	Time clsnSkip;
	int sId;
	Object *lastPaddle;
};

extern Object *tst1Ball;
void TST1Ball_SetPaddle(Object *paddle);
Object *TST1Ball_GetPaddle(void);

Object *tst1Ball;

void TST1Ball_SetPaddle(Object *paddle)
{
	if (!tst1Ball)
		return;
	TST1Ball *ball = (TST1Ball *)tst1Ball;
	ball->lastPaddle = paddle;
}

Object *TST1Ball_GetPaddle(void)
{
	if (!tst1Ball)
		return NULL;
	TST1Ball *ball = (TST1Ball *)tst1Ball;
	return ball->lastPaddle;
}

TST1Ball::TST1Ball(void)
{
	classId = 'BALL';
	sId = Sprite::Alloc("green_dot");

	tst1Ball = this;
}

TST1Ball::~TST1Ball()
{
	Sprite::Free("green_dot");
	tst1Ball = NULL;
}

void TST1Ball::Init(Dist x, Dist y)
{
	DynamicObject::Init(x, y);
	clsnType = Collision::CT_RECT;
	clsnSkip = 0;

	vel = Vec2::right * 15;
	vel.y = Dist(5);

	lastPaddle = 0;
}

void TST1Ball::Move(void)
{
	Vec2 ll, ur;
	camera->GetViewBox(ll, ur);

	if (pos.y + WIDTH > ur.y)
		vel.y = -vel.y;

	if (pos.y - WIDTH < ll.y)
		vel.y = -vel.y;

	Time fullDt = world->timer->GetDelta();

	while (fullDt > 0)
	{
		float dt = fullDt;

		if (clsnSkip > 0)
		{
			clsnSkip -= dt;
		}
		else
		{
			Collision clsn;
			if (Collision::Check(this, clsn))
			{
				vel.x = -vel.x;
				vel.x *= 1.1f;
				vel.y *= 1.1f;
				clsnSkip = MS2T(20);
				if (clsn.obj->GetClassId() == 'PADL')
				{
					lastPaddle = clsn.obj;
				}
			}
			else
			{
				if (clsn.obj && (clsn.dt < dt))
				{
					dt = clsn.dt;
				}
			}
		}

		Vec2 diff = vel * dt;
		pos = pos + diff;

		fullDt -= dt;
	}
}

void TST1Ball::GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1)
{
	Dist width = WIDTH;
	Dist height = WIDTH;
	x0 = pos.x - width / 2;
	y0 = pos.y;
	x1 = x0 + width;
	y1 = y0 + height;
}

Object *CreateTST1Ball(void)
{
	return new TST1Ball();
}
