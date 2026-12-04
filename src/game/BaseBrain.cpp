#include "Common.h"

#include "Brain.h"
#include "Player.h"
#include "Object.h"
#include "Vec2.h"
#include "World.h"

static bool Interesting(Object *o);

class BaseBrain : public Brain {
public:
	BaseBrain(void);

	virtual void Init(Object *o);
	virtual void Think(void);

	int state;
};

Brain *CreateBaseBrain(void)
{
	return new BaseBrain();
}

BaseBrain::BaseBrain(void)
{
	classId = 'BASE';
}

void BaseBrain::Init(Object *o)
{
	Brain::Init(o);
	state = 0;
}

void BaseBrain::Think(void)
{
	Controls &controls = *obj->GetControls();
	memset(&controls, 0, sizeof(controls));
	switch (state)
	{
	case 0:
		{
			for (int i = 0; i < Objects::count; i++)
			{
				Object *o = Objects::Get(i);
				if (!o)
					continue;
				if ((o->GetTeam() != obj->GetTeam()) && Interesting(o))
				{
					Vec2 diff = o->GetPos() - obj->GetPos();
					Dist dSq = Dot(diff, diff);
					if (dSq < Dist(30)*Dist(30))
						controls.fire = 1;
				}
				o->Unlock();
				if (controls.fire)
					break;
			}
		}
		break;
	}
}

static bool Interesting(Object *o)
{
	switch (o->GetClassId())
	{
	case 'SHIP':
		return true;
	default:
		return false;
	}
}
