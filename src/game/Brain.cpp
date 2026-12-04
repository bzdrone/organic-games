#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Brain.h"
#include "Error.h"
#include "Storage.h"

struct BrainClassInfo {
	char *name;
	unsigned int classId;
	Brain *(*CreateFn)(void);
};

Brain *CreateShipBrain(void);
Brain *CreateBaseBrain(void);
Brain *CreateMissileBrain(void);
Brain *CreateTankBrain(void);
Brain *CreateSoldierBrain(void);

Brain *CreateTST1PaddleBrain(void);

BrainClassInfo brainClassTable[] = {
	{ "ship", 'SHIP', CreateShipBrain },
	{ "base", 'BASE', CreateBaseBrain },
	{ "missile", 'MISL', CreateMissileBrain },
	{ "tank", 'TANK', CreateTankBrain },
	{ "soldier", 'SLDR', CreateSoldierBrain },

	{ "tst1paddle", 'PADL', CreateTST1PaddleBrain }
};

static int nextId = 0;

Brain *Brain::CreateFast(int i)
{
	if (i < 0)
		return NULL;
	Brain *b = (*brainClassTable[i].CreateFn)();
	return b;
}

int Brain::FindClass(unsigned int classId)
{
	int i;
	for (i = 0; i < SIZEOF(brainClassTable); i++)
	{
		if (brainClassTable[i].classId == classId)
			break;
	}
	if (i == SIZEOF(brainClassTable))
		return -1;
	return i;
}

int Brain::FindClass(char *name)
{
	int i;
	for (i = 0; i < SIZEOF(brainClassTable); i++)
	{
		if (strcmp(brainClassTable[i].name, name) == 0)
			break;
	}
	if (i == SIZEOF(brainClassTable))
		return -1;
	return i;
}

Brain *Brain::Create(char *type)
{
	int i = FindClass(type);
	return CreateFast(i);
}

Brain *Brain::Create(unsigned int classId)
{
	int i = FindClass(classId);
	return CreateFast(i);
}

Brain::Brain(void)
{
}

Brain::~Brain()
{
}

void Brain::Init(Object *o)
{
	id = ++nextId;
	obj = o;
}

Object *Brain::SetObject(Object *o)
{
	Object *oldObj = obj;
	obj = o;
	return oldObj;
}

void Brain::Think(void)
{
}

void Brain::Load(void)
{
}

void Brain::Save(void)
{
}

const int MAX_BRAINS = 64;
const int MAX_BRAIN_SIZE = 1024;
static char brainBuffer[MAX_BRAINS * MAX_BRAIN_SIZE];

Brain *Brains::ptrs[MAX_BRAINS];
int Brains::count = 0;

void *Brain::operator new(size_t size)
{
	Assert(size <= MAX_BRAIN_SIZE);
	int i;
	for (i = 0; i < Brains::count; ++i)
	{
		if (Brains::ptrs[i] == NULL)
			break;
	}
	if (i == Brains::count)
	{
		// Assert(brains::count < MAX_BRAINS);
		++Brains::count;
	}
	Brain *ptr = (Brain *)&brainBuffer[i * MAX_BRAIN_SIZE];
	ptr->index = i;
	Brains::ptrs[i] = ptr;
	return ptr;
}

void Brain::operator delete(void *p)
{
	Brain *ptr = (Brain *)p;
	ptr->id = 0;
	Brains::ptrs[ptr->index] = NULL;
	while ((Brains::count > 0) && (Brains::ptrs[Brains::count-1] == NULL))
		--Brains::count;
}

void Brains::Init(void)
{
	count = 0;
}

void Brains::Clean(void)
{
}

void Brains::Store(void)
{
	StoreData(count);
	StoreData(ptrs);
	StoreData(brainBuffer);
}

void Brains::Think(void)
{
	for (int i = 0; i < count; ++i)
	{
		Brain *b = ptrs[i];
		if (b)
			b->Think();
	}
}
