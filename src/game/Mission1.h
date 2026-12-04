#ifndef MISSION1_H
#define MISSION1_H

#include "Mission.h"

class Mission1 : public Mission {
public:
	virtual void Init(void);
	virtual void Update(void);
	virtual void Join(Player *p);
	virtual void Leave(Player *p);
	virtual void DestroyObject(Object *o);

	int cargoCount;
	bool rightCargo;
};

#endif
