#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Brain.h"
#include "Controls.h"
#include "Team.h"
#include "Object.h"
#include "World.h"
#include "Hooks.h"
#include "Error.h"

static Object *FindTarget(Object *me);
static Vec2 FindAttackDir(Object *me);
static bool Interesting(Object *target);

class SoldierBrain : public Brain {
public:
	SoldierBrain(void)
	{
	}

	virtual void Think(void)
	{
		Controls &controls = *obj->GetControls();
		memset(&controls, 0, sizeof(controls));

		Object *target = FindTarget(obj);
		if (target)
		{
			controls.fire = true;
			return;
		}

		Vec2 attackDir = FindAttackDir(obj);
		if (attackDir.x < 0)
			controls.left = true;
		else
			controls.right = true;
	}

};

Brain *CreateSoldierBrain(void)
{
	return new SoldierBrain();
}

static Object *FindTarget(Object *me)
{
	for (int i = 0; i < Objects::count; i++)
	{
		Object *target = Objects::Get(i);
		if (!target)
			continue;
		if (target->GetTeam() == me->GetTeam())
			continue;
		if (!Interesting(target))
			continue;
		Vec2 targetCenter;
		Dist targetRadius;
		target->GetTargetCircle(targetCenter, targetRadius);
		targetCenter = targetCenter + target->GetPos();
		Vec2 diff(targetCenter - me->GetPos());
		Dist dot = Dot(diff, me->GetDir());
		if (dot < Dist(1))
			continue;
		if (dot > Dist(15))
			continue;
		if (diff.y > Dist(5))
			continue;
		return target;
	}
	return NULL;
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

static bool Interesting(Object *target)
{
	switch (target->GetClassId())
	{
	case 'TANK':
	case 'SLDR':
	case 'TRUK':
		return true;
	default:
		return false;
	}
}

static void SoldierTest(void)
{
	Vec2 myPos(0, 0);
	Vec2 hisPos(Dist(10), 0);
	Vec2 myDir(Vec2::right);
	Vec2 diff = hisPos - myPos;
	Dist dot = Dot(myDir, diff);
	Dist answer = Dist(10);
	Assert(dot == answer);
}

struct SoldierModule {
	SoldierModule(void)
	{
		AddHook(HT_INIT, SoldierTest, HS_ANY);
	}
};

// static SoldierModule soldierModule;
