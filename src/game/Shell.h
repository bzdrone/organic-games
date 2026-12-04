#ifndef SHELL_H
#define SHELL_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "App.h"

enum ShellPageId {
	SP_NONE,
	SP_MAIN,
	SP_SINGLE_PLAYER,
	SP_MULTI_PLAYER
};

class ShellState {
public:
	ShellState(ShellPageId &pageId0, ShellPageId &nextPageId0, bool &enter0, bool &leave0)
		: pageId(pageId0), nextPageId(nextPageId0), enter(enter0), leave(leave0)
	{
	}

	ShellPageId &pageId, &nextPageId;
	bool &enter;
	bool &leave;

	void SetState(void)
	{
		pageId = nextPageId;
		enter = true;
	}

	void SetNextState(ShellPageId pageId)
	{
		nextPageId = pageId;
		leave = true;
	}
};

class ShellPage {
public:
	static void Init(void);
	static void Clean(void);

	virtual bool Update(ShellState &shellState) { return false; }
};

class Shell : public AppState
{
public:
	static void Init(void);
	static void Clean(void);
	static AppState *GetState(void);

	Shell(char *name)
		: AppState(name)
	{
	}

	virtual ~Shell()
	{
	}

	char missionName[32];
	int localPlayerCount;
};

extern Shell *shell;

#endif
