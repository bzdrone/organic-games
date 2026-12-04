#include "Common.h"

// written by Drone <uubp@earthlink.net> and placed in the public domain
// modified by [Steve] and placed in the public domain

//	Mods:
//	1. Bomb added.	Steve	11 Oct 2001.  

#include "Object.h"
#include "Sprite.h"
#include "Ship.h"
#include "Tree.h"
#include "Team.h"
#include "Mission.h"
#include "Player.h"
#include "Storage.h"
#include "App.h"
#include "Error.h"
#include "System.h"
#include "Sync.h"
#include "Record.h"

static int nextId = 0;

struct ObjectClassInfo {
	char *name;
	unsigned int classId;
	Object *(*CreateFn)(void);
};

Object *CreateBullet(void);
Object *CreateBomb(void);
Object *CreateMissile(void);

Object *CreateBase(void);
Object *CreateCargo(void);
Object *CreateTree(void);

Object *CreateShip(void);
Object *CreateTruck(void);
Object *CreateTank(void);
Object *CreateSoldier(void);

Object *CreateTST1Paddle(void);
Object *CreateTST1Ball(void);

ObjectClassInfo objectClassTable[] =
{
	{ "bullet", 'BULT', CreateBullet },
	{ "bomb", 'BOMB', CreateBomb },
	{ "missile", 'MISL', CreateMissile },

	{ "ship", 'SHIP', CreateShip },
	{ "truck", 'TRUK', CreateTruck },
	{ "tank", 'TANK', CreateTank },
	{ "soldier", 'SLDR', CreateSoldier },

	{ "cargo", 'CRGO', CreateCargo },
	{ "tree", 'TREE', CreateTree },
	{ "base", 'BASE', CreateBase },

	{ "tst1paddle", 'PADL', CreateTST1Paddle },
	{ "tst1ball", 'BALL', CreateTST1Ball },
};

Object *Object::CreateFast(int i)
{
	if (i < 0)
		return NULL;
	Object *o = (*objectClassTable[i].CreateFn)();
	if (mission)
		mission->CreateObject(o);
	return o;
}

int Object::FindClass(unsigned int classId)
{
	int i;
	for (i = 0; i < SIZEOF(objectClassTable); i++)
	{
		if (objectClassTable[i].classId == classId)
			break;
	}
	if (i == SIZEOF(objectClassTable))
		return -1;
	return i;
}

int Object::FindClass(char *name)
{
	int i;
	for (i = 0; i < SIZEOF(objectClassTable); i++)
	{
		if (strcmp(objectClassTable[i].name, name) == 0)
			break;
	}
	if (i == SIZEOF(objectClassTable))
		return -1;
	return i;
}

Object *Object::Create(char *type)
{
	int i = FindClass(type);
	return CreateFast(i);
}

Object *Object::Create(unsigned int classId)
{
	int i = FindClass(classId);
	return CreateFast(i);
}

void Object::Destroy(Object *o)
{
	if (mission)
		mission->DestroyObject(o);
	Player *p = o->GetPlayer();
	if (p)
		p->SetVehicle(NULL);
	delete o;
}

Object::Object()
{
	// don't do anything expensive here because it should just be overwritten
	// by a call to Init or Load
	classId = 'OBJ\0';
	id = 0;
}

Object::~Object()
{
}

void Object::Init(Dist x, Dist y)
{
	id = ++nextId;

	// use this to watch a particular object get created
	if ((Record::mode == REC_READ) && !App::predicting && (id == -1))
		System::Break();

	pos.x = x;
	pos.y = y;
	dir = Vec2::right;
	hitPoints = 1000;
	clsnType = Collision::CT_NONE;
	team = 0;
	vel = Vec2::zero;
}

void Object::Save(void)
{
	StoreData(id);
	StoreData(pos);
	StoreData(dir);
	StoreData(hitPoints);
	StoreData(clsnType);
	StoreData(team);
}

void Object::Load(void)
{
	StoreData(id);
	StoreData(pos);
	StoreData(dir);
	StoreData(hitPoints);
	StoreData(clsnType);
	StoreData(team);
}

void Object::Move(void)
{
}

void Object::Draw(void)
{
}

Controls *Object::GetControls(void)
{
	static Controls controls;
	return &controls;
}

