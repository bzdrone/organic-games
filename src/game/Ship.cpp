#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by [Steve] and placed in the public domain

//	Mods
//	1. Bomb added by Steve 11 Oct 2001.

#include "Ship.h"
#include "Video.h"
#include "Sprite.h"
#include "World.h"
#include "Timer.h"
#include "Camera.h"
#include "DynamicObject.h"
#include "Player.h"
#include "Sync.h"
#include "Log.h"
#include "Brain.h"

#define SHIP_UP "right"
#define SHIP_RIGHT "right"
#define SHIP_DOWN "left"
#define SHIP_LEFT "left"

const int MAX_BULLETS = 30;
const int MAX_MISSILES = 5;
const int MAX_BOMBS = 20;

Object *CreateShip(void)
{
	return new Ship();
}

Ship::Ship(void)
{
	classId = 'SHIP';
	upId = Sprite::Alloc(SHIP_UP);
	rightId = Sprite::Alloc(SHIP_RIGHT);
	downId = Sprite::Alloc(SHIP_DOWN);
	leftId = Sprite::Alloc(SHIP_LEFT);
}

Ship::~Ship()
{
	if (brain)
		delete brain;
	Sprite::Free(SHIP_UP);
	Sprite::Free(SHIP_RIGHT);
	Sprite::Free(SHIP_DOWN);
	Sprite::Free(SHIP_LEFT);
}

void Ship::Init(Dist x, Dist y)
{
	DynamicObject::Init(x, y);
	hDir = 1;
	clsnType = Collision::CT_RECT;
	plyr = NULL;
	hitPoints = 500;
	currentWeapon = 0;
	bulletReady = 0;
	bombReady = 0;
	missileReady = 0;
	bulletsLeft = MAX_BULLETS;
	missilesLeft = MAX_MISSILES;
	bombsLeft = MAX_BOMBS;
	lastNext = true;
	brain = Brain::Create("ship");
	brain->SetObject(this);
}

void Ship::Save(void)
{
	Object::Save();
	int playerId = plyr ? plyr->id : 0;
	StoreData(playerId);
	StoreData(hDir);
	StoreData(currentWeapon);
	StoreData(bulletReady);
	StoreData(missileReady);
	StoreData(lastNext);
}

void Ship::Load(void)
{
	Object::Load();
	int playerId;
	StoreData(playerId);
	plyr = (playerId == 0) ? NULL : players.Find(playerId);
	StoreData(hDir);
	StoreData(currentWeapon);
	StoreData(bulletReady);
	StoreData(missileReady);
	StoreData(lastNext);
}

void Ship::Move(void)
{
	Vec2 ll, ur;
	ll = world->bounds.p0;
	ur = world->bounds.p1;
	//
	Sync::Check(index);
	Sync::Check(controls.up);
	Sync::Check(controls.right);
	Sync::Check(controls.down);
	Sync::Check(controls.left);
	Time dt = world->GetDelta();
	// see if we hit something
	Collision info;
	if (Collision::Check(this, info))
	{
		Object *hit = info.obj;
		if (hit != NULL)
		{
			if (hit->GetClassId() == 'CRGO')
			{
				bulletsLeft = MAX_BULLETS;
				missilesLeft = MAX_MISSILES;
				bombsLeft = MAX_BOMBS;
				Object::Destroy(hit);
			}
		}
	}
	Vec2 targetVel = Vec2(0, 0);
	if (controls.up)
	{
		// if i am lower the top of the screen
		if (pos.y < ur.y)
		{
			// go up at 7 m/s
			targetVel = targetVel + Vec2(0, Dist(7));
		}
		dir = Vec2::up;
	}
	if (controls.down)
	{
		if (pos.y > ll.y)
			targetVel = targetVel + Vec2(0, Dist(-8));
		dir = Vec2::up * -1;
	}
	if (pos.y > Dist(5))
	{
		// if we are off the ground
		if (controls.right)
		{
			targetVel = targetVel + Vec2(15, 0);
			dir = Vec2::right;
			hDir = 1;
		}
		if (controls.left)
		{
			targetVel = targetVel + Vec2(Dist(-15), 0);
			dir = Vec2::right * -1;
			hDir = 3;
		}
	}
	// adjust velocity towards target vel
	Vec2 dV = targetVel - vel;
	vel = vel + (dV * dt);
	// move
	Vec2 diff = vel * dt;
	pos = pos + diff;
	// don't go under ground
	if (pos.y < 0)
		pos.y = 0;
	Sync::Check(pos.x);
	Sync::Check(pos.y);
	// handle weapon
	if (controls.next && !lastNext)
	{
		++currentWeapon;
		if (currentWeapon > 2)
			currentWeapon = 0;
	}
	lastNext = controls.next;
	if (controls.fire)
	{
		switch (currentWeapon)
		{
		case 0:
			FireBullet();
			break;
		case 1:
			FireBomb();
			break;
		case 2:
			FireMissile();
			break;
		}
	}
}

