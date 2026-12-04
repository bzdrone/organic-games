#ifndef WORLD_H
#define WORLD_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Timer.h"
#include "Rect2.h"

class Player;

class World {
public:
	static void Create(char *missionName);
	static void Destroy(void);

	World(void);
	virtual ~World(void);

	void Update(Time dt);
	void Draw(void);

	// set up the initial world
	void Init(void);

	// save the state of the world to a file
	void Save(void);

	// load the state of the world from a file
	void Load(void);

	// store the state of the world in memory
	void Store(void);

	// add a player to the world
	void Join(Player *p);

	// remove a player from the world
	void Leave(Player *p);

	Time GetTime(void)
	{
		return timer->GetTime();
	}

	Time GetDelta(void)
	{
		return timer->GetDelta();
	}

	Timer *timer;
	int turn;
	Rect2 bounds;
};

extern World *world;

#endif
