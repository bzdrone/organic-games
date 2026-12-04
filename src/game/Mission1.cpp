#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Mission.h"
#include "Object.h"
#include "World.h"
#include "Options.h"
#include "Font.h"
#include "Palette.h"
#include "Timer.h"
#include "Input.h"
#include "Team.h"
#include "Session.h"
#include "Player.h"
#include "Display.h"
#include "Interface.h"
#include "App.h"
#include "Brain.h"
#include "Clock.h"
#include "Bank.h"
#include "Camera.h"
#include "Shell.h"
#include "Video.h"

#include "Ship.h"

typedef list<Ship *> ShipList;

class Mission1 : public Mission {
public:
	Mission1(void);
	~Mission1();

	virtual void Init(void);
	virtual void Update(void);
	virtual void Store(void);
	virtual void Join(Player *p);
	virtual void Leave(Player *p);
	virtual void DestroyObject(Object *o);
	virtual void Save(void);
	virtual void Load(void);

	Object *cargo1;
	Object *cargo2;
	ObjectRef cargoRef1;
	ObjectRef cargoRef2;
	Time cargoTime1;
	Time cargoTime2;
	ShipList shipList;

	int JoinEmptyTeam(void);
	int JoinSmallerTeam(void);

	void SpawnShip(Player *p);

	Brain *teamBrain[MAX_TEAMS];

	int moneyInc;
	Time moneyTime;
	Time moneyTimeInc;
};

Mission *CreateMission1(void)
{
	return new Mission1();
}

class Msn1TeamBrain : public Brain {
public:
	Msn1TeamBrain(int t);

	virtual void Think(void);

	void DoTank(Object *base);
	void DoTruck(Object *base);

	int teamNum;

	Object *tank;
	ObjectRef tankRef;
	int tankState;
	Time tankTime;
	int tankCount;

	int truckTanks;
	Time truckTime;

};

inline Dist DSq(Vec2 &p0, Vec2 &p1)
{
	Dist dx = p1.x - p0.x;
	Dist dy = p1.y - p0.y;
	return dx*dx + dy*dy;
}

Mission1::Mission1(void)
{
	type = 'GAM1';
}

Mission1::~Mission1()
{
	for (int i = 0; i < MAX_TEAMS; i++)
	{		
		if (teamBrain[i])
			delete teamBrain[i];
	}
}

void Mission1::Init(void)
{
	Mission::Init();

	for (int i = 0; i < MAX_TEAMS; i++)
		teamBrain[i] = NULL;

	if (shell->localPlayerCount == 2)
		video->SetSize(320*2, 240);
	else
		video->SetSize(320, 240);

	Camera::Create("SideScroller", 0);
	if (shell->localPlayerCount == 2)
		Camera::Create("SideScroller", 1);

	Options::Load("mission1");
	//
	Vec2 pos;
	//
	Options::Get("mission1/cargo1/x", pos.x, 0);
	Options::Get("mission1/cargo1/y", pos.y, 0);
	cargo1 = Object::Create("cargo");
	cargo1->Init(pos.x, pos.y);
	cargoRef1.Set(cargo1);
	cargoTime1 = 0;
	//
	Options::Get("mission1/cargo2/x", pos.x, 0);
	Options::Get("mission1/cargo2/y", pos.y, 0);
	cargo2 = Object::Create("cargo");
	cargo2->Init(pos.x, pos.y);
	cargoRef2.Set(cargo2);
	cargoTime2 = 0;
	//
	Object *tree;
	Options::Get("mission1/tree1/x", pos.x, 0);
	Options::Get("mission1/tree1/y", pos.y, 0);
	tree = Object::Create("tree");
	tree->Init(pos.x, pos.y);
	//
	Options::Get("mission1/tree2/x", pos.x, 0);
	Options::Get("mission1/tree2/y", pos.y, 0);
	tree = Object::Create("tree");
	tree->Init(pos.x, pos.y);

	Options::Get("mission1/base1/x", pos.x, 0);
	Options::Get("mission1/base1/y", pos.y, 0);
	Object *o = Object::Create("base");
	o->Init(pos.x, pos.y);
	o->SetTeam(1);

	Options::Get("mission1/base2/x", pos.x, 0);
	Options::Get("mission1/base2/y", pos.y, 0);
	o = Object::Create("base");
	o->Init(pos.x, pos.y);
	o->SetTeam(2);

	Dist x0, y0, x1, y1;
	Options::Get("mission1/bounds/x0", x0, Dist(-1000));
	Options::Get("mission1/bounds/y0", y0, Dist(0));
	Options::Get("mission1/bounds/x1", x1, Dist(1000));
	Options::Get("mission1/bounds/y1", y1, PIX2D(240));
	world->bounds = Rect2(x0, y0, x1, y1);

	for (int i = 0; i < MAX_TEAMS; i++)
		teamBrain[i] = new Msn1TeamBrain(i);

	moneyInc = 1;
	moneyTime = 0;
	moneyTimeInc = S2T(1);
}

