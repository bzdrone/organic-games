#ifndef MOVE_H
#define MOVE_H

class PlayerBase;

class Move {
public:
	~Move();

	// what turn is this move for
	int turnNumber;

	// what player made this move
	PlayerBase *player;

	// what is the content of the move
	char *data;
};

#endif
