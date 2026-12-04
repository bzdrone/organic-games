#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Move.h"
#include "Player.h"
#include "Session.h"
#include "Error.h"
#include "Log.h"
#include "System.h"

#define DO_TRACE 0

const int MAX_PLAYERS = 32;

struct Turn {
	int turn;
	int count;
	Move *moves[MAX_PLAYERS];
};
typedef deque<Turn> TurnList;

struct MoveInfo {
	MoveInfo(int t, Move *m)
	{
		turn = t;
		move = m;
	}
	int turn;
	Move *move;
};
typedef list<MoveInfo> MoveList;

class MoveDB1 : public MoveDB {
public:
	MoveDB1();
	~MoveDB1();

	// keep our player list current
	void UpdatePlayers(void);

	// try to store a turn
	void StoreTurn();

	virtual void Store(Move *m);
	virtual void Request(Move *m);
//	virtual Move *Get(int turnNumber, int pId);
	virtual bool IsReady(int turnNumber);
	virtual bool IsPredicted(int turnNumber);
	virtual void PlayTurn(int turnNumber);
	virtual int GetPredictCount(void);
	virtual int GetPlayerCount(void);
	virtual void AddPlayer(int pId);

	// list of players in the game for the next stored move
	PlayerList players;

	MoveList moves;
	TurnList turns;
	MoveQueue requests;
	int deletedTurns;
};

/*
the player list is the players in the next stored move
*/

typedef vector<Player *> PlayerArray;

MoveDB *moveDB;

static int doTrace = DO_TRACE;

void MoveDB::Init(void)
{
	moveDB = new MoveDB1();
}

void MoveDB::Clean(void)
{
	delete moveDB;
}

MoveDB::~MoveDB()
{
}

MoveDB1::MoveDB1(void)
{
	if (session == NULL)
		return;
	// add server player to list
	Player *p = session->FindPlayer(0);
	players.push_back(p);
	//
	deletedTurns = 0;
}

MoveDB1::~MoveDB1()
{
}

void MoveDB1::UpdatePlayers(void)
{
	Turn &turn = turns.back();
	for (int i = 0; i < turn.count; ++i)
	{
		Move *m = turn.moves[i];
		switch (m->type) {
		case MT_ENTER:
			{
				Player *p = session->FindPlayer(m->joinId);
				players.push_back(p);
			}
			break;
		case MT_LEAVE:
			players.Remove(m->pId);
			break;
		default:
			break;
		}
	}
}

void MoveDB1::StoreTurn(void)
{
	int turnNumber = turns.size() + deletedTurns;
	//
	MoveList::iterator i;
	// collect all moves for this turn
	Turn turn;
	turn.count = 0;
	for (i = moves.begin(); i != moves.end(); ++i)
	{
		MoveInfo &info = *i;
		Assert(info.turn >= deletedTurns);
		if (info.turn == turnNumber)
			turn.moves[turn.count++] = info.move;
	}
	// see if they are all in
	if (turn.count < (int)players.size())
		return;

	// i wonder if it is possible for moves from players that have quit to be left
	// in the move list. that would throw off the count

	// store turn
	turn.turn = turnNumber;
	turns.push_back(turn);
	// remove stored moves
	for (int j = 0; j < turn.count; ++j)
	{
		Move *m = turn.moves[j];
		for (i = moves.begin(); i != moves.end(); ++i)
		{
			MoveInfo &info = *i;
			if (info.move == m)
			{
				moves.erase(i);
				break;
			}
		}
	}
	// update players in game
	UpdatePlayers();
}

