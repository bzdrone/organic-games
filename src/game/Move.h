#ifndef MOVE_H
#define MOVE_H

enum MoveType {
	MT_JOIN,	// player joined game
	MT_ENTER,	// player entered game (ie will start making moves)
	MT_LEAVE,	// player left the game
	MT_MOVE
};

enum {
	MAX_MOVE_DATA = 256
};

// this class represents a move
class Move {
public:
	// player that made the move
	int pId;

	// what type of move this is
	MoveType type;

	// id of player joining (type == MT_JOIN) || (type == MT_ENTER)
	int joinId;

	// what move was made (type == MT_MOVE)
	char data[MAX_MOVE_DATA];
};

typedef deque<Move *> MoveQueue;

// this is a class for storing moves
class MoveDB {
public:
	static void Init(void);

	static void Clean(void);

	virtual ~MoveDB();

	// store a global move
	virtual void Store(Move *m) = 0;

	// store a local move
	virtual void Request(Move *m) = 0;

	// retrieve a move
	// virtual Move *Get(int turnNumber, int pId) = 0;

	// have all moves for a turn been stored?
	virtual bool IsReady(int turnNumber) = 0;
	// NOTE - after IsReady returns true, we are free to throw away
	// turn (turnNumber - 1)

	// has the local move for this turn been stored
	virtual bool IsPredicted(int turnNumber) = 0;

	// process the moves for a turn
	virtual void PlayTurn(int turnNumber) = 0;

	// return the number of turns local is ahead of global
	virtual int GetPredictCount(void) = 0;

	// find out how many players are in the game
	virtual int GetPlayerCount(void) = 0;

	// add initial players
	virtual void AddPlayer(int pId) = 0;
};

extern MoveDB *moveDB;

#endif
