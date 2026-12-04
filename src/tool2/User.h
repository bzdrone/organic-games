#ifndef _User_
#define _User_

#include "Object.h"

class User : public Object {
public:
	virtual void Init(Vector &pos);

	virtual void Move(void);
	virtual void Draw(void);

private:
	float targetDist;
};

#endif
