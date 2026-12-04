#ifndef COLLISION_H
#define COLLISION_H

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

	// who did we hit
	Object *hit;
};

#endif
