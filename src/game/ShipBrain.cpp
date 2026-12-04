#include "Common.h"

#include "Brain.h"
#include "Ship.h"
#include "World.h"

class ShipBrain : public Brain {
public:
	virtual void Think(void);
};

Brain *CreateShipBrain(void)
{
	return new ShipBrain();
}

void ShipBrain::Think(void)
{
	Ship *ship = (Ship *)obj;
	Controls &controls = *obj->GetControls();
	Player *player = ship->GetPlayer();
	if (player != NULL)
	{
		controls = player->controls;
		return;
	}
	// set defaults
	memset(&controls, 0, sizeof(controls));
	// see if we are too low
	if (ship->GetPos().y < Dist(20))
		controls.up = 1;
	// find enemy base
	int team = obj->GetTeam();
	int i;
	bool found = false;
	for (i = 0; i < Objects::count; i++)
	{
		Object *o = Objects::Get(i);
		if (!o)
			continue;
		if ((o->GetClassId() == 'BASE') && (o->GetTeam() != team))
		{
			found = true;
			o->Unlock();
			break;
		}
		o->Unlock();
	}
	if (found)
	{
		Object *base = Objects::Get(i);
		Vec2 pos = base->GetPos();
		pos.x += Dist(10);	// account for bomb trajectory
		Vec2 diff = pos - ship->GetPos();
		if (diff.x < Dist(-2))
			controls.left = 1;
		if (diff.x > Dist(2))
			controls.right = 1;
		if ((diff.x <= Dist(2)) && (diff.x >= Dist(-2)))
		{
			// turn towards
			Dist dot = Dot(ship->GetDir(), Vec2::right);
			if (dot < Dist(0.80))
				controls.left = 1;
			// select bomb
			if (ship->currentWeapon != 1)
				controls.next = 1;
			// fire
			controls.fire = 1;
		}
		base->Unlock();
	}
}
