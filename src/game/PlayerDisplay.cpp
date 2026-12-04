#include "Common.h"
#include "Display.h"
#include "Font.h"
#include "Video.h"
#include "Palette.h"
#include "Player.h"
#include "Session.h"

class PlayerDisplay : public Display {
	virtual void Init(void);
	virtual void Clean(void);
	virtual void Draw(void);

	Font *font;
};

static PlayerDisplay playerDisplay;

void PlayerDisplay::Init(void)
{
	font = Font::Alloc("courier", 12);
	int white = Palette::GetCommon()->Find(Color(255,255,255));
	font->SetColor(white);
	font->Load(video);
}

void PlayerDisplay::Clean(void)
{
	Font::Free(font);
}

void PlayerDisplay::Draw(void)
{
	if (session->playerList == NULL)
		return;
	PlayerList &list = *session->playerList;
	if (list.empty())
		return;
	int x0 = 5;
	int y0 = 100;
	int x1, y1;
	font->Draw(x0, y0, x1, y1, "Players");
	y0 = y1 + 4;
	PlayerList::iterator i;
	for (i = list.begin(); i != list.end(); i++)
	{
		char msg[128];
		Player *player = *i;
		if (player->name[0] == 0)
			continue;
		sprintf(msg, "%s %d/%d", player->name, player->kills, player->deaths);
		font->Draw(x0, y0, x1, y1, msg);
		y0 = y1 + 2;
	}
}
