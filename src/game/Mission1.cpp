#include "Common.h"
#include "Mission1.h"
#include "Object.h"
#include "World.h"
#include "Options.h"
#include "Font.h"
#include "Palette.h"
#include "Video.h"
#include "Timer.h"
#include "Input.h"
#include "Team.h"
#include "Session.h"
#include "Player.h"

#include "Ship.h"
#include "Cargo.h"
#include "Tree.h"

typedef list<Ship *> ShipList;

static Cargo *cargo;
static Font *font;
static ShipList shipList;

static void SetShip(void);

inline int DSq(Vec2 &p0, Vec2 &p1)
{
	int dx = p1.x - p0.x;
	int dy = p1.y - p0.y;
	return dx*dx + dy*dy;
}

void Mission1::Init(void)
{
	Options::Load("mission1");
	cargoCount = 0;
	rightCargo = true;
	//
	ship = NULL;
	Vec2 pos;
	//
	Options::Get("mission1/cargo1/x", pos.x, 0);
	Options::Get("mission1/cargo1/y", pos.y, 0);
	cargo = (Cargo *)Object::Create("cargo");
	cargo->Init(M2CM(pos.x), M2CM(pos.y), 0);
	//
	Tree *tree;
	Options::Get("mission1/tree1/x", pos.x, 0);
	Options::Get("mission1/tree1/y", pos.y, 0);
	tree = (Tree *)Object::Create("tree");
	tree->Init(M2CM(pos.x), M2CM(pos.y), 0);
	//
	Options::Get("mission1/tree2/x", pos.x, 0);
	Options::Get("mission1/tree2/y", pos.y, 0);
	tree = (Tree *)Object::Create("tree");
	tree->Init(M2CM(pos.x), M2CM(pos.y), 0);
	//
	font = Font::Alloc("courier", 12);
	int red = Palette::GetCommon()->Find(Color(255,0,0));
	font->SetColor(red);
	font->Load(video);
}

void Mission1::Join(Player *p)
{
	Vec2 pos;
	Options::Get("mission1/player/x", pos.x, 0);
	Options::Get("mission1/player/y", pos.y, 0);
	Ship *ship = (Ship *)Object::Create("ship");
	ship->Init(M2CM(pos.x), M2CM(pos.y), 0);
	p->SetShip(ship);
	// find which teams are in use
	unsigned int usedTeams = 0;
	ShipList::iterator i;
	for (i = shipList.begin(); i != shipList.end(); ++i)
	{
		Ship *ship = *i;
		int team = ship->team->GetNumber();
		usedTeams |= (1 << team);
	}
	// find empty team
	int j;
	for (j = 0; j < MAX_TEAMS; ++j)
	{
		if ((usedTeams & (1 << j)) == 0)
			break;
	}
	ship->team = Team::GetTeam(j);
	//
	shipList.push_back(ship);
	Mission::Join(p);
	SetShip();
}

void Mission1::Leave(Player *p)
{
	Mission::Leave(p);
	ShipList::iterator i;
	for (i = shipList.begin(); i != shipList.end(); ++i)
	{
		Ship *ship = *i;
		if (ship->player == p)
		{
			p->SetShip(NULL);
			shipList.erase(i);
			Object::Destroy(ship);
			break;
		}
	}
	SetShip();
}

void Mission1::DestroyObject(Object *o)
{
	// if ship destroyed
	if (o->classId == 'SHIP')
	{
		Ship *oldShip = (Ship *)o;
		// and ship is player controlled
		if (oldShip->player)
		{
			// remove ship from list
			ShipList::iterator i;
			for (i = shipList.begin(); i != shipList.end(); ++i)
			{
				Ship *ship = *i;
				if (ship == oldShip)
				{
					shipList.erase(i);
					break;
				}
			}
			// build new one for player
			Vec2 pos;
			Options::Get("mission1/player/x", pos.x, 0);
			Options::Get("mission1/player/y", pos.y, 0);
			Ship *newShip = (Ship *)Object::Create("ship");
			newShip->Init(M2CM(pos.x), M2CM(pos.y), 0);
			newShip->player = oldShip->player;
			oldShip->player = NULL;
			SetShip();
		}
	}
	Mission::DestroyObject(o);
}

void Mission1::Update(void)
{
	// check if ship hits cargo
	{
		ShipList::iterator i;
		for (i = shipList.begin(); i != shipList.end(); ++i)
		{
			Ship *ship = *i;
			if (DSq(ship->pos, cargo->pos) < M2CM(5)*M2CM(5))
			{
				if (++cargoCount == 3)
				{
	 				Win();
					return;
				}
				Object::Destroy(cargo);
				rightCargo = !rightCargo;
				Vec2 pos;
				if (rightCargo)
				{
					Options::Get("mission1/cargo1/x", pos.x, 0);
					Options::Get("mission1/cargo1/y", pos.y, 0);
				}
				else
				{
					Options::Get("mission1/cargo2/x", pos.x, 0);
					Options::Get("mission1/cargo2/y", pos.y, 0);
				}
				cargo = (Cargo *)Object::Create("cargo");
				cargo->Init(M2CM(pos.x), M2CM(pos.y), 0);
			}
		}
	}
	Mission::Update();
	char timeStr[64];
	sprintf(timeStr, "Time: %.2f\n", World::timer->GetTime() / 1000.0);
	int x0 = 5;
	int y0 = 5;
	int x1, y1;
	font->Draw(x0, y0, x1, y1, timeStr);
	y0 = y1 + 2;
	font->Draw(x0, y0, x1, y1, "Objective: pick up cargo");
	y0 = y1 + 2;

	char msg[] = "urdljfss";
	for (int i = 0; i < 8; ++i)
	{
		if (Input::IsDown((Input::ControlButton)i))
			msg[i] += 'A' - 'a';
	}

	font->Draw(x0, y0, x1, y1, "input: ");
	x1 += 2;
	font->Draw(x1, y0, x1, y1, msg);
}

static void SetShip(void)
{
	if (shipList.empty())
	{
		ship = NULL;
		return;
	}
	ship = shipList.front();
	ShipList::iterator i;
	for (i = shipList.begin(); i != shipList.end(); ++i)
	{
		Ship *curShip = *i;
		if ((curShip->player != NULL) && (curShip->player->id == session->playerId))
		{
			ship = curShip;
			break;
		}
	}
}
