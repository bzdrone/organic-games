#include "Common.h"

// public domain code written by Drone <uubp@earthlink.net>

#include "Game.h"
#include "Player.h"
#include "MoveDB.h"
#include "Log.h"

static int gameId = 0;

sv_Game::sv_Game(char *t, char *n)
{
	type = strdup(t);
	name = strdup(n);
	id = ++gameId;
	playerList = new PlayerList();
	playerId = 0;
	moveDB = new sv_MoveDB(this);
	consoleLog.Print("Game created name(%s) type(%s)\n", name, type);
}

sv_Game::~sv_Game()
{
	consoleLog.Print("Game destroyed name(%s) turns(%d)\n", name, moveDB->nextTurn);
	free(type);
	free(name);
	delete playerList;
	delete moveDB;
}

void sv_Game::Add(sv_Player *player)
{
	playerList->push_back(player);
	player->id = ++playerId;
	player->moveDB = moveDB;
	moveDB->CollectTurns();
}

void sv_Game::Add(FileSet *fs)
{
	PlayerList &list = *playerList;
	PlayerList::iterator i;
	for (i = list.begin(); i != list.end(); ++i)
	{
		sv_Player *p = *i;
		p->Add(fs);
	}
}

void sv_Game::Update(void)
{
	PlayerList &list = *playerList;
	PlayerList::iterator i;
	for (i = list.begin(); i != list.end(); ++i)
	{
		sv_Player *p = *i;
		p->Update();
	}
}

bool sv_Game::IsFinished(void)
{
	return moveDB->finished;
}
