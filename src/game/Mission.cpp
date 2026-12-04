#include "Common.h"
#include "Mission.h"
#include "App.h"

#include "Ship.h"

// Missions
#include "Mission1.h"

Mission *mission = NULL;
Ship *ship;

void Mission::Create(char *name)
{
	mission = new Mission1();
	mission->Init();
}

void Mission::Destroy(void)
{
	delete mission;
	mission = NULL;
}

Mission::~Mission()
{
}

void Mission::Init(void)
{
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
	App::Quit();
}

void Mission::Lose(void)
{
	App::Quit();
}

void Mission::Join(Player *p)
{
}

void Mission::Leave(Player *p)
{
}
