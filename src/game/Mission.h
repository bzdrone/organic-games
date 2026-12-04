#ifndef MISSION_H
#define MISSION_H

class Object;
class Player;
class Ship;

class Mission {
public:
	// create empty mission of given type
	static void Create(char *name);

	// destroy the current mission
	static void Destroy(void);

	virtual ~Mission();

	// set initial conditions for mission
	virtual void Init(void);

	// update mission conditions
	virtual void Update(void);

	// save mission state
	virtual void Save(void);

	// load mission conditions from saved state
	virtual void Load(void);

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

	// finish mission with a Loss
	void Lose(void);
};

// current mission
extern Mission *mission;

// local player's ship
extern Ship *ship;

#endif
