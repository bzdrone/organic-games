#ifndef COLLISION_H
#define COLLISION_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class Object;

class Collision {
public:
	enum Type {
		CT_NONE,
		CT_RECT,
		CT_CIRCLE,
		CT_SPECIAL
	};

	// see if an object collides
	static bool Check(Object *o, Collision &info);

	// who did we/might we hit
	Object *obj;

	// when we might hit
	Time dt;
};

#endif
