#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Base.h"
#include "World.h"
#include "Log.h"
#include "Brain.h"
#include "Player.h"
#include "Clock.h"

class CBase : public Base {
public:
	CBase()
	{
		spriteName = "house";
		classId = 'BASE';
	}

	~CBase()
	{
		if (brain)
			delete brain;
	}

	virtual void Init(Dist x, Dist y)
	{
		StaticObject::Init(x, y);
		clsnType = Collision::CT_RECT;
		lastTruckTime = 0;
		brain = Brain::Create("base");
		brain->Init(this);
		fireTime = 0;
	}

	virtual void Draw(void)
	{
		StaticObject::Draw();
	}

	virtual Controls *GetControls(void)
	{
		return &controls;
	}

	void Think(void)
	{
		brain->Think();
	}

	void Move(void)
	{
		if (controls.fire && (world->GetTime() > fireTime + S2T(5)))
		{
			fireTime = world->GetTime();
			Object *missile = Object::Create("missile");
			missile->Init(pos.x, pos.y + Dist(3));
			missile->SetTeam(team);
		}

		DoSoldier();

		// see if we hit something
		Collision info;
		if (Collision::Check(this, info))
		{
			Object *hit = info.obj;
			if (hit != NULL)
			{
				if (hit->GetClassId() == 'SHIP')
				{
					// we hit a ship
					if (hit->GetTeam() != team)
					{
						hit->Hit(100, this);
					}
				}
				else if (hit->GetClassId() == 'TRUK')
				{
					if (hit->GetTeam() == team)
					{
						// we hit our own truck
					}
					else
					{
						// an enemy truck hit us
						Hit(1000, hit);
					}
				}
			}
		}
	}

	virtual void GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1)
	{
		Dist width = Dist(6);
		Dist height = Dist(3);
		x0 = pos.x - width / 2;
		y0 = pos.y;
		x1 = x0 + width;
		y1 = y0 + height;
	}

	virtual void Hit(int hp, Object *src)
	{
		if (src->GetClassId() != 'TRUK')
			hp = 0;
		ObjectRef oRef(this);
		StaticObject::Hit(hp, src);
		if (oRef != ObjectRef(this))
			consoleLog.Print("base destroyed\n");
	}

	virtual void Build(unsigned int sig)
	{
		switch (sig)
		{
		case 'SLDR':
			soldierCount = 3;
			soldierTime = world->GetTime();
			break;
		}
	}

	void DoSoldier(void)
	{
		if (soldierCount > 0)
		{
			if (world->GetTime() >= soldierTime)
			{
				Object *soldier = Object::Create("soldier");
				soldier->Init(pos.x, pos.y);
				soldier->SetTeam(team);

				--soldierCount;
				soldierTime += S2T(3);
			}
		}
	}

	Time fireTime;
	Time lastTruckTime;
	Brain *brain;
	Controls controls;

	int soldierCount;
	Time soldierTime;
};

Object *CreateBase(void)
{
	return new CBase();
}
