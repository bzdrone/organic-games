#ifndef BASE_H
#define BASE_H

#include "StaticObject.h"

class Base : public StaticObject {
public:
	virtual void Build(unsigned int sig) = 0;
};

#endif
