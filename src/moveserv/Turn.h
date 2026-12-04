#ifndef TURN_H
#define TURN_H

#include "Player.h"
#include "Move.h"

// a structure containing the moves of a turn for each player in the game
class Turn {
public:
	int playerCount;
	Move *moves[MAX_PLAYERS];
};

#endif
