#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include "PlayerBase.h"

class Move;
class Game;

class GameController : public PlayerBase {
public:
	GameController(Game *g);
	Move *GetMove(int turnNumber);
	Game *game;
};

#endif
