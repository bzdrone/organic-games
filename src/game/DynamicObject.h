#ifndef DYNAMICOBJECT_H
#define DYNAMICOBJECT_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Object.h"

class DynamicObject : public Object {
public:
	DynamicObject(void);

	virtual void Init(Dist x, Dist y);

	virtual void Save(void);
	virtual void Load(void);
};

#endif
