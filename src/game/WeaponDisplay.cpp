#include "Common.h"
#include "Display.h"
#include "Font.h"
#include "Interface.h"
#include "Palette.h"
#include "Player.h"
#include "Ship.h"
#include "App.h"
#include "Camera.h"

const int START_X = 200;
const int START_Y = 220;

class WeaponDisplay : public Display {
public:

	WeaponDisplay(void) : Display("Weapon")
	{
	}

	virtual void Init(void)
	{
		font = Interface::AllocFont("courier", 9, Color(255, 255, 255));
	}

	virtual void Clean(void)
	{
		Interface::FreeFont(font);
	}

	virtual void Draw(void)
	{
		int slot = Interface::curPlayer;
		if (slot < 0)
			return;

		Player *player = App::GetLocalPlayer(slot);
		if (player == NULL)
			return;
		Object *vehicle = player->GetVehicle();
		if (vehicle == NULL)
			return;
		if (vehicle->GetClassId() != 'SHIP')
		{
			vehicle->Unlock();
			return;
		}
		Ship *ship = (Ship *)vehicle;
		int x1, y1;
		char msg[64];
		char *wpn;
		int left;
		switch (ship->currentWeapon) {
		default:
		case 0:
			wpn = "Bullet";
			left = ship->bulletsLeft;
			break;
		case 1:
			wpn = "Bomb";
			left = ship->bombsLeft;
			break;
		case 2:
			wpn = "Missile";
			left = ship->missilesLeft;
			break;
		}
		sprintf(msg, "Wpn-%s-%d", wpn, left);
		font->Draw(START_X + (int)camera->screenOrigin.x, START_Y, x1, y1, msg);
		ship->Unlock();
	}

	Font *font;
};

static WeaponDisplay weaponDisplay;
