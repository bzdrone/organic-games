// public domain code written by Drone <uubp@earthlink.net>

#include "Common.h"
#include "GameController.h"
#include "Move.h"
#include "Player.h"
#include "Game.h"
#include "Log.h"

GameController::GameController(Game *g)
{
	game = g;
	id = 0;
}

Move *GameController::GetMove(int turnNumber)
{
	Move *move = new Move();
	move->player = this;
	move->turnNumber = turnNumber;
	PlayerList &list = *(game->playerList);
	PlayerList::iterator i;
	for (i = list.begin(); i != list.end(); ++i)
	{
		Player *player = *i;
		if (!player->joined)
		{
			int behind = turnNumber - player->storeTurn;
			if (behind < 10)
			{
				// submit join move
				player->Join(turnNumber + 1);
				char data[64];
				sprintf(data, "j %d '%s'", player->id, player->name);
				move->data = strdup(data);
				return move;
			}
			else
			{
				console.Print("!joined player is %d turns behind\n", behind);
			}
		}
	}
	move->data = strdup("z");
	return move;
}

Move::~Move()
{
	free(data);
}