int Mission1::JoinEmptyTeam(void)
{
	// find which teams are in use
	unsigned int usedTeams = 1;
	ShipList::iterator i;
	for (i = shipList.begin(); i != shipList.end(); ++i)
	{
		Ship *ship = *i;
		int team = ship->GetTeam();
		usedTeams |= (1 << team);
	}
	// find empty team
	int j;
	for (j = 0; j < MAX_TEAMS; ++j)
	{
		if ((usedTeams & (1 << j)) == 0)
			break;
	}
	return j;
}

int Mission1::JoinSmallerTeam(void)
{
	// players join team 1 or 2, find out who has less players
	int team1Players = 0;
	int team2Players = 0;
	ShipList::iterator i;
	for (i = shipList.begin(); i != shipList.end(); ++i)
	{
		Ship *ship = *i;
		if (ship->GetTeam() == 1)
			++team1Players;
		else if (ship->GetTeam() == 2)
			++team2Players;
	}
	if (team2Players < team1Players)
		return 2;
	else
		return 1;
}

void Mission1::SpawnShip(Player *p)
{
	Vec2 pos;
	if (p->GetTeam() == 1)
	{
		Options::Get("mission1/player1/x", pos.x, 0);
		Options::Get("mission1/player1/y", pos.y, 0);
	}
	else
	{
		Options::Get("mission1/player2/x", pos.x, 0);
		Options::Get("mission1/player2/y", pos.y, 0);
	}
	Ship *ship = (Ship *)Object::Create("ship");
	ship->Init(pos.x, pos.y);
	ship->SetTeam(p->GetTeam());
	p->SetVehicle(ship);
	//
	shipList.push_back(ship);
}

void Mission1::Join(Player *p)
{
	int team = JoinSmallerTeam();
//	team = JoinEmptyTeam();
	p->team = team;
	SpawnShip(p);
	Mission::Join(p);
}

void Mission1::Leave(Player *p)
{
	Mission::Leave(p);
	ShipList::iterator i;
	for (i = shipList.begin(); i != shipList.end(); ++i)
	{
		Ship *ship = *i;
		if (ship->GetPlayer() == p)
		{
			p->SetVehicle(NULL);
			shipList.erase(i);
			Object::Destroy(ship);
			break;
		}
	}
}

void Mission1::DestroyObject(Object *o)
{
	// if ship destroyed
	if (o->GetClassId() == 'SHIP')
	{
		Ship *oldShip = (Ship *)o;
		// and ship is player controlled
		Player *player = oldShip->GetPlayer();
		if (player != NULL)
		{
			// remove ship from list
			ShipList::iterator i = find(shipList.begin(), shipList.end(), oldShip);
			shipList.erase(i);
			// build new one for player
			Vec2 pos;
			Options::Get("mission1/player/x", pos.x, 0);
			Options::Get("mission1/player/y", pos.y, 0);
			Ship *newShip = (Ship *)Object::Create("ship");
			newShip->Init(pos.x, pos.y);
			newShip->SetTeam(oldShip->GetTeam());
			shipList.push_back(newShip);
			player->SetVehicle(newShip);
		}
	}
	// if base destroyed
	else if (o->GetClassId() == 'BASE')
	{
		Win();
	}
	Mission::DestroyObject(o);
}