void MoveDB1::Store(Move *m)
{
	// debug
	if (m->pId == 2)
		System::Nop();
	//
	MoveList::iterator i;
	// figure out what turn we are storing
	int turnNumber = -1;
	if (doTrace)
		debugLog.Print("moves\n");
	for (i = moves.begin(); i != moves.end(); ++i)
	{
		MoveInfo &info = *i;
		if (doTrace)
			debugLog.Print("pId %d, turn %d\n", info.move->pId, info.turn);
		if ((info.move->pId == m->pId) && (info.turn > turnNumber))
			turnNumber = info.turn;
	}
	if (turnNumber == -1)
	{
		// shouldn't we use this calculation all the time?
		// nope.
		// maybe it would be more clear to take the turns size
		// plus the number of previously stored moves by this player
		turnNumber = (int)turns.size() + deletedTurns - 1;
	}
	++turnNumber;
	if (doTrace)
		debugLog.Print("move %d\n", turnNumber);
	// store it
	moves.push_back(MoveInfo(turnNumber, m));
	// see if a request should be popped
	if (requests.size() > 0)
	{
		Move *req = requests.front();
		if (req->pId == m->pId)
		{
			requests.pop_front();
			delete req;
		}
	}
	// try to store a turn
	if (turnNumber == turns.size() + deletedTurns)
		StoreTurn();
}

void MoveDB1::Request(Move *m)
{
	requests.push_back(m);
	session->SetMove(m);
}

#if 0
Move *MoveDB1::Get(int turnNumber, int pId)
{
	// clamp the turn number to a turn that is ready
	if (turnNumber >= turns.size())
		turnNumber = turns.size() - 1;
	// get a reference to the desired turn
	Turn &turn = turns[turnNumber];
	// find the matching player
	for (int i = 0; i < turn.count; ++i)
	{
		Move *m = turn.moves[i];
		if (m->pId == pId)
		{
			// return player's move
			return m;
		}
	}
	// this shouldn't happen
	return NULL;
}
#endif

bool MoveDB1::IsReady(int turnNumber)
{
	int turnReady = turns.size() + deletedTurns - 1;
	bool ready = turnNumber <= turnReady;
	if (ready)
	{
		int turnKill = turnNumber - 1;
		turnKill -= deletedTurns;
		if (turnKill == 0)
		{
			turns.pop_front();
			++deletedTurns;
		}
	}
	return ready;
}

bool MoveDB1::IsPredicted(int turnNumber)
{
	int total = turns.size() + deletedTurns + requests.size();
	return turnNumber < total;
}

int MoveDB1::GetPredictCount(void)
{
	return requests.size();
}

int MoveDB1::GetPlayerCount(void)
{
	return players.size();
}

void MoveDB1::PlayTurn(int turnNumber)
{
	bool ready;
	Turn *turnPtr;
	Turn partTurn;
	if (turnNumber < (int)turns.size() + deletedTurns)
	{
		ready = true;
		turnPtr = &turns[turnNumber - deletedTurns];
	}
	else
	{
		ready = false;
		// start with the latest full turn
		if (turns.size() == 0)
			partTurn.count = 0;
		else
			partTurn = turns.back();
		// replace the local move with the matching requested move
		int t = turnNumber - (turns.size() + deletedTurns);
		if (t < (int)requests.size())
		{
			Move *m = requests[t];
			for (int i = 0; i < partTurn.count; ++i)
			{
				if (partTurn.moves[i]->pId == m->pId)
				{
					partTurn.moves[i] = m;
					break;
				}
			}
		}
		turnPtr = &partTurn;
	}
	Turn &turn = *turnPtr;
	PlayerArray joined;
	PlayerArray left;
	for (int i = 0; i < turn.count; ++i)
	{
		Move *m = turn.moves[i];
		// maybe this should be player = playerList.Find(m->pId);
		// the player makeing the move should be in playerList
		// wbp
		Player *player = session->FindPlayer(m->pId);
		switch (m->type) {
		case MT_JOIN:
			break;
		case MT_ENTER:
			{
				Player *p = session->FindPlayer(m->joinId);
				// strcpy(p->name, m->data);
				joined.push_back(p);
			}
			break;
		case MT_LEAVE:
			left.push_back(player);
			break;
		case MT_MOVE:
			if (m->pId != 0)
				player->GetMove(m->data);
			break;
		}
	}
	PlayerArray::iterator j;
	for (j = joined.begin(); j != joined.end(); ++j)
	{
		Player *p = *j;
		p->Join(turnNumber);
	}
	for (j = left.begin(); j != left.end(); ++j)
	{
		Player *p = *j;
		p->Leave(turnNumber);
	}
}

void MoveDB1::AddPlayer(int pId)
{
	Player *p = session->FindPlayer(pId);
	players.push_back(p);
}
