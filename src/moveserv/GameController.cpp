#include "Common.h"

// public domain code written by Drone <uubp@earthlink.net>

#include "GameController.h"
#include "Move.h"
#include "Player.h"
#include "Game.h"
#include "Log.h"

GameController::GameController(sv_Game *g)
{
	game = g;
	id = 0;
}

sv_Move *GameController::GetMove(int turnNumber)
{
	sv_Move *move = new sv_Move();
	move->player = this;
	move->turnNumber = turnNumber;
	PlayerList &list = *(game->playerList);
	PlayerList::iterator i;
	for (i = list.begin(); i != list.end(); ++i)
	{
		sv_Player *player = *i;
		char data[64];
		if (player->state == PS_JOINING)
		{
			player->JoinGame(turnNumber);
			sprintf(data, "j %d '%s'", player->id, player->name);
			move->data = strdup(data);
			return move;
		}
		if (player->state == PS_ENTERING)
		{
			player->EnterGame(turnNumber + 1);
			sprintf(data, "e %d '%s'", player->id, player->name);
			move->data = strdup(data);
			return move;
		}
	}
	move->data = strdup("z");
	return move;
}

sv_Move::~sv_Move()
{
	free(data);
}
