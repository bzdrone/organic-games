#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Team.h"
#include "Player.h"
#include "Ship.h"
#include "Storage.h"
#include "Bank.h"
#include "Base.h"

Team Teams::teams[MAX_TEAMS];

void Teams::Init(void)
{
	for (int i = 0; i < MAX_TEAMS; i++)
	{
		teams[i].number = i;
		teams[i].gold = 0;;
	}
}

void Teams::Clean(void)
{
}

void Teams::Store(void)
{
	Storage::Store(teams, sizeof(teams));
}

void Teams::Save(void)
{
	StoreData(teams);
}

void Teams::Load(void)
{
	StoreData(teams);
}

Player *Team::GetPlayer(void)
{
	PlayerList::iterator i;
	for (i = players.begin(); i != players.end(); ++i)
	{
		Player *player = *i;
		Object *vehicle = player->vehicle;
		if (vehicle == NULL)
			continue;
		if (vehicle->GetTeam() == number)
			return player;
	}
	return NULL;
}

bool Team::CanBuild(unsigned int sig)
{
	switch (sig)
	{
	default:
		break;
	case 'TANK':
		if (gold >= 10)
			return true;
		break;
	case 'TRUK':
		if (gold >= 10)
			return true;
		break;
	case 'SLDR':
		if (gold >= 5)
			return true;
		break;
	}
	return false;
}

void Team::Build(unsigned int sig)
{
	// find team base
	Base *base = NULL;
	for (int i = 0; i < Objects::count; ++i)
	{
		Object *o = Objects::Get(i);
		if (!o)
			continue;
		if ((o->GetTeam() == number) && (o->GetClassId() == 'BASE'))
		{
			base = (Base *)o;
			break;
		}
		o->Unlock();
	}
	if (!base)
		return;
	// build unit at base
	Vec2 pos = base->GetPos();
	char *otype = NULL;
	int cost = 0;
	switch (sig) {
	case 'TRUK':
		otype = "truck";
		cost = 10;
		break;
	case 'SLDR':
		base->Build(sig);
		cost = 10;
		break;
	case 'TANK':
		otype = "tank";
		cost = 10;
		break;
	}
	if (otype)
	{
		gold -= cost;
		Object *obj = Object::Create(otype);
		obj->Init(pos.x, pos.y);
		obj->SetTeam(number);
		obj->Unlock();
	}
	base->Unlock();
}
