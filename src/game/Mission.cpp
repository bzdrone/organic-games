#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Mission.h"
#include "App.h"
#include "Storage.h"
#include "Game.h"
#include "Ship.h"

// Missions
Mission *CreateMission1(void);
Mission *CreateTST1Mission(void);

Mission *mission = NULL;

void Mission::Create(char *name)
{
	if (strcmp(name, "mission1") == 0)
		mission = CreateMission1();
	else if (strcmp(name, "tst1") == 0)
		mission = CreateTST1Mission();
	else
		mission = NULL;
}

void Mission::Destroy(void)
{
	if (mission)
		delete mission;
	mission = NULL;
}

Mission::Mission(void)
{
	type = 0;
}

Mission::~Mission()
{
}

void Mission::Init(void)
{
}

void Mission::Store(void)
{
	Storage::Store(&mission, sizeof(mission));
}

void Mission::Save(void)
{
}

void Mission::Load(void)
{
}

void Mission::Update(void)
{
}

void Mission::CreateObject(Object *o)
{
}

void Mission::DestroyObject(Object *o)
{
}

void Mission::Win(void)
{
	game->Finish(Game::FR_WON);
}

void Mission::Lose(void)
{
	game->Finish(Game::FR_LOST);
}

void Mission::Join(Player *p)
{
}

void Mission::Leave(Player *p)
{
}
