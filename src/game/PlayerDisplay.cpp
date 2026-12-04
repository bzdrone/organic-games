#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Display.h"
#include "Font.h"
#include "Player.h"
#include "Session.h"
#include "Interface.h"
#include "Palette.h"
#include "Ship.h"
#include "Team.h"
#include "App.h"
#include "Camera.h"
#include "Mission.h"

class PlayerDisplay : public Display {
public:
	PlayerDisplay(void) : Display("Player")
	{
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

	virtual void Draw(void)
	{
		if (session->playerList == NULL)
			return;
		if (App::state != AS_GAME)
			return;
		if ((mission == NULL) || (mission->type != 'GAM1'))
			return;
		PlayerList &list = *session->playerList;
		if (list.empty())
			return;
		int x0 = 5;
		int y0 = 30;
		int x1, y1;
		normalFont->Draw(x0, y0, x1, y1, "Players Kills/Deaths Team");
		y0 = y1 + 4;
		PlayerList::iterator i;
		for (i = list.begin(); i != list.end(); i++)
		{
			char msg[128];
			Player *player = *i;
			if (player->name[0] == 0)
				continue;
			Object *vehicle = player->vehicle;
			int team = vehicle ? vehicle->GetTeam() : -1;
			sprintf(msg, "%s %d/%d %d", player->name, player->kills, player->deaths, team);
			Font *font;
			if (player == App::GetLocalPlayer(0))
				font = hiliteFont;
			else
				font = normalFont;
			font->Draw(x0, y0, x1, y1, msg);
			y0 = y1 + 2;
			//
			if (vehicle)
			{
				Vec2 sPos = camera->Transform(vehicle->GetPos());
				int x0 = (int)sPos.x;
				int y0 = (int)sPos.y;
				font->Draw(x0, y0, x1, y1, player->name, false);
				int nameDx = x1 - x0;
				x0 -= nameDx / 2;
				font->Draw(x0, y0, x1, y1, player->name);
			}
		}
	}

	Font *normalFont;
	Font *hiliteFont;
};

static PlayerDisplay playerDisplay;
