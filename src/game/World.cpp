#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "World.h"
#include "Object.h"
#include "Brain.h"
#include "Mission.h"
#include "Timer.h"
#include "Clock.h"
#include "Session.h"
#include "Move.h"
#include "Sync.h"
#include "Log.h"
#include "Storage.h"
#include "Team.h"
#include "Player.h"

World *world;

World::World(void)
{
	timer = new Timer(0);
}

World::~World()
{
	Mission::Destroy();
	Objects::Clean();
	Brains::Clean();
	Teams::Clean();
	delete timer;
}

void World::Create(char *missionName)
{
	world = new World();
	Mission::Create(missionName);
}

void World::Destroy(void)
{
//	Mission::Destroy();
	delete world;
	world = NULL;
}

void World::Init(void)
{
	bounds = Rect2(0, 0, 0, 0);
	Objects::Init();
	Brains::Init();
	Teams::Init();
	turn = 0;
	mission->Init();
}

void World::Update(Time dt)
{
	// step forward in time
	timer->Add(dt);
	Sync::Check(timer->GetTime());
	// think
	mission->Update();
	Brains::Think();
	// move
	Objects::Move();
	//
	++turn;
	Sync::Check(turn);
}

void World::Draw(void)
{
	// draw
	for (int i = 0; i < Objects::count; ++i)
	{
		Object *o = Objects::Get(i);
		if (o)
			o->Draw();
	}
}

void World::Store(void)
{
	Storage::Store(&timer, sizeof(timer));
	if (timer == NULL)
		return;
	timer->Store();
	Storage::Store(&turn, sizeof(turn));
	Objects::Store();
	Brains::Store();
	Teams::Store();
	mission->Store();
}

void World::Save(void)
{
	StoreData(timer);
	if (timer)
		timer->Store();
	StoreData(turn);
	Objects::Save();
	Teams::Save();
	mission->Save();
}

void World::Load(void)
{
	StoreData(timer);
	if (timer)
	{
		timer = new Timer();
		timer->Store();
	}
	StoreData(turn);
	Objects::Load();
	Teams::Load();
	mission->Load();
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
