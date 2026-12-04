#ifndef BULLET_H
#define BULLET_H

#include "Object.h"

class Bullet : public Object {
public:
	Bullet(void);
	~Bullet();

	virtual void Init(int x, int y, int d);
	virtual void Move(void);
	virtual void Draw(void);

	virtual void GetRect(int &x0, int &y0, int &x1, int &y1);

	// id of my sprite
	int sId;

	// my velocity
	Vec2 vel;

	// time to live
	int ttl;
};

#endif
