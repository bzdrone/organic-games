#ifndef PLAYER_H
#define PLAYER_H

#include "PlayerBase.h"

class Connection;
class MoveDB;

const int MAX_PLAYERS = 32;

class Player : public PlayerBase {
public:
	Player(Connection *c, char *pName);
	~Player();

	// send and receive latest data
	void Update(void);

	// start submitting moves on given turn
	void Join(int start);

	Connection *conn;
	MoveDB *moveDB;

	// has this player joined yet
	bool joined;

	// have we left the game yet
	bool left;

	// what turn to send next
	int sendTurn;

	// what turn to receive next
	int storeTurn;

	// what turn did we leave the game
	int leaveTurn;

	// what is my name
	char name[64];
};

class PlayerList : public list<Player *> {
public:
	int GetSize(void)
	{
		return (int)size();
	}
};

#endif
