#ifndef MOVE_H
#define MOVE_H

class Session;

enum MoveType {
	MT_JOIN,
	MT_LEAVE,
	MT_MOVE
};

// this class represents a move
class Move {
public:
	// player that made the move
	int pId;

	// what type of move this is
	MoveType type;

	// id of player joining (type == MT_JOIN)
	int joinId;

	// what move was made (type == MT_MOVE)
	char data[10];
};

// this is a class for storing moves
class MoveDB {
public:
	// create a move data base
	static MoveDB *Build(Session *session);

	virtual ~MoveDB();

	// store a move
	virtual void Store(Move *m) = 0;

	// retrieve a move
	virtual Move *Get(int turnNumber, int pId) = 0;

	// have all moves for a turn been stored
	virtual bool IsReady(int turnNumber) = 0;

	// what session am i storing
	Session *session;
};

#endif
