#ifndef OBJECT_H
#define OBJECT_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Vec2.h"
#include "Collision.h"
#include "Team.h"

class Player;
class Controls;
class Object;

// container for all objects in the world
class Objects {
public:
	// initialize this module
	static void Init(void);

	// cleanup this module
	static void Clean(void);

	// save or restore the state of all objects
	static void Store(void);

	// get object at index
	static Object *Get(int index);

	// release object
	static void Put(Object *obj);

	// max index + 1
	static int count;

	// find the object given an id
	static Object *Find(int id);

	// object write access
	static void SetMember(int index, int offset, int size, void *data);

	static void Save(void);
	static void Load(void);

	static void Move(void);
};

// base class for all objects in the world
class Object {
public:
	// create an object given a type
	static Object *Create(char *name);
	static Object *Create(unsigned int classId);
	static Object *CreateFast(int classIndex);

	// look up a class
	static int FindClass(char *type);
	static int FindClass(unsigned int classId);

	// destroy an object
	static void Destroy(Object *o);

	// memory management
	void *operator new(size_t size);
	void operator delete(void *ptr);

	Object(void);
	virtual ~Object();

	// initialize an object and place it at x,y and facing d
	virtual void Init(Dist x, Dist y);

	// load/save stuff
	virtual void Save(void);
	virtual void Load(void);

	// move based on what you thought
	virtual void Move(void);

	// draw object in current state
	virtual void Draw(void);

	virtual Controls *GetControls(void);

	virtual Player *GetPlayer(void)
	{
		return NULL;
	}

	virtual void SetPlayer(Player *p)
	{
		// should never be called
	}

	// index of object in objects array
	int GetIndex(void) const
	{
		return index;
	}

	// class identifier
	unsigned int GetClassId(void) const
	{
		return classId;
	}

	// uniq id
	unsigned int GetId(void) const
	{
		return id;
	}

	// position +x is right, +y is up
	const Vec2 &GetPos(void) const
	{
		return pos;
	}

	const Vec2 &GetDir(void) const
	{
		return dir;
	}

	// how fast am i moving and in what direction
	const Vec2 &GetVel(void) const
	{
		return vel;
	}

	// what team am I on
	int GetTeam(void) const
	{
		return team;
	}

	// hit me with hp damage and attribute damage to src object
	virtual void Hit(int hp, Object *src);

	// how much life do I have left
	int GetHitPoints(void)
	{
		return hitPoints;
	}

	// what type of collision do i do
	Collision::Type GetClsnType(void)
	{
		return clsnType;
	}

	// get my bounding rectangle
	virtual void GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1);

	// return my bounding circle
	virtual void GetCircle(Dist &x, Dist &y, Dist &r);

	// override this if you do special collision
	virtual bool CollideSpecial(Object *o);

	// check if this object is allocated
	bool Valid(void);

	virtual void GetTargetCircle(Vec2 &center, Dist &radius);

	void SetPos(const Vec2 &pos0)
	{
		Set(pos, pos0);
	}

	void SetDir(const Vec2 &dir0)
	{
		Set(dir, dir0);
	}

	void SetVel(const Vec2 &vel0)
	{
		Set(vel, vel0);
	}

	void SetClsnType(Collision::Type clsnType0)
	{
		Set(clsnType, clsnType0);
	}

	void SetTeam(int team0)
	{
		Set(team, team0);
	}

	template <class T>
	void Set(T &var, T val)
	{
		Objects::SetMember(GetIndex(), (char *)&var - (char *)this, sizeof(var), &val);
	}

	void Lock(void)
	{
		++lockCount;
	}

	void Unlock(void)
	{
		if (--lockCount == 0)
			Objects::Put(this);
	}

	int index;
	int lockCount;
	unsigned int classId;
	unsigned int id;
	Vec2 pos;
	Vec2 dir;
	Vec2 vel;
	Collision::Type clsnType;
	int team;
	int hitPoints;
};

// a reference to an object that can tell if the object is still around
class ObjectRef {
public:
	ObjectRef(void)
	{
	}

	ObjectRef(Object *o)
	{
		if (o)
		{
			index = o->GetIndex();
			id = o->GetId();
		}
		else
		{
			index = -1;
			id = 0;
		}
	}

	void Set(Object *o)
	{
		if (o)
		{
			index = o->GetIndex();
			id = o->GetId();
		}
		else
		{
			index = -1;
			id = 0;
		}
	}

	bool operator==(const ObjectRef &a)
	{
		return ((id == a.id) && (Get() == a.Get()));
	}

	bool operator!=(const ObjectRef &a)
	{
		return !(*this == a);
	}

	bool operator==(Object *o)
	{
		Object *obj = Get();
		if (obj != o)
			return false;
		if (id != o->GetId())
			return false;
		return true;
	}

	Object *Get(void) const
	{
		if (index == -1)
			return NULL;
		Object *obj = Objects::Get(index);
		if (obj == NULL)
			return NULL;
		if (obj->GetId() != id)
			return NULL;
		return obj;
	}

	int index;
	unsigned int id;
};

#endif
