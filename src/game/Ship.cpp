#include "Common.h"
#include "Ship.h"
#include "Video.h"
#include "Sprite.h"
#include "World.h"
#include "Timer.h"
#include "Camera.h"
#include "Bullet.h"
#include "Player.h"
#include "Sync.h"
#include "Log.h"

#define SHIP_UP "right"
#define SHIP_RIGHT "right"
#define SHIP_DOWN "left"
#define SHIP_LEFT "left"

const int CM_2_PIX = (50 * 100) / 320;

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
	Sprite::Free(SHIP_UP);
	Sprite::Free(SHIP_RIGHT);
	Sprite::Free(SHIP_DOWN);
	Sprite::Free(SHIP_LEFT);
}

void Ship::Init(int x, int y, int d)
{
	Object::Init(x, y, d);
	collisionType = Collision::CT_RECT;
	player = NULL;
	hitPoints = 500;
}

void Ship::Move(void)
{
	Sync::Check(index);
	Player::Controls controls;
	if (player != NULL)
	{
		Sync::Check(1002);
		controls = player->controls;
	}
	else
	{
		Sync::Check(1001);
		memset(&controls, 0, sizeof(controls));
	}
	Sync::Check(controls.up);
	Sync::Check(controls.right);
	Sync::Check(controls.down);
	Sync::Check(controls.left);
	int dt = World::timer->GetDelta();
	Vec2 ll, ur;
	camera->GetViewBox(ll, ur);
	Sync::Check(ll.y);
	Sync::Check(ur.y);
	Vec2 vel(0, 0);
	if (controls.up)
	{
		// if i am lower the top of the screen
		if (pos.y < ur.y)
		{
			// go up at 7 m/s
			vel = vel + Vec2(0, 7);
		}
		dir = 0;
	}
	if (controls.down)
	{
		if (pos.y > ll.y)
			vel = vel + Vec2(0, -5);
		dir = 2;
	}
	if (pos.y > M2CM(10))
	{
		// if we are off the ground
		if (controls.right)
		{
			vel = vel + Vec2(10, 0);
			dir = 1;
		}
		if (controls.left)
		{
			vel = vel + Vec2(-10, 0);
			dir = 3;
		}
	}
	// convert vel from m/s to cm/s
	vel.x = M2CM(vel.x);
	vel.y = M2CM(vel.y);
	// move
	Vec2 diff = (vel * dt) / 1000;
	pos = pos + diff;
	Sync::Check(pos.x);
	Sync::Check(pos.y);
	// handle weapon
	if (controls.fire)
	{
		Bullet *bullet = (Bullet *)Object::Create("bullet");
		Vec2 diff(0, 0);
		switch (dir) {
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
		Vec2 start = pos + diff * 5;
		bullet->Init(start.x, start.y, dir);
		bullet->vel = diff * M2CM(12);
		// the bullet inherits my team
		bullet->team = team;
	}
}

void Ship::Draw(void)
{
	int sId;
	switch (dir) {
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
	video->Draw(sId, sPos.x, sPos.y, true);
}

void Ship::GetRect(int &x0, int &y0, int &x1, int &y1)
{
	int width = M2CM(1);
	int height = M2CM(1);
	x0 = pos.x - width / 2;
	y0 = pos.y - height / 2;
	x1 = x0 + width;
	y1 = y0 + height;
}
