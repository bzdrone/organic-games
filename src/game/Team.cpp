#include "Common.h"
#include "Team.h"
#include "Session.h"
#include "Player.h"
#include "Ship.h"

Team Team::teams[MAX_TEAMS];

Player *Team::GetPlayer(void)
{
	PlayerList &list = *session->playerList;
	PlayerList::iterator i;
	for (i = list.begin(); i != list.end(); ++i)
	{
		Player *player = *i;
		Ship *ship = player->ship;
		if (ship == NULL)
			continue;
		if (ship->team == this)
			return player;
	}
	return NULL;
}
