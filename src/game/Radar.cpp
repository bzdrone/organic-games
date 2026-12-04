// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Common.h"
#include "Display.h"
#include "Object.h"
#include "Sprite.h"
#include "Video.h"
#include "World.h"
#include "App.h"
#include "Ship.h"
#include "Team.h"
#include "Camera.h"
#include "Mission.h"

static bool Show(Object *o);

static int radarCount;

class Radar : public Display {
public:
	enum {
		RED, GREEN, BLUE, WHITE, LAST
	};

	Radar() : Display("Radar")
	{
		slot = radarCount++;
	}

	virtual void Init(void)
	{
		dot[RED] = Sprite::Alloc("red_dot");
		dot[GREEN] = Sprite::Alloc("green_dot");
		dot[BLUE] = Sprite::Alloc("blue_dot");
		dot[WHITE] = Sprite::Alloc("white_dot");
	}

	virtual void Draw(void)
	{
		if (App::state != AS_GAME)
			return;
		if ((mission == NULL) || (mission->type != 'GAM1'))
			return;
		Dist worldLeft = Dist(-100);
		Dist worldTop = Dist(50);
		Dist worldBottom = 0;
		Dist worldOrigX = 0;

		int radarHeight = 20;

		int screenLeft = 0;
		int screenRight = 320;
		int screenOrigX = (screenRight + screenLeft) / 2;
		int screenTop = 0;

		float scale = (float)radarHeight / (worldTop - worldBottom);

		int localTeam;
		if (App::GetLocalPlayer(slot))
			localTeam = App::GetLocalPlayer(slot)->team;
		else
			localTeam = 0;

		int n = Objects::count;
		for (int i = 0; i < n; i++)
		{
			Object *o = Objects::Get(i);
			if (o == NULL)
				continue;
			if (Show(o))
			{
				const Vec2 &pos = o->GetPos();
				int x = screenOrigX + (int)((pos.x - worldOrigX) * scale) + (int)camera->screenOrigin.x;
				int y = screenTop + (int)((worldTop - pos.y) * scale);
				int sId;
				bool isLocalPlayer = false;
				if (o->GetClassId() == 'SHIP')
				{
					Object *vehicle = (Ship *)o;
					if (vehicle->GetPlayer() == App::GetLocalPlayer(0))
						isLocalPlayer = true;
				}
				if (isLocalPlayer)
					sId = dot[WHITE];
				else if (o->GetTeam() == localTeam)
					sId = dot[GREEN];
				else
					sId = dot[RED];
				video->DrawSprite(sId, x, y, true);
			}
			o->Unlock();
		}
	}

	int slot;
	int dot[LAST];
};

Radar radar[2];

static bool Show(Object *o)
{
	switch (o->GetClassId())
	{
	default:
		return true;
	case 'BULT':
	case 'BOMB':
		return false;
	}
}