void Ship::FireBullet(void)
{
	Time thisTime = world->GetTime();
	if ((bulletsLeft > 0) && (thisTime >= bulletReady))
	{
		--bulletsLeft;
		bulletReady = thisTime + MS2T(400);
		DynamicObject *bullet = (DynamicObject *)Object::Create("bullet");
		Vec2 diff(0, 0);
		switch (hDir) {
		case 0:
			// up
			diff.y = 1;
			break;
		case 1:
			// right
			diff.x = 1;
			break;
		case 2:
			// down
			diff.y = -1;
			break;
		case 3:
			// left
			diff.x = -1;
			break;
		}
		Vec2 start = pos + diff * Dist(3);
		bullet->Init(start.x, start.y);
		bullet->SetVel(diff * Dist(18));
		// the bullet inherits my team
		bullet->SetTeam(team);
	}
}

void Ship::FireBomb(void)
{
	Time thisTime = world->GetTime();
	if ((bombsLeft > 0) && (thisTime >= bombReady))
	{
		++bombsLeft;
		bombReady = thisTime + Time(1);
		DynamicObject *bomb = (DynamicObject *)Object::Create("bomb");
		Vec2 diff(0, 0);
		switch (hDir) {
		case 0:
			// up
			diff.y = 1;
			break;
		case 1:
			// right
			diff.x = 1;
			break;
		case 2:
			// down
			diff.y = -1;
			break;
		case 3:
			// left
			diff.x = -1;
			break;
		}
		Vec2 start = pos + diff * Dist(3);
		bomb->Init(start.x, start.y);
		bomb->SetVel(vel + (diff * Dist(12)));
		// the bomb inherits my team
		bomb->SetTeam(team);
	}
}

void Ship::FireMissile(void)
{
	if (missilesLeft <= 0)
		return;
	Time thisTime = world->GetTime();
	if (thisTime < missileReady)
		return;
	--missilesLeft;
	missileReady = thisTime + Time(3);
	DynamicObject *missile = (DynamicObject *)Object::Create("missile");
	Vec2 diff(0, 0);
	switch (hDir) {
	case 0:
		// up
		diff.y = 1;
		break;
	case 1:
		// right
		diff.x = 1;
		break;
	case 2:
		// down
		diff.y = -1;
		break;
	case 3:
		// left
		diff.x = -1;
		break;
	}
	Vec2 start = pos + diff * Dist(3);
	missile->Init(start.x, start.y);
	missile->SetVel(diff * Dist(14));
	// the missile inherits my team
	missile->SetTeam(team);
}

void Ship::Draw(void)
{
	int sId;
	switch (hDir) {
	case 0:
		sId = upId;
		break;
	case 1:
		sId = rightId;
		break;
	case 2:
		sId = downId;
		break;
	case 3:
		sId = leftId;
		break;
	}
	Vec2 sPos = camera->Transform(pos);
	video->DrawSprite(sId, (int)sPos.x, (int)sPos.y, true);
}

void Ship::GetRect(Dist &x0, Dist &y0, Dist &x1, Dist &y1)
{
	Dist width = Dist(6);
	Dist height = Dist(4);
	x0 = pos.x - width / 2;
	y0 = pos.y;
	x1 = x0 + width;
	y1 = y0 + height;
}
