#include "Common.h"
#include "Move.h"
#include "Player.h"
#include "Session.h"

const int MAX_PLAYERS = 32;

struct Turn {
	int count;
	Move *moves[MAX_PLAYERS];
};
typedef vector<Turn> TurnList;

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
	MoveDB1(Session *game);
	~MoveDB1();
	void UpdatePlayers(void);

	virtual void Store(Move *m);
	virtual Move *Get(int turnNumber, int pId);
	virtual bool IsReady(int turnNumber);

	PlayerList players;
	MoveList moves;
	TurnList turns;
};

MoveDB *MoveDB::Build(Session *game)
{
	return new MoveDB1(game);
}

MoveDB::~MoveDB()
{
}

void MoveDB1::UpdatePlayers(void)
{
	Turn &turn = turns.back();
	for (int i = 0; i < turn.count; ++i)
	{
		Move *m = turn.moves[i];
		switch (m->type) {
		case MT_JOIN:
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

MoveDB1::MoveDB1(Session *s)
{
	session = s;
	// add server player to list
	Player *p = session->FindPlayer(0);
	players.push_back(p);
}

MoveDB1::~MoveDB1()
{
}

void MoveDB1::Store(Move *m)
{
	MoveList::iterator i;
	// figure out what turn we are storing
	int turnNumber = -1;
	for (i = moves.begin(); i != moves.end(); ++i)
	{
		MoveInfo &info = *i;
		if ((info.move->pId == m->pId) && (info.turn > turnNumber))
			turnNumber = info.turn;
	}
	if (turnNumber == -1)
		turnNumber = (int)turns.size() - 1;
	++turnNumber;
	// store it
	moves.push_back(MoveInfo(turnNumber, m));
	// collect all moves for this turn
	Turn turn;
	turn.count = 0;
	for (i = moves.begin(); i != moves.end(); ++i)
	{
		MoveInfo &info = *i;
		if (info.turn == turnNumber)
			turn.moves[turn.count++] = info.move;
	}
	// see if they are all in
	if (turn.count == players.size())
	{
		// store turn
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
}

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

bool MoveDB1::IsReady(int turnNumber)
{
	return turns.size() > turnNumber;
}
