#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Brain.h"
#include "Controls.h"
#include "Object.h"
#include "World.h"

class MissileBrain : public Brain {
public:
	MissileBrain();

	virtual void Think(void);
};

Brain *CreateMissileBrain(void)
{
	return new MissileBrain();
}

static Object *ChooseTarget(Object *me);
static bool Interesting(Object *target);

MissileBrain::MissileBrain(void)
{
	classId = 'MISL';
}

void MissileBrain::Think(void)
{
	Controls &controls = *obj->GetControls();
	memset(&controls, 0, sizeof(controls));

	// choose target
	Object *target = ChooseTarget(obj);

	if (target)
	{
		// head towards target
		Vec2 targetCenter;
		Dist targetRadius;
		target->GetTargetCircle(targetCenter, targetRadius);
		targetCenter = targetCenter + target->GetPos();
		Vec2 diff = targetCenter - obj->GetPos();

		if (diff.x < Dist(-1))
			controls.left = true;
		else if (diff.x > Dist(1))
			controls.right = true;


		if (diff.y < Dist(-1))
			controls.down = true;
		else if (diff.y > Dist(1))
			controls.up = true;

	}
	else
	{
		// head towards middle of world
		Vec2 diff = Vec2(Dist(0), Dist(10)) - obj->GetPos();

		if (diff.x < -Dist(1))
			controls.left = true;
		else if (diff.x > Dist(1))
			controls.right = true;


		if (diff.y < Dist(-1))
			controls.down = true;
		else if (diff.y > Dist(1))
			controls.up = true;
	}

}

static Object *ChooseTarget(Object *me)
{
	Object *best = NULL;
	Dist bestDistSq = Dist(200)*Dist(200);
	for (int i = 0; i < Objects::count; i++)
	{
		Object *o = Objects::Get(i);
		if (!o)
			continue;
		if ((o->GetTeam() != me->GetTeam()) && Interesting(o))
		{
			Vec2 diff = o->GetPos() - me->GetPos();
			Dist distSq = Dot(diff, diff);
			if (distSq < bestDistSq)
			{
				if (best)
					best->Unlock();
				best = o;
				bestDistSq = distSq;
				best->Lock();
			}
		}
		o->Unlock();
	}
	return best;
}

static bool Interesting(Object *target)
{
	switch (target->GetClassId())
	{
	case 'TANK':
	case 'SHIP':
	case 'TRUK':
		break;
	default:
		return false;
	}
	return true;
}
