#ifndef GAME_H
#define GAME_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "App.h"

class Game : public AppState {
public:
	static void Init(void);
	static void Clean(void);
	static AppState *GetState(void);

	Game(char *name)
		: AppState(name)
	{
	}

	enum Reason {
		FR_ABORT,
		FR_WON,
		FR_LOST
	};

	virtual void Finish(Reason reason) = 0;
};

extern Game *game;

#endif
