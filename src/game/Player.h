#ifndef PLAYER_H
#define PLAYER_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Controls.h"
#include "Move.h"
#include "Object.h"

class Team;
class ImpulseDecoder;

enum {
	SERVER_PLAYER_ID = 0
};

// this class contains info about a player
class Player {
public:
	static void StoreAll(void);

	Player(int id);
	~Player();

	// save player state
	void Store(void);

	// add this player to the game (used by join)
	void Add(void);

	// this player joined
	void Join(int turn);

	// this player left
	void Leave(int turn);

	// send locally sampled move
	void SetMove(int pad);

	// set controls for this player
	void GetMove(char *data);

	void SetVehicle(Object *o);

	Object *GetVehicle(void)
	{
		return vehicle;
	}

	int GetTeam(void)
	{
		return team;
	}

	int id;
	char name[64];
	bool joined;
	bool left;

	// how many ships have i killed
	int kills;

	// how many times has my ship been killed
	int deaths;

	// what team am i on
	int team;

	// what vehicle am i driving
	Object *vehicle;

	// what are my current control settings
	Controls controls;

	// sending data instead of a normal move
	char moveData[MAX_MOVE_DATA];
	int moveDataSize;

	ImpulseDecoder *decoder;

	// the player that we are sharing the session with
	Player *sessionPlayer;
};

// this class maintains a list of players
class PlayerList : public list<Player *>
{
public:
	Player *Find(int id)
	{
		PlayerList::iterator i;
		for (i = begin(); i != end(); ++i)
		{
			Player *p = *i;
			if (p->id == id)
				return p;
		}
		return NULL;
	}
	void Remove(int id)
	{
		PlayerList::iterator i;
		for (i = begin(); i != end(); ++i)
		{
			Player *p = *i;
			if (p->id == id)
			{
				erase(i);
				break;
			}
		}
	}
	void Clear(void);
	void Store(void);
	void Check(void);
};

// list of players currently in the game
extern PlayerList players;

#endif
