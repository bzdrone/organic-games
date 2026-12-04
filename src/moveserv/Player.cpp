// public domain code written by Drone <uubp@earthlink.net>

#include "Common.h"
#include "Player.h"
#include "Connection.h"
#include "MoveDB.h"
#include "Sync.h"
#include "Log.h"

Player::Player(Connection *c, char *pName)
{
	conn = c;
	joined = false;
	left = false;
	sendTurn = 0;
	storeTurn = -1;
	leaveTurn = -1;
	strcpy(name, pName);
}

Player::~Player()
{
	delete conn;
}

void Player::Update(void)
{
	char msg[512];
	Move *move;
	while (conn->HasReply())
	{
		conn->GetReply(msg);
		switch (msg[0]) {
		case 'l':
			leaveTurn = storeTurn;
		case 'm':
			move = new Move();
			move->player = this;
			move->turnNumber = storeTurn;
			move->data = strdup(msg);
			moveDB->Add(move);
			++storeTurn;
			break;
		case 'p':
			if (!joined)
			{
				// maintain catch up progress
				sscanf(msg, "p %d", &storeTurn);
				console.Print("!joined player at turn %d\n", storeTurn);
			}
			break;
		default:
			break;
		}
	}
	if (joined && !left && conn->IsClosed())
	{
		// fake leave move on lost connection
		leaveTurn = storeTurn;
		sprintf(msg, "l %d", id);
		move = new Move();
		move->player = this;
		move->turnNumber = storeTurn;
		move->data = strdup(msg);
		moveDB->Add(move);
		++storeTurn;
	}
	if (moveDB)
	{
		while (!left && (storeTurn > sendTurn - 30) && moveDB->IsReady(sendTurn))
		{
			Sync::Check(sendTurn);
			Turn *turn = moveDB->Get(sendTurn);
			for (int i = 0; i < turn->playerCount; ++i)
			{
				move = turn->moves[i];
				Sync::Check(move->player->id);
				Sync::Check(move->data[0]);
				sprintf(msg, "%s %d", move->data, move->player->id);
				conn->MakeRequest(msg);
			}
			if (sendTurn == leaveTurn)
				left = true;
			++sendTurn;
		}
	}
}

void Player::Join(int start)
{
	joined = true;
	storeTurn = start;
}
