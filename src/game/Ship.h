#ifndef SHIP_H
#define SHIP_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "DynamicObject.h"
#include "Player.h"

class Brain;

/*
	This is a class for a player controlled object
*/

class Ship : public DynamicObject {
public:
	Ship(void);
	virtual ~Ship();

	virtual void Init(Dist x, Dist y);

	virtual void Save(void);
	virtual void Load(void);

	virtual void Move(void);
	virtual void Draw(void);

	virtual void GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1);

	virtual void SetPlayer(Player *p)
	{
		plyr = p;
	}

	virtual Player *GetPlayer(void)
	{
		return plyr;
	}

	Player *plyr;

	virtual Controls *GetControls(void)
	{
		return &controls;
	}

	Brain *brain;

	int hDir;

	void FireBullet(void);
	void FireBomb(void);
	void FireMissile(void);

	int currentWeapon;
	Time bulletReady;
	Time bombReady;
	Time missileReady;
	int bulletsLeft;
	int bombsLeft;
	int missilesLeft;

	int upId;
	int rightId;
	int downId;
	int leftId;

	bool lastNext;

	Controls controls;
};

#endif
