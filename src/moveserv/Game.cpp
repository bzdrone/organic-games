// public domain code written by Drone <uubp@earthlink.net>

#include "Common.h"
#include "Game.h"
#include "Player.h"
#include "MoveDB.h"

static int gameId = 0;

Game::Game(char *t, char *n)
{
	type = strdup(t);
	name = strdup(n);
	id = ++gameId;
	playerList = new PlayerList();
	playerId = 0;
	moveDB = new MoveDB(this);
	printf("Game created name(%s) type(%s)\n", name, type);
}

Game::~Game()
{
	printf("Game destroyed name(%s) turns(%d)\n", name, moveDB->nextTurn);
	free(type);
	free(name);
	delete playerList;
	delete moveDB;
}

void Game::Add(Player *player)
{
	playerList->push_back(player);
	player->id = ++playerId;
	player->moveDB = moveDB;
	if (playerList->size() == 1)
	{
		// jump start the move database
		moveDB->Add(NULL);
	}
}

void Game::Update(void)
{
	PlayerList &list = *playerList;
	PlayerList::iterator i;
	for (i = list.begin(); i != list.end(); ++i)
	{
		Player *p = *i;
		p->Update();
	}
}

bool Game::IsFinished(void)
{
	return moveDB->finished;
}
