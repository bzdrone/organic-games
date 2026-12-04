#ifndef MOVEDB_H
#define MOVEDB_H

// the code is public domain - Drone <uubp@earthlink.net>

#include "Turn.h"

class sv_Game;
class PlayerList;
class sv_Move;
class GameController;

class MoveList;
class TurnList;

// the move database stores all the moves in a game
class sv_MoveDB {
public:
	sv_MoveDB(sv_Game *g);
	~sv_MoveDB();

	// store a move
	void Add(sv_Move *m);

	// see if any full turns are available
	void CollectTurns(void);

	// see if all moves are ready for a given turn
	bool IsReady(int turnNum);

	// get the moves of a given turn
	sv_Turn *Get(int turnNum);

	// return number of turns a player is from a target
	int GetTurnSkew(sv_Player *p);

	// examine turn and add/remove players
	void UpdatePlayerList(sv_Turn &turn);

	// drop very old turns
	void PurgeOldTurns(void);

	// what game am i storing
	sv_Game *game;

	// next turn to archive
	int nextTurn;

	// list of players in game on next turn
	PlayerList *playerList;

	// fake player that submits player joins
	GameController *gameController;

	// archived moves
	TurnList *turns;

	// number of old turns dropped off the turn list
	int droppedTurns;

	// unarchived moves
	MoveList *moves;

	// has everybody left the game
	bool finished;
};

#endif
