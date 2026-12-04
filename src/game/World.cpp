#include "Common.h"
#include "World.h"
#include "Object.h"
#include "Mission.h"
#include "Timer.h"
#include "Clock.h"
#include "Session.h"
#include "Sync.h"
#include "Log.h"

Timer *World::timer = NULL;
int World::turn;

void World::Init(void)
{
	Object::Init();
	Mission::Create("mission1");
	timer = new Timer(0);
	turn = 0;
}

void World::Clean(void)
{
	Object::Clean();
	Mission::Destroy();
	delete timer;
	timer = NULL;
}

void World::Update(int dt)
{
	int i;
	// step forward in time
	session->PlayTurn(turn);
	timer->Add(dt);
	Sync::Check(timer->GetTime());
	// think
	mission->Update();
	for (i = 0; i < MAX_OBJECTS; ++i)
	{
		Object *o = Object::objects[i];
		if (o)
			o->Think();
	}
	// move
	for (i = 0; i < MAX_OBJECTS; ++i)
	{
		Object *o = Object::objects[i];
		if (o)
			o->Move();
	}
	//
	++turn;
}

void World::Draw(void)
{
	// draw
	for (int i = 0; i < MAX_OBJECTS; ++i)
	{
		Object *o = Object::objects[i];
		if (o)
			o->Draw();
	}
}

void World::Join(Player *p)
{
	Sync::Check(1003);
	mission->Join(p);
}

void World::Leave(Player *p)
{
	Sync::Check(1004);
	mission->Leave(p);
}