void Object::Hit(int hp, Object *src)
{
	hitPoints -= hp;
	Sync::Check(hitPoints);
	if (hitPoints <= 0)
	{
		// credit kill
		Team *killTeam = Teams::GetTeam(src->GetTeam());
		if (killTeam != NULL)
		{
			Player *killPlayer = killTeam->GetPlayer();
			if (killPlayer)
				++killPlayer->kills;
		}
		// credit death
		Team *deathTeam = Teams::GetTeam(team);
		if (deathTeam != NULL)
		{
			Player *deathPlayer = deathTeam->GetPlayer();
			if (deathPlayer)
				++deathPlayer->deaths;
		}
		// remove object
		Destroy(this);
	}
}

void Object::GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1)
{
	x0 = pos.x;
	y0 = pos.y;
	x1 = x0;
	y1 = y0;
}

void Object::GetCircle(Dist &x, Dist &y, Dist &r)
{
	x = pos.x;
	y = pos.y;
	r = 1;
}

bool Object::CollideSpecial(Object *o)
{
	return false;
}

void Object::GetTargetCircle(Vec2 &center, Dist &radius)
{
	center = Vec2::zero;
	radius = 1;
}

bool Object::Valid(void)
{
	return Objects::Get(index) == this;
}

const int MAX_OBJECTS = 64;
const int MAX_OBJECT_SIZE = 1024;
static char objBuffer[MAX_OBJECTS*MAX_OBJECT_SIZE];

static Object *ptrs[MAX_OBJECTS];
int Objects::count = 0;

void *Object::operator new(size_t size)
{
	Assert(size <= MAX_OBJECT_SIZE);
	int i;
	for (i = 0; i < Objects::count; ++i)
	{
		if (ptrs[i] == NULL)
			break;
	}
	if (i == Objects::count)
	{
		// Assert(Objects::count < MAX_OBJECTS);
		++Objects::count;
	}
	Object *ptr = (Object *)&objBuffer[i * MAX_OBJECT_SIZE];
	ptr->index = i;
	ptrs[i] = ptr;
	return ptr;
}

void Object::operator delete(void *p)
{
	Object *ptr = (Object *)p;
	ptr->id = 0;
	ptrs[ptr->index] = NULL;
	while ((Objects::count > 0) && (ptrs[Objects::count-1] == NULL))
		--Objects::count;
}

void Objects::Init(void)
{
	for (int i = 0; i < MAX_OBJECTS; ++i)
		ptrs[i] = NULL;
	count = 0;
}

void Objects::Clean(void)
{
	for (int i = 0; i < Objects::count; ++i)
	{
		Object *&obj = ptrs[i];
		if (obj)
		{
			Object::Destroy(obj);
			obj = NULL;
		}
	}
	Assert(Objects::count == 0);
}

Object *Objects::Get(int index)
{
	return ptrs[index];
}

void Objects::Put(Object *obj)
{
}

void Objects::SetMember(int index, int offset, int size, void *data)
{
	Object *o = ptrs[index];
	char *p = (char *)o;
	p += offset;
	memcpy(p, data, size);
}

Object *Objects::Find(int id)
{
	if (id != 0)
	{
		for (int i = 0; i < Objects::count; ++i)
		{
			Object *&obj = ptrs[i];
			if (obj && obj->GetId() == id)
				return obj;
		}
	}
	return NULL;
}

void Objects::Store()
{
	Storage::Store(&nextId, sizeof(nextId));
	Storage::Store(&count, sizeof(count));
	Storage::Store(ptrs, sizeof(Object *) * MAX_OBJECTS);
	Storage::Store(objBuffer, sizeof(objBuffer));
}

void Objects::Save(void)
{
	for (int i = 0; i < Objects::count; ++i)
	{
		Object *obj = ptrs[i];
		if (obj)
		{
			StoreData(obj->classId);
			obj->Save();
		}
	}
	unsigned int classId = 0;
	StoreData(classId);
	StoreData(nextId);
}

void Objects::Load(void)
{
	while (true)
	{
		unsigned int classId;
		StoreData(classId);
		if (!classId)
			break;
		Object *o = Object::Create(classId);
		o->Load();
	}
	StoreData(nextId);
}

void Objects::Move(void)
{
	Sync::Check(count);
	for (int i = 0; i < count; ++i)
	{
		Object *o = Objects::Get(i);
		if (o)
		{
			Sync::Check(o->GetId());
			o->Move();
		}
	}
}
