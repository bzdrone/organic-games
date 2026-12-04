#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "DynamicObject.h"
#include "Player.h"
#include "App.h"
#include "Camera.h"
#include "Sprite.h"
#include "Video.h"
#include "Brain.h"
#include "World.h"
#include "Collision.h"

extern Object *tst1Ball;
void TST1Ball_SetPaddle(Object *paddle);
Object *TST1Ball_GetPaddle(void);

#define PADDLE_HEIGHT Dist(8)
#define PADDLE_WIDTH Dist(1)

class TST1Paddle : public DynamicObject {
public:
	TST1Paddle();
	~TST1Paddle();

	virtual void Init(Dist x, Dist y);
	virtual void Move(void);

	virtual void Draw(void)
	{
		Vec2 sPos = camera->Transform(pos);
		video->DrawSprite(sId, (int)sPos.x, (int)sPos.y, true);
	}

	virtual Player *GetPlayer(void)
	{
		return player;
	}

	virtual void SetPlayer(Player *p)
	{
		player = p;
	}

	virtual Controls *GetControls(void)
	{
		return &controls;
	}

	virtual void GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1);

	int sId;
	int sprites[2];
	Controls controls;
	Brain *brain;
	Player *player;
};

class TST1PaddleBrain : public Brain {
public:
	TST1PaddleBrain(void)
	{
	}

	virtual void Init(Object *o)
	{
		Brain::Init(o);
	}

	virtual void Think(void)
	{
		Controls &controls = *obj->GetControls();
		Player *player = obj->GetPlayer();
		if (player)
			controls = player->controls;
		else
		{
			Object *ball = tst1Ball;
			memset(&controls, 0, sizeof(controls));
			if (ball)
			{
				if (ball->GetPos().y < obj->GetPos().y + (PADDLE_HEIGHT / 3))
				{
					controls.down = true;
				}
				else if (ball->GetPos().y > obj->GetPos().y + PADDLE_HEIGHT - (PADDLE_HEIGHT / 3))
				{
					controls.up = true;
				}
				else
				{
					controls.right = false;
				}
			}
		}
	}
};

TST1Paddle::TST1Paddle(void)
{
	classId = 'PADL';
	sprites[0] = Sprite::Alloc("soldier_left");
	sprites[1] = Sprite::Alloc("soldier_right");
	sId = sprites[0];
	brain = NULL;
}

TST1Paddle::~TST1Paddle()
{
	Sprite::Free("soldier_left");
	Sprite::Free("soldier_right");
	if (brain)
		delete brain;
}

void TST1Paddle::Init(Dist x, Dist y)
{
	Vec2 ll, ur;
	ll = world->bounds.p0;
	ur = world->bounds.p1;

	Object::Init(x, y);
	clsnType = Collision::CT_RECT;

	player = NULL;
	if (x < (ll.x + ur.x) / Dist(2))
		sId = sprites[0];
	else
		sId = sprites[1];

	brain = new TST1PaddleBrain();
	brain->Init(this);
}

void TST1Paddle::Move(void)
{
	Vec2 ll, ur;
	ll = world->bounds.p0;
	ur = world->bounds.p1;

	Time dt = world->GetDelta();

	Vec2 newVel(0, 0);
	Dist scale = Dist(0.75);
	if (controls.up)
	{
		newVel = Vec2(0, 35);
		scale = dt * 5;
	}
	else if (controls.down)
	{
		newVel = Vec2(0, -35);
		scale = dt * 5;
	}
	vel = vel + (newVel - vel) * scale;

	Vec2 diff = vel * dt;
	pos = pos + diff;

	if (pos.y + PADDLE_HEIGHT > ur.y)
		pos.y = ur.y - PADDLE_HEIGHT;
	else if (pos.y < ll.y)
		pos.y = ll.y;
}

void TST1Paddle::GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1)
{
	Dist width = PADDLE_WIDTH;
	Dist height = PADDLE_HEIGHT;
	x0 = pos.x - width / 2;
	y0 = pos.y;
	x1 = x0 + width;
	y1 = y0 + height;
}

Object *CreateTST1Paddle(void)
{
	return new TST1Paddle();
}

Brain *CreateTST1PaddleBrain(void)
{
	return new TST1PaddleBrain();
}
