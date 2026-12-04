#ifndef _Target_
#define _Target_

#include "Object.h"

class Target : public Object {
public:
	virtual void Draw(void);
	virtual void Render(void);
};

#endif
