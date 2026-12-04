#ifndef QUIT_H
#define QUIT_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "App.h"

// the quit state handler
class Quit : public AppState
{
public:
	static void Init(void);
	static void Clean(void);
	static AppState *GetState(void);

	Quit(char *name)
		: AppState(name)
	{
	}
};

extern Quit *quit;

#endif
