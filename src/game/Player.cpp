#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Player.h"
#include "App.h"
#include "Input.h"
#include "Session.h"
#include "Move.h"
#include "Connection.h"
#include "Error.h"
#include "Storage.h"
#include "System.h"
#include "ImpulseDecoder.h"
#include "Object.h"

PlayerList players;

void Player::StoreAll(void)
{
	players.Store();
	PlayerList::iterator i;
	for (i = players.begin(); i != players.end(); i++)
	{
		Player *p = *i;
		p->Store();
	}
}

Player::Player(int pId)
{
	id = pId;
	name[0] = 0;
	joined = false;
	left = false;
	kills = 0;
	deaths = 0;
	team = 0;
	vehicle = NULL;
	memset(&controls, 0, sizeof(controls));
	decoder = CreateImpulseDecoder(this);
	moveDataSize = 0;
	sessionPlayer = this;
}

Player::~Player()
{
	delete decoder;
}

void Player::Store(void)
{
	StoreData(joined);
	StoreData(left);
	StoreData(kills);
	StoreData(deaths);
	StoreData(vehicle);
	StoreData(team);
	decoder->Store();
}

void Player::Add(void)
{
	players.push_back(this);
	joined = true;
}

void Player::Join(int turn)
{
	App::Join(this);
	Add();
}

void Player::Leave(int turn)
{
	App::Leave(this);
	left = true;
	players.Remove(id);
}

void Player::SetVehicle(Object *o)
{
	if (o != NULL)
		o->SetPlayer(this);
	if (vehicle != NULL)
		vehicle->SetPlayer(NULL);
	vehicle = o;
}

void Player::SetMove(int pad)
{
	Move *move = new Move();
	move->type = MT_MOVE;
	move->pId = id;
	if (moveDataSize > 0)
	{
		strcpy(move->data, "mDA");
		move->data[3] += moveDataSize;
		memcpy(move->data + 3, moveData, moveDataSize);
		moveDataSize = 0;
	}
	else
	{
		char req[512];
		strcpy(req, "m ");

		if (input->IsDown(Input::D_UP, pad))
			strcat(req, "U");
		if (input->IsDown(Input::D_RIGHT, pad))
			strcat(req, "R");
		if (input->IsDown(Input::D_DOWN, pad))
			strcat(req, "D");
		if (input->IsDown(Input::D_LEFT, pad))
			strcat(req, "L");
		if (input->IsDown(Input::T_A, pad))
			strcat(req, "A");
		if (input->IsDown(Input::T_B, pad))
			strcat(req, "B");
		if (input->IsDown(Input::SELECT, pad))
			strcat(req, "X");
		if (input->IsDown(Input::START, pad))
			strcat(req, "Z");
		char str[4];
		char *p = str;
		*p++ = 'I';
		char impulse = input->controls[pad].impulse;
		char c1 = 'A' + ((impulse >> 4) & 0xf);
		char c2 = 'A' + (impulse & 0xf);
		*p++ = c1;
		*p++ = c2;
		*p++ = 0;
		strcat(req, str);
		strcat(req, ";");
		//
		strcpy(move->data, req);
	}
	moveDB->Request(move);
}

void Player::GetMove(char *data)
{
	memset(&controls, 0, sizeof(controls));
	char *p = data;
	Assert(*p == 'm');
	// skip 'm'
	++p;
	// skip ' '
	++p;
	// check up
	if (*p == 'U')
	{
		++p;
		controls.up = true;
	}
	// check right
	if (*p == 'R')
	{
		++p;
		controls.right = true;
	}
	// check down
	if (*p == 'D')
	{
		++p;
		controls.down = true;
	}
	// check left
	if (*p == 'L')
	{
		++p;
		controls.left = true;
	}
	// check A
	if (*p == 'A')
	{
		++p;
		controls.next = true;
	}
	// check B
	if (*p == 'B')
	{
		++p;
		controls.fire = true;
	}
	// check select
	if (*p == 'X')
	{
		++p;
		controls.select = true;
	}
	// check start
	if (*p == 'Z')
	{
		++p;
		controls.start = true;
	}
	// check impulse
	if (*p == 'I')
	{
		++p;
		char c1 = *p++;
		char c2 = *p++;
		controls.impulse = ((c1 - 'A') << 4) | (c2 - 'A');
	}
	// maybe this should be made more generic
	if (controls.impulse && (App::state == AS_GAME))
		decoder->Add(controls.impulse);
}

void PlayerList::Clear()
{
	clear();
}

void PlayerList::Store(void)
{
	unsigned int len = size();
	Storage::Store(&len, sizeof(len));
	// make sure its large enough
	while (size() < len)
		push_back(NULL);
	// make sure its small enough
	while (size() > len)
		pop_back();
	iterator i;
	for (i = begin(); i != end(); ++i)
	{
		Player *&p = *i;
		Storage::Store(&p, sizeof(p));
	}
}

void PlayerList::Check(void)
{
	for (iterator i = begin(); i != end(); i++)
	{
		Player *p = *i;
		Object *vehicle = p->vehicle;
		if (vehicle == NULL)
			continue;
		if (!vehicle->Valid())
			System::Break();
		if (vehicle->GetClassId() != 'SHIP')
			System::Break();
	}
}
