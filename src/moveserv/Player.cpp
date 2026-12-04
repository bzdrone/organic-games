#include "Common.h"

// public domain code written by Drone <uubp@earthlink.net>

#include "Player.h"
#include "Connection.h"
#include "MoveDB.h"
#include "Sync.h"
#include "Log.h"

static char *DataDup(char *data);

sv_Player::sv_Player(Connection *c, char *pName)
{
	conn = c;
	strcpy(name, pName);
	state = PS_JOINING;
	sendTurn = 0;
	storeTurn = -1;
	leaveTurn = -1;
}

sv_Player::~sv_Player()
{
	delete conn;
}

void sv_Player::Add(FileSet *fs)
{
	conn->Add(fs);
}

void sv_Player::Update(void)
{
	char msg[512];
	sv_Move *move;
	// receive and store moves
	while (conn->HasReply())
	{
		conn->GetReply(msg);
		switch (msg[0]) {
		case 'l':
			leaveTurn = storeTurn;
		case 'm':
			move = new sv_Move();
			move->player = this;
			move->turnNumber = storeTurn;
			move->data = DataDup(msg);
			moveDB->Add(move);
			++storeTurn;
			break;
		default:
			break;
		}
	}
	// send turns
	if (moveDB)
	{
		while (moveDB->IsReady(sendTurn))
		{
			if (state == PS_LEFT)
				break;
			Sync::Check(sendTurn);
			sv_Turn *turn = moveDB->Get(sendTurn);
			for (int i = 0; i < turn->playerCount; ++i)
			{
				move = turn->moves[i];
				Sync::Check(move->player->id);
				Sync::Check(move->data[0]);
				sprintf(msg, "%s %d", move->data, move->player->id);
				conn->MakeRequest(msg);
			}
			sprintf(msg, "d %d", moveDB->GetTurnSkew(this));
			conn->MakeRequest(msg);
			if (sendTurn == leaveTurn)
				state = PS_LEFT;
			++sendTurn;
		}
	}
	if ((state == PS_PLAYING) && conn->IsClosed())
	{
		// fake leave move on lost connection
		leaveTurn = storeTurn;
		sprintf(msg, "l %d", id);
		move = new sv_Move();
		move->player = this;
		move->turnNumber = storeTurn;
		move->data = DataDup(msg);
		moveDB->Add(move);
		++storeTurn;
	}
}

void sv_Player::JoinGame(int start)
{
	state = PS_ENTERING;
	sendTurn = start;
}

void sv_Player::EnterGame(int start)
{
	state = PS_PLAYING;
	storeTurn = start;
}

static char *DataDup(char *data)
{
	if ((data[0] == 'm') && (data[1] == 'D'))
	{
		int size = data[2] - 'A';
		char *dup = (char *)malloc(size + 2);
		memcpy(dup, data, size);
		return dup;
	}
	else
	{
		return strdup(data);
	}
}
