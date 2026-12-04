#ifndef APP_H
#define APP_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Clock.h"
#include "Session.h"

class Player;
class AppState;

extern int tps;
extern Time spt;

// turns per second
#define TPS tps
// delta time per turn
#define DT spt


enum AppStates
{
	AS_SHELL,
	AS_GAME,
	AS_ESCAPE,
	AS_QUIT,
	AS_JOIN
};

class App {
public:
	// initialize the module
	static void Init(void);

	// cleanup the module
	static void Clean(void);

	// update the module
	static void Update(void);

	// store (or restore) the app state before (or after) prediction
	static void Store(void);

	// check if the application is done
	static bool IsDone(void);

	// signal the termination of the application main loop
	static void Quit(void);

	// set the next session to switch to
	static void SetNext(Session *s);

	// switch to the new session
	static void NewSession(void);

	// leave the current session
	static void LeaveSession(void);

	// a new player joined
	static void Join(Player *p);

	// a player left
	static void Leave(Player *p);

	// the player on the local machine
	static Player *localPlayer[MAX_LOCAL_PLAYERS];

	// get the local player
	static Player *GetLocalPlayer(int num)
	{
		return localPlayer[num];
	}

	// are we currently computing based on predicted moves
	static bool predicting;

	// the prediction does something drastic
	static bool predictionFutile;

	// what turn are we on
	static int turnNum;

	// leave session processing
	static bool leaving;
	static bool sentLeave;
	static Session *nextSession;

	// what state is the application in
	static AppStates state;
	
	// what state we were in last
	static AppStates prevState;

	// what state we are going to
	static AppStates nextState;

	// pointer to state handler
	static AppState *appState;

	// does state need initializing
	static bool initState;

	// request state change
	static void SetState(AppStates next);

	// run async routines (interrupts)
	static void Async(void);

	// async is already running
	static bool asyncActive;

	// time of active async or last active async if currently inactive
	static Time asyncTime;

	// time between current async and last
	static Time asyncDelta;
};

class AppState {
public:
	AppState(char *name)
		: name(name)
	{
	}

	virtual void Enter(void) {}
	virtual void Leave(void) {}

	virtual void Update(void) = 0;
	virtual void Store(void) = 0;
	virtual void Draw(void) = 0;

	// handle a player joining
	virtual void Join(Player *p)
	{
	}

	// handle a player leaving
	virtual void Leave(Player *p)
	{
	}

	// set game state to load from
	virtual void SetState(void *buffer, int size)
	{
	}

	// set players to join after load completes
	virtual void AddJoin(Player *player)
	{
	}

	// add player to list of players leaving
	virtual void AddLeave(Player *player)
	{
	}

	// name of state
	char *name;
};

AppState *GetAppState(AppStates state);

#endif
