#ifndef JOIN_H
#define JOIN_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "App.h"

class Player;

// join state handler

// state to handle sending state to joining players
class Join : public AppState {
public:
	static void Init(void);
	static void Clean(void);
	static AppState *GetState(void);

	Join() : AppState("Join")
	{
	}
};

extern Join *join;

#endif
