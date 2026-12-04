#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include "PlayerBase.h"

class sv_Move;
class sv_Game;

class GameController : public PlayerBase {
public:
	GameController(sv_Game *g);
	sv_Move *GetMove(int turnNumber);
	sv_Game *game;
};

#endif
