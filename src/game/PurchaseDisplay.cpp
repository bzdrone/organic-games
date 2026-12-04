#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Display.h"
#include "Interface.h"
#include "App.h"
#include "Input.h"
#include "Palette.h"
#include "Font.h"
#include "Team.h"
#include "Player.h"
#include "Mission.h"
#include "Camera.h"

static char *menu[] = {
	"Cancel",
	"Tank",
	"Soldier",
	"Truck"
};

static int purchaseCount = 0;

typedef Input::Controls InputControls;

class PurchaseDisplay : public Display {
public:
	enum State {
		DISABLED,
		INACTIVE,
		ACTIVE
	};

	PurchaseDisplay() : Display("Purchase")
	{
		state = DISABLED;
		doInit = true;
		impulse = NULL;
		slot = purchaseCount++;
	}

	virtual void Init(void)
	{
		normalFont = Interface::AllocFont("courier", 12, Color(255, 255, 255));
		hiliteFont = Interface::AllocFont("courier", 12, Color(255, 0, 0));
	}

	virtual void Clean(void)
	{
		Interface::FreeFont(normalFont);
		Interface::FreeFont(hiliteFont);
	}

	bool CanBuild(unsigned int sig)
	{
		Player *player = App::GetLocalPlayer(slot);
		assert(player != NULL);
		Team *team = Teams::GetTeam(player->team);
		return team->CanBuild(sig);
	}

	void DoSelection(void)
	{
		switch (selected) {
		case 0:
			// cancel
			break;
		case 1:
			// build tank
			if (!CanBuild('TANK'))
				break;
			impulse = "BT";
			break;
		case 2:
			// build soldier
			if (!CanBuild('SLDR'))
				break;
			impulse = "BS";
			break;
		case 3:
			// build demolition truck
			if (!CanBuild('TRUK'))
				break;
			impulse = "BD";
			break;
		}
	}

	void SendImpulse(void)
	{
		if (impulse == NULL)
			return;
		if (*impulse == 0)
		{
			impulse = NULL;
			return;
		}
		input->controls[slot].impulse = *impulse++;
	}

	void ClearControls(void)
	{
		lastControls.buttons =
			(1 << Input::D_UP) |
			(1 << Input::D_DOWN) |
			(1 << Input::SELECT) |
			(1 << Input::START);
	}

	void DetectEdge(InputControls &controls)
	{
		InputControls save = controls;
		controls.buttons = controls.buttons & ~lastControls.buttons;
		lastControls = save;
	}

	virtual void Sample(void)
	{
		InputControls controls = input->controls[slot];
		DetectEdge(controls);
		switch (state)
		{
		case DISABLED:
			if (doInit)
			{
				doInit = false;
			}
			if ((App::state == AS_GAME) && (mission->type == 'GAM1'))
			{
				doInit = true;
				state = INACTIVE;
				break;
			}
			break;
		case INACTIVE:
			if (doInit)
			{
				doInit = false;
				ClearControls();
			}
			if (controls.buttons & (1 << Input::SELECT))
			{
				state = ACTIVE;
				doInit = true;
				break;
			}
			if (App::state != AS_GAME)
			{
				doInit = true;
				state = DISABLED;
				break;
			}
			break;
		case ACTIVE:
			if (doInit)
			{
				doInit = false;
				selected = 0;
				ClearControls();
			}
			if ((controls.buttons & (1 << Input::SELECT)) || (controls.buttons & (1 << Input::T_B)))
			{
				DoSelection();
				state = DISABLED;
				doInit = true;
				break;
			}
			else if (controls.buttons & (1 << Input::D_DOWN))
				++selected;
			else if (controls.buttons & (1 << Input::D_UP))
				--selected;
			if (selected < 0)
				selected = SIZEOF(menu) - 1;
			else if (selected >= SIZEOF(menu))
				selected = 0;
			if (App::state != AS_GAME)
			{
				doInit = true;
				state = DISABLED;
				break;
			}
			break;
		}
		SendImpulse();
	}

	virtual void Draw(void)
	{
		if (state != ACTIVE)
			return;

		if (Interface::curPlayer != slot)
			return;

		int x0 = 240 + (int)camera->screenOrigin.x;
		int y0 = 60;
		for (int i = 0; i < SIZEOF(menu); i++)
		{
			int x1 = x0 + 50 + (int)camera->screenOrigin.x;
			int y1 = y0 + 15;
			Font *font = (i == selected) ? hiliteFont : normalFont;
			font->Draw(x0, y0, x1, y1, menu[i]);
			y0 += 20;
		}

	}

	State state;
	bool doInit;
	Font *normalFont;
	Font *hiliteFont;
	int selected;
	char *impulse;
	InputControls lastControls;
	int slot;
};

PurchaseDisplay purchaseDisplay[2];
