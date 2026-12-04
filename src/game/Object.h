#ifndef _Object_
#define _Object_

// written by Drone <uubp@earthlink.net> and placed in the public domain

#include "Vec2.h"
#include "Collision.h"

class Team;

const int MAX_OBJECTS = 64;

// base class for all objects in the world
class Object {
public:
	// initialize this module
	static void Init(void);

	// cleanup this module
	static void Clean(void);

	// create an object given a type
	static Object *Create(char *type);

	// destroy an object
	static void Destroy(Object *o);

	static Object *objects[];

	Object(void);
	virtual ~Object();

	// initialize an object and place it at x,y and facing d
	virtual void Init(int x, int y, int d);

	// think about where you want to move
	virtual void Think(void);

	// move based on what you thought
	virtual void Move(void);

	// draw object in current state
	virtual void Draw(void);

	// save out the object state to storage
	virtual void Save(void);

	// restore the object state from storage
	virtual void Load(void);

	// index of object in objects array
	int index;

	// class identifier
	unsigned int classId;

	// object locations are stored in centimeters, +x is right, +y is up
	Vec2 pos;

	// direction will be an angle in degrees, 0 is up, + is clockwise
	int dir;

	// what team am I on
	Team *team;

	// hit me with hp damage and attribute damage to src object
	void Hit(int hp, Object *src);

	// how much life do I have left
	int hitPoints;

	// what type of collision do i do
	Collision::Type collisionType;

	// get my bounding rectangle
	virtual void GetRect(int &x0, int &y0, int &x1, int &y1);

	// return my bounding circle
	virtual void GetCircle(int &x, int &y, int &r);

	// override this if you do special collision
	virtual bool CollideSpecial(Object *o);
};

#endif