void Mission1::Update(void)
{
	// check if cargo gets used
	if (cargoTime1 != 0)
	{
		if (world->GetTime() > cargoTime1)
		{
			Vec2 pos;
			Options::Get("mission1/cargo1/x", pos.x, 0);
			Options::Get("mission1/cargo1/y", pos.y, 0);
			cargo1 = Object::Create("cargo");
			cargo1->Init(pos.x, pos.y);
			cargoRef1.Set(cargo1);
			cargoTime1 = 0;
		}
	}
	else
	{
		if (cargoRef1 != ObjectRef(cargo1))
		{
			cargoTime1 = world->GetTime() + Time(3);
		}
	}
	if (cargoTime2 != 0)
	{
		if (world->GetTime() > cargoTime2)
		{
			Vec2 pos;
			Options::Get("mission1/cargo2/x", pos.x, 0);
			Options::Get("mission1/cargo2/y", pos.y, 0);
			cargo2 = Object::Create("cargo");
			cargo2->Init(pos.x, pos.y);
			cargoRef2.Set(cargo2);
			cargoTime2 = 0;
		}
	}
	else
	{
		if (cargoRef2 != ObjectRef(cargo2))
		{
			cargoTime2 = world->GetTime() + S2T(3);
		}
	}

	// give the teams some money to work with
	if (world->GetTime() > moneyTime)
	{
		for (int t = 0; t < MAX_TEAMS; t++)
		{
			Team *team = Teams::GetTeam(t);
			team->gold += moneyInc;
		}
		moneyTime += moneyTimeInc;
	}

	Mission::Update();
}

void Mission1::Store(void)
{
	Mission::Store();
	StoreData(cargo1);
	StoreData(cargo2);
	StoreData(cargoRef1);
	StoreData(cargoRef2);
	unsigned int n = shipList.size();
	Storage::Store(&n, sizeof(n));
	while (shipList.size() > n)
		shipList.pop_back();
	while (shipList.size() < n)
		shipList.push_back(NULL);
	ShipList::iterator i;
	for (i = shipList.begin(); i != shipList.end(); i++)
	{
		Ship *&ship = *i;
		Storage::Store(&ship, sizeof(ship));
	}
	StoreData(moneyTime);
	StoreData(moneyInc);
	StoreData(moneyTimeInc);
}

void Mission1::Save(void)
{
	Mission::Save();
	ShipList::iterator i;
	for (i = shipList.begin(); i != shipList.end(); ++i)
	{
		Ship *ship = *i;
		StoreData(ship->id);
	}
	int nullId = 0;
	StoreData(nullId);
	int cargoId = 0;
	if (cargo1)
		cargoId = cargo1->GetId();
	StoreData(cargoId);
	cargoId = 0;
	if (cargo2)
		cargoId = cargo2->GetId();
	StoreData(cargoId);
}

void Mission1::Load(void)
{
	Options::Load("mission1");
	Mission::Load();
	while (true)
	{
		int shipId;
		StoreData(shipId);
		if (shipId == 0)
			break;
		Ship *ship = (Ship *)Objects::Find(shipId);
		shipList.push_back(ship);
	}
	int cargoId;
	StoreData(cargoId);
	cargo1 = Objects::Find(cargoId);
	cargoRef1.Set(cargo1);
	StoreData(cargoId);
	cargo2 = Objects::Find(cargoId);
	cargoRef2.Set(cargo2);
}

Msn1TeamBrain::Msn1TeamBrain(int t)
{
	teamNum = t;
	tankState = 0;
	tankCount = 0;
	truckTanks = 3;
	truckTime = 0;
}

