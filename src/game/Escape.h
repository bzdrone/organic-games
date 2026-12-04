#ifndef ESCAPE_H
#define ESCAPE_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "App.h"

// the escape screen handler
class Escape : public AppState
{
public:
	static void Init(void);
	static void Clean(void);
	static AppState *GetState(void);

	Escape(char *name)
		: AppState(name)
	{
	}
};

extern Escape *escape;

#endif
