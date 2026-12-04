#include "Common.h"

#include "Mission.h"
#include "Object.h"
#include "App.h"
#include "Player.h"
#include "Camera.h"
#include "Team.h"
#include "World.h"
#include "Video.h"
#include "Shell.h"

extern Object *tst1Ball;
void TST1Ball_SetPaddle(Object *paddle);
Object *TST1Ball_GetPaddle(void);

class TST1Mission : public Mission {
public:
	TST1Mission(void)
	{
		type = 'TST1';	
	}

	virtual void Join(Player *p);
	virtual void Init(void);
	virtual void Update(void);

	void SpawnPaddles(void);

	ObjectRef paddle1;
	ObjectRef paddle2;
};

Mission *CreateTST1Mission(void)
{
	return new TST1Mission();
}

void TST1Mission::Init(void)
{
	Mission::Init();

	video->SetSize(320, 240);
	Camera::Create("null", 0);
	if (shell->localPlayerCount == 2)
		Camera::Create("null", 1);

	world->bounds = Rect2(0, 0, PIX2D(320), PIX2D(240));

	paddle1 = ObjectRef(NULL);
	paddle2 = ObjectRef(NULL);

	// Object *ball = Object::Create("tst1ball");
	// ball->Init(20, 20);
	SpawnPaddles();
}

void TST1Mission::SpawnPaddles(void)
{
	Vec2 ll, ur;
	ll = world->bounds.p0;
	ur = world->bounds.p1;

	if (paddle1.Get() == NULL)
	{
		Object *paddle = Object::Create("tst1paddle");
		paddle->Init(ll.x + M2D(2), ll.y);
		paddle->SetTeam(1);
		paddle1 = ObjectRef(paddle);
	}
	if (paddle2.Get() == NULL)
	{
		Object *paddle = Object::Create("tst1paddle");
		paddle->Init(ur.x - M2D(2), ll.y);
		paddle->SetTeam(2);
		paddle2 = ObjectRef(paddle);
	}
}

void TST1Mission::Join(Player *p)
{
	Object *obj = NULL;
	for (int i = 0; i < Objects::count; ++i)
	{
		Object *o = Objects::Get(i);
		if (!o)
			continue;
		if (o->GetClassId() != 'PADL')
			continue;
		Player *p = o->GetPlayer();
		if (p == NULL)
		{
			obj = o;
			break;
		}
	}
	if (obj == NULL)
	{
	}
	else
	{
		p->SetVehicle(obj);
	}
}

void TST1Mission::Update(void)
{
	Vec2 ll, ur;
	ll = world->bounds.p0;
	ur = world->bounds.p1;

	Mission::Update();
	Object *ball = tst1Ball;

	if (ball == NULL)
	{
		Player *player = App::GetLocalPlayer(0);
		if (player)
		{
			const Controls &controls = player->controls;
			if (controls.select)
			{
				Object *ball = Object::Create("tst1ball");
				ball->Init(20, 20);
			}
		}
	}
	else
	{
		Object *ball = tst1Ball;
		if (ball->GetPos().x < ll.x)
		{
			Team *team = Teams::GetTeam(1);
			++team->deaths;
			Object *paddle = TST1Ball_GetPaddle();
			if (paddle)
				ball->Hit(1000, paddle);
			else
				Object::Destroy(ball);
		}
		else if (ball->GetPos().x > ur.x)
		{
			Team *team = Teams::GetTeam(2);
			++team->deaths;
			Object *paddle = TST1Ball_GetPaddle();
			if (paddle)
				ball->Hit(1000, paddle);
			else
				Object::Destroy(ball);
		}

	}

	SpawnPaddles();
}
