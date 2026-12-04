#include "World.h"
#include "Object.h"
#include "Timer.h"
#include "Clock.h"
#include "Mission.h"

Timer *World::timer;

static int lastTime;

void World::Init(void)
{
	Object::Init();
	timer = new Timer(0);
	lastTime = Clock::GetTime();
	Mission::Init();
}

void World::Clean(void)
{
	Object::Clean();
	delete timer;
}

void World::Update(void)
{
	// step forward in time
	int thisTime = Clock::GetTime();
	int dt = thisTime - lastTime;
	lastTime = thisTime;
	timer->Add(dt);
	int i;
	// think
	Mission::Update();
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
