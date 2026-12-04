#ifndef STATICOBJECT_H
#define STATICOBJECT_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Object.h"

class StaticObject : public Object {
public:
	StaticObject(void);
	~StaticObject();

	virtual void Init(Dist x, Dist y);
	virtual void Load(void);
	virtual void Draw(void);

	char *spriteName;
	int sId;
};

#endif
