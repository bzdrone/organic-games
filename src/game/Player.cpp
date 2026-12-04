#include "Common.h"
#include "Player.h"
#include "App.h"
#include "Input.h"
#include "Session.h"
#include "Connection.h"
#include "Error.h"
#include "Ship.h"

Player::Player(int pId)
{
	id = pId;
	name[0] = 0;
	joined = false;
	left = false;
	kills = 0;
	deaths = 0;
	memset(&controls, 0, sizeof(controls));
}

void Player::Join(int turn)
{
	joined = true;
	App::Join(this);
}

void Player::Leave(int turn)
{
	left = true;
	App::Leave(this);
}

void Player::SetShip(Ship *o)
{
	if (o != NULL)
		o->player = this;
	ship = o;
}

void Player::SetMove(void)
{
	char req[512];
	strcpy(req, "m ");
	if (Input::IsDown(Input::D_UP))
		strcat(req, "U");
	if (Input::IsDown(Input::D_RIGHT))
		strcat(req, "R");
	if (Input::IsDown(Input::D_DOWN))
		strcat(req, "D");
	if (Input::IsDown(Input::D_LEFT))
		strcat(req, "L");
	if (Input::IsDown(Input::JUMP))
		strcat(req, "J");
	if (Input::IsDown(Input::FIRE))
		strcat(req, "F");
	strcat(req, ";");
	session->SetMove(req);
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
	// check jump
	if (*p == 'J')
	{
		++p;
		controls.jump = true;
	}
	// check fire
	if (*p == 'F')
	{
		++p;
		controls.fire = true;
	}
}