void Msn1TeamBrain::Think(void)
{
	int i;
	bool found;

	Team *teamPtr = Teams::GetTeam(teamNum);
	Player *p = teamPtr->GetPlayer();
	if (p != NULL)
		return;
	int team = teamNum;

	// find our base
	found = false;
	for (i = 0; i < Objects::count; i++)
	{
		Object *o = Objects::Get(i);
		if (o)
		{
			if ((o->GetTeam() == team) && (o->GetClassId() == 'BASE'))
			{
				o->Unlock();
				found = true;
				break;
			}
			o->Unlock();
		}
	}

	if (!found)
		return;
	Object *base = Objects::Get(i);

	// make sure we have a helicopter
	found = false;
	for (i = 0; i < Objects::count; i++)
	{
		Object *o = Objects::Get(i);
		if (o)
		{
			if ((o->GetTeam() == team) && (o->GetClassId() == 'SHIP'))
			{
				found = true;
				o->Unlock();
				break;
			}
			o->Unlock();
		}
	}
	if (!found)
	{
		Object *ship = Object::Create("ship");
		Vec2 pos = base->GetPos();
		pos.y += Dist(5);
		ship->Init(pos.x, pos.y);
		ship->SetTeam(team);
		ship->Unlock();
	}

	DoTank(base);
	DoTruck(base);

	base->Unlock();
}

void Msn1TeamBrain::DoTank(Object *base)
{
	switch (tankState)
	{
	case 0:
		// set timer
		tankTime = world->GetTime() + S2T(1);
		tankState = 1;
		break;
	case 1:
		// wait
		if (world->GetTime() >= tankTime)
		{
			// build
			tank = Object::Create("tank");
			Vec2 pos = base->GetPos();
			tank->Init(pos.x, pos.y);
			tank->SetTeam(base->GetTeam());
			tankState = 2;
			tankRef.Set(tank);
			++tankCount;
			tankTime = world->GetTime() + S2T(15);
			break;
		}
		break;
	case 2:
		// watch for death
		if (!(tankRef == tank))
		{
 			tankState = 3;
			break;
		}
		break;
	case 3:
		// make sure we dont build too fast
		if (world->GetTime() >= tankTime)
		{
			tankState = 0;
			break;
		}
		break;
	}
}

void Msn1TeamBrain::DoTruck(Object *base)
{
	// build one truck for every 3 tanks
	if (tankCount >= truckTanks)
	{
		truckTanks += 3;
		// delay the build
		truckTime = world->GetTime() + S2T(5);
	}
	// check if its time to build
	if ((truckTime != 0) && (world->GetTime() >= truckTime))
	{
		Object *truck = Object::Create("truck");
		Vec2 pos = base->GetPos();
		truck->Init(pos.x, pos.y);
		truck->SetTeam(base->GetTeam());
		truckTime = 0;
	}
}

class MissionDisplay : public Display
{
public:
	MissionDisplay(void) : Display("Mission")
	{
	}

	virtual void Init(void)
	{
		font = Interface::AllocFont("courier", 12, Color(255, 0, 0));
	}

	virtual void Clean(void)
	{
		Interface::FreeFont(font);
	}

	virtual void Draw(void)
	{
		if (App::state != AS_GAME)
			return;
		if (world == NULL)
			return;
		//
		char timeStr[64];
		sprintf(timeStr, "Time: %.2f\n", world->timer->GetTime());
		int x0 = 5;
		int y0 = 5;
		int x1, y1;
		font->Draw(x0, y0, x1, y1, timeStr);
		if (false)
		{
			y0 = y1 + 2;
			font->Draw(x0, y0, x1, y1, "Objective: pick up cargo");
			y0 = y1 + 2;
			//
			char msg[] = "urdljfss";
			for (int i = 0; i < 8; ++i)
			{
				if (input->IsDown((Input::Button)i))
					msg[i] += 'A' - 'a';
			}
			//
			font->Draw(x0, y0, x1, y1, "input: ");
			x1 += 2;
			font->Draw(x1, y0, x1, y1, msg);
		}
	}

	Font *font;
};

static MissionDisplay missionDisplay;
