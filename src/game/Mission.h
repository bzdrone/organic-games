#ifndef MISSION_H
#define MISSION_H

// written by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class Object;
class Player;

class Mission {
public:
	// create empty mission of given type
	static void Create(char *name);

	// destroy the current mission
	static void Destroy(void);

	Mission(void);
	virtual ~Mission();

	// set initial conditions for mission
	virtual void Init(void);

	// update mission conditions
	virtual void Update(void);

	// store mission state
	virtual void Store(void);

	// a new object was created
	virtual void CreateObject(Object *o);

	// an object was destroyed
	virtual void DestroyObject(Object *o);

	// a player joined
	virtual void Join(Player *p);

	// a player left
	virtual void Leave(Player *p);

	// finish mission with a win
	void Win(void);

	// finish mission with a loss
	void Lose(void);

	virtual void Save(void);
	virtual void Load(void);

	// mission type
	unsigned int type;
};

// current mission
extern Mission *mission;

#endif
