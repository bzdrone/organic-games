#include "Common.h"

// public domain code written by Drone <uubp@earthlink.net>

#include "MoveDB.h"
#include "Turn.h"
#include "GameController.h"
#include "Game.h"

#define TPS 20
#define MINUTES 5
#define MAX_SAVED_TURNS (MINUTES*60*TPS)

class MoveList : public list<sv_Move *> {
public:
};

class TurnList : public deque<sv_Turn> {
public:
};

sv_MoveDB::sv_MoveDB(sv_Game *g)
{
	game = g;
	playerList = new PlayerList();
	gameController = new GameController(game);
	moves = new MoveList();
	turns = new TurnList();
	droppedTurns = 0;
	nextTurn = 0;
	finished = false;
}

sv_MoveDB::~sv_MoveDB()
{
	delete playerList;
	delete gameController;
	delete moves;
	delete turns;
}

void sv_MoveDB::UpdatePlayerList(sv_Turn &turn)
{
	for (int i = 0; i < turn.playerCount; ++i)
	{
		sv_Move *move = turn.moves[i];
		if (move->data[0] == 'e')
		{
			// handle join
			int id;
			sscanf(move->data, "e %d", &id);
			PlayerList &list = *(game->playerList);
			PlayerList::iterator j;
			sv_Player *player = NULL;
			for (j = list.begin(); j != list.end(); ++j)
			{
				sv_Player *p = *j;
				if (p->id == id)
				{
					player = p;
					break;
				}
			}
			if (player)
			{
				playerList->push_back(player);
				printf("player joined id(%d) turn(%d)\n", player->id, nextTurn);
			}
		}
		else if (move->data[0] == 'l')
		{
			// handle leave
			sv_Player *player = (sv_Player *)move->player;
			PlayerList &list = *playerList;
			PlayerList::iterator j = find(list.begin(), list.end(), player);
			playerList->erase(j);
			if (playerList->empty())
				finished = true;
			printf("player left id(%d) turn(%d)\n", player->id, nextTurn);
		}
	}
}

void sv_MoveDB::Add(sv_Move *m)
{
	moves->push_back(m);
	CollectTurns();
}

void sv_MoveDB::CollectTurns(void)
{
	// look to see if each player has a move submitted
	while (true)
	{
		if (game->IsFinished())
			break;
		sv_Turn turn;
		turn.playerCount = 0;
		bool gotTurn = true;
		PlayerList::iterator i;
		for (i = playerList->begin(); i != playerList->end(); ++i)
		{
			sv_Player *player = *i;
			bool gotMove = false;
			MoveList::iterator j;
			for (j = moves->begin(); j != moves->end(); ++j)
			{
				sv_Move *move = *j;
				if ((move->player == player) && (move->turnNumber == nextTurn))
				{
					turn.moves[turn.playerCount++] = move;
					gotMove = true;
					break;
				}
			}
			if (!gotMove)
			{
				gotTurn = false;
				break;
			}
		}
		if (!gotTurn)
			break;
		sv_Move *move = gameController->GetMove(nextTurn);
		turn.moves[turn.playerCount++] = move;
		for (int j = 0; j < turn.playerCount; ++j)
		{
			sv_Move *move = turn.moves[j];
			if (move->player->id == 0)
				continue;
			MoveList::iterator i;
			for (i = moves->begin(); i != moves->end(); ++i)
			{
				sv_Move *m = *i;
				if (m == move)
				{
					moves->erase(i);
					break;
				}
			}
		}
		UpdatePlayerList(turn);
		turns->push_back(turn);
		++nextTurn;
		//
		PurgeOldTurns();
	}
}

void sv_MoveDB::PurgeOldTurns(void)
{
	int extra = turns->size() - MAX_SAVED_TURNS;
	if (extra <= 0)
		return;
	// drop extras
	while (extra--)
	{
		turns->pop_front();
		++droppedTurns;
	}
}

bool sv_MoveDB::IsReady(int turnNum)
{
	int i = turnNum - droppedTurns;
	if (i < 0)
		return false;
	return (unsigned int)i < turns->size();
}

sv_Turn *sv_MoveDB::Get(int turnNum)
{
	int i = turnNum - droppedTurns;
	if (i < 0)
		return NULL;
	return &(*turns)[i];
}

int sv_MoveDB::GetTurnSkew(sv_Player *p)
{
	sv_Player *host = playerList->front();
	if (p == host)
		return 0;
	int hostCount = 0;
	int pCount = 0;
	MoveList::iterator j;
	for (j = moves->begin(); j != moves->end(); ++j)
	{
		sv_Move *move = *j;
		if (move->player == host)
			++hostCount;
		else if (move->player == p)
			++pCount;
	}
	return pCount - hostCount;
}
