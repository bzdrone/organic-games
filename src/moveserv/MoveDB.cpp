// public domain code written by Drone <uubp@earthlink.net>

#include "Common.h"
#include "MoveDB.h"
#include "Turn.h"
#include "GameController.h"
#include "Game.h"

class MoveList : public list<Move *> {
public:
};

class TurnList : public vector<Turn> {
public:
};

MoveDB::MoveDB(Game *g)
{
	game = g;
	playerList = new PlayerList();
	gameController = new GameController(game);
	moves = new MoveList();
	turns = new TurnList();
	nextTurn = 0;
	finished = false;
}

MoveDB::~MoveDB()
{
	delete playerList;
	delete gameController;
	delete moves;
	delete turns;
}

void MoveDB::UpdatePlayerList(Turn &turn)
{
	for (int i = 0; i < turn.playerCount; ++i)
	{
		Move *move = turn.moves[i];
		if (move->data[0] == 'j')
		{
			// handle join
			int id;
			sscanf(move->data, "j %d", &id);
			PlayerList &list = *(game->playerList);
			PlayerList::iterator j;
			Player *player = NULL;
			for (j = list.begin(); j != list.end(); ++j)
			{
				Player *p = *j;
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
			Player *player = (Player *)move->player;
			PlayerList &list = *playerList;
			PlayerList::iterator j = find(list.begin(), list.end(), player);
			playerList->erase(j);
			if (playerList->empty())
				finished = true;
			printf("player left id(%d) turn(%d)\n", player->id, nextTurn);
		}
	}
}

void MoveDB::Add(Move *m)
{
	if (m != NULL)
		moves->push_back(m);
	// look to see if each player has a move submitted
	while (true)
	{
		if (game->IsFinished())
			break;
		Turn turn;
		turn.playerCount = 0;
		bool gotTurn = true;
		PlayerList::iterator i;
		for (i = playerList->begin(); i != playerList->end(); ++i)
		{
			Player *player = *i;
			bool gotMove = false;
			MoveList::iterator j;
			for (j = moves->begin(); j != moves->end(); ++j)
			{
				Move *move = *j;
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
		Move *move = gameController->GetMove(nextTurn);
		turn.moves[turn.playerCount++] = move;
		for (int j = 0; j < turn.playerCount; ++j)
		{
			Move *move = turn.moves[j];
			if (move->player->id == 0)
				continue;
			MoveList::iterator i;
			for (i = moves->begin(); i != moves->end(); ++i)
			{
				Move *m = *i;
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
	}
}

bool MoveDB::IsReady(int turnNum)
{
	return turnNum < turns->size();
}

Turn *MoveDB::Get(int turnNum)
{
	return &(*turns)[turnNum];
}
