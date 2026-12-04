#ifndef SHIP_H
#define SHIP_H

#include "Object.h"

class Player;

/*
	This is a class for a player controlled object
*/

class Ship : public Object {
public:
	Ship(void);
	virtual ~Ship();

	virtual void Init(int x, int y, int dir);

	virtual void Move(void);
	virtual void Draw(void);

	virtual void GetRect(int &x0, int &y0, int &x1, int &y1);

	Player *player;

	int upId;
	int rightId;
	int downId;
	int leftId;
};

#endif
