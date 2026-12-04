#ifndef MOVEDB_H
#define MOVEDB_H

// the code is public domain - Drone <uubp@earthlink.net>

#include "Turn.h"

class Game;
class PlayerList;
class Move;
class GameController;

class MoveList;
class TurnList;

// the move database stores all the moves in a game
class MoveDB {
public:
	MoveDB(Game *g);
	~MoveDB();

	// store a move
	void Add(Move *m);

	// see if all moves are ready for a given turn
	bool IsReady(int turnNum);

	// get the moves of a given turn
	Turn *Get(int turnNum);

	// examine turn and add/remove players
	void UpdatePlayerList(Turn &turn);

	// what game am i storing
	Game *game;

	// next turn to archive
	int nextTurn;

	// list of players in game on next turn
	PlayerList *playerList;

	// fake player that submits player joins
	GameController *gameController;

	// archived moves
	TurnList *turns;

	// unarchived moves
	MoveList *moves;

	// has everybody left the game
	bool finished;
};

#endif
