#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Brain.h"
#include "Controls.h"
#include "Object.h"
#include "World.h"
#include "Team.h"

class TankBrain : public Brain {
public:
	TankBrain();

	virtual void Think(void);
};

Brain *CreateTankBrain(void)
{
	return new TankBrain();
}

static Object *ChooseTarget(Object *me);
static bool Interesting(Object *target);
static Vec2 FindAttackDir(Object *me);

TankBrain::TankBrain(void)
{
	classId = 'TANK';
}

void TankBrain::Think(void)
{
	Controls &controls = *obj->GetControls();
	memset(&controls, 0, sizeof(controls));

	// choose target and fire
	Object *target = ChooseTarget(obj);
	if (target)
	{
		controls.fire = true;
		return;
	}

	// head towards enemy
	Vec2 attackDir = FindAttackDir(obj);
	if (attackDir.x > 0)
		controls.right = true;
	else
		controls.left = true;
}

static Object *ChooseTarget(Object *me)
{
	Object *best = NULL;
	Dist bestDistSq = Dist(25)*Dist(25);
	for (int i = 0; i < Objects::count; i++)
	{
		Object *o = Objects::Get(i);
		if (!o)
			continue;
		if (o->GetTeam() == me->GetTeam())
			continue;
		if (!Interesting(o))
			continue;
		Vec2 diff = o->GetPos() - me->GetPos();
		if (diff.y > Dist(3))
			continue;
		Dist distSq = Dot(diff, diff);
		if (distSq >= bestDistSq)
			continue;
		Dist dot = Dot(diff, me->GetDir());
		if (dot < Dist(0.80))
			continue;
		best = o;
		bestDistSq = distSq;
	}
	return best;
}

static bool Interesting(Object *target)
{
	switch (target->GetClassId())
	{
	case 'TRUK':
	case 'SHIP':
	case 'SLDR':
	case 'TANK':
		break;
	default:
		return false;
	}
	return true;
}

static Vec2 FindAttackDir(Object *me)
{
	Object *myBase = NULL;
	Object *hisBase = NULL;
	for (int i = 0; i < Objects::count; i++)
	{
		Object *o = Objects::Get(i);
		if (!o)
			continue;
		if (o->GetClassId() != 'BASE')
			continue;
		if (o->GetTeam() == me->GetTeam())
			myBase = o;
		else
			hisBase = o;
	}
	if (myBase && hisBase)
	{
		Vec2 diff = hisBase->GetPos() - myBase->GetPos();
		if (diff.x > 0)
			return Vec2::right;
		else
			return Vec2::right * -1;
	}
	// this is wrong but it shouldnt matter yet
	return Vec2::right;
}
