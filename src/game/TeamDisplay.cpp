#include "Common.h"
#include "Display.h"
#include "Font.h"
#include "Interface.h"
#include "Palette.h"
#include "Player.h"
#include "Team.h"
#include "App.h"

const int START_X = 200;
const int START_Y = 200;

class TeamDisplay : public Display {
public:

	TeamDisplay(void) : Display("Team")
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
		int team = player->team;
		if (team == 0)
			return;
		int x1, y1;
		char msg[64];
		sprintf(msg, "Gold: %d", Teams::GetTeam(team)->gold);
		font->Draw(START_X, START_Y, x1, y1, msg);
	}

	Font *font;
};

TeamDisplay xteamDisplay;
