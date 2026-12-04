#include "Common.h"

#include "Display.h"
#include "Font.h"
#include "Interface.h"
#include "Palette.h"
#include "App.h"
#include "Mission.h"
#include "Player.h"

class TST1Display : public Display {
public:
	TST1Display(void) : Display("TST1Display")
	{
	}

	virtual void Init(void)
	{
		normalFont = Interface::AllocFont("courier", 12, Color(255, 255, 255));
	}

	virtual void Clean(void)
	{
		Interface::FreeFont(normalFont);
	}

	virtual void Draw(void)
	{
		if (App::state != AS_GAME)
			return;
		if ((mission == NULL) || (mission->type != 'TST1'))
			return;
		PlayerList &list = *session->playerList;
		if (list.empty())
			return;
		int x0 = 5;
		int y0 = 30;
		int x1, y1;
		normalFont->Draw(x0, y0, x1, y1, "Player Points");
		y0 = y1 + 4;
		PlayerList::iterator i;
		for (i = list.begin(); i != list.end(); i++)
		{
			char msg[128];
			Player *player = *i;
			if (player->name[0] == 0)
				continue;
			sprintf(msg, "%s %d", player->name, player->kills);
			normalFont->Draw(x0, y0, x1, y1, msg);
			y0 = y1 + 2;
		}
	}

	Font *normalFont;
};

static TST1Display tst1Display;
