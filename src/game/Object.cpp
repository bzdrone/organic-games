#include "Common.h"
#include "Object.h"
#include "Sprite.h"
#include "Ship.h"
#include "Cargo.h"
#include "Tree.h"
#include "Bullet.h"
#include "Team.h"
#include "Mission.h"
#include "Player.h"

Object *Object::objects[MAX_OBJECTS];

Object *Object::Create(char *type)
{
	Object *o = NULL;
	if (strcmp(type, "ship") == 0)
		o = new Ship();
	else if (strcmp(type, "cargo") == 0)
		o = new Cargo();
	else if (strcmp(type, "tree") == 0)
		o = new Tree();
	else if (strcmp(type, "bullet") == 0)
		o = new Bullet();
	if (mission)
		mission->CreateObject(o);
	return o;
}

void Object::Destroy(Object *o)
{
	if (mission)
		mission->DestroyObject(o);
	delete o;
}

Object::Object()
{
	index = -1;
	for (int i = 0; i < MAX_OBJECTS; ++i)
	{
		if (objects[i] == NULL)
		{
			index = i;
			objects[index] = this;
			break;
		}
	}
	// don't do anything expensive here because it should just be overwritten
	// by a call to Init or Load
	classId = 'OBJ\0';
}

Object::~Object()
{
	if (index >= 0)
		objects[index] = NULL;
}

void Object::Init(int x, int y, int d)
{
	pos.x = x;
	pos.y = y;
	dir = d;
	hitPoints = 1000;
	collisionType = Collision::CT_NONE;
	team = Team::GetTeam(0);
}

void Object::Save(void)
{
}

void Object::Load(void)
{
}

void Object::Think(void)
{
}

void Object::Move(void)
{
}

void Object::Draw(void)
{
}

void Object::Hit(int hp, Object *src)
{
	hitPoints -= hp;
	if (hitPoints < 0)
	{
		// credit kill
		Team *killTeam = src->team;
		if (killTeam != NULL)
		{
			Player *killPlayer = killTeam->GetPlayer();
			++killPlayer->kills;
		}
		// credit death
		Team *deathTeam = team;
		if (deathTeam != NULL)
		{
			Player *deathPlayer = deathTeam->GetPlayer();
			++deathPlayer->deaths;
		}
		// remove object
		Destroy(this);
	}
}

void Object::GetRect(int &x0, int &y0, int &x1, int &y1)
{
	x0 = pos.x;
	y0 = pos.y;
	x1 = x0;
	y1 = y0;
}

void Object::GetCircle(int &x, int &y, int &r)
{
	x = pos.x;
	y = pos.y;
	r = 1;
}

bool Object::CollideSpecial(Object *o)
{
	return false;
}

void Object::Init(void)
{
	Sprite::Init();
	for (int i = 0; i < MAX_OBJECTS; ++i)
		objects[i] = NULL;
}

void Object::Clean(void)
{
	for (int i = 0; i < MAX_OBJECTS; ++i)
	{
		Object *&obj = objects[i];
		if (obj)
		{
			Destroy(obj);
			obj = NULL;
		}
	}
	Sprite::Clean();
}
