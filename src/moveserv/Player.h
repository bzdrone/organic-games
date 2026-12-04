#ifndef PLAYER_H
#define PLAYER_H

#include "PlayerBase.h"

class Connection;
class sv_MoveDB;
class FileSet;

const int MAX_PLAYERS = 32;

enum PlayerState {
	PS_JOINING,		// waiting to join
	PS_ENTERING,	// waiting to enter the game
	PS_PLAYING,		// playing the game
	PS_LEFT			// left the game
};

class sv_Player : public PlayerBase {
public:
	sv_Player(Connection *c, char *pName);
	~sv_Player();

	// add files that we need to wait for to the file set
	void Add(FileSet *fs);

	// send and receive latest data
	void Update(void);

	// start receiving turns on the given turn
	void JoinGame(int start);

	// start submitting moves the given turn
	void EnterGame(int start);

	Connection *conn;
	sv_MoveDB *moveDB;

	PlayerState state;

	// what turn to send next
	int sendTurn;

	// what turn to receive next
	int storeTurn;

	// what turn did we leave the game
	int leaveTurn;

	// what is my name
	char name[64];
};

class PlayerList : public list<sv_Player *> {
public:
	int GetSize(void)
	{
		return (int)size();
	}
};

#endif
