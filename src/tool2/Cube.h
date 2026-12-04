#ifndef _Cube_
#define _Cube_

#include "Object.h"

class Cube : public Object {
public:
	virtual void Init(Vector &pos);
	virtual void Move(void);
	virtual void Draw(void);

	float spin;
};

#endif
