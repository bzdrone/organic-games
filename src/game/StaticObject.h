#ifndef _StaticObject_
#define _StaticObject_

#include "Object.h"

class StaticObject : public Object {
public:
	StaticObject(void);
	~StaticObject();

	virtual void Init(int x, int y, int dir);
	virtual void Draw(void);

	char *spriteName;
	int sId;
};

#endif
