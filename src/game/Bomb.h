#ifndef BOMB_H
#define BOMB_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "DynamicObject.h"

class Bomb : public DynamicObject {
public:
	Bomb(void);
	~Bomb();

	virtual void Init(Dist x, Dist y);

	virtual void Save(void);
	virtual void Load(void);

	virtual void Move(void);
	virtual void Draw(void);

	virtual void GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1);

	// id of my sprite
	int sId;

	// time to live
	Time ttl;
};

#endif
