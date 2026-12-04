#include "Common.h"
#include "User.h"
#include "Input.h"
#include "World.h"
#include "Timer.h"

const float MS2S = 1 / 1000.0f;

extern Object *target;

void User::Init(Vector &pos)
{
	Object::Init(pos);
	targetDist = 50;
}

void User::Move(void)
{
	float dt = World::timer->GetDelta() * MS2S;
	if (Input::IsDown(Input::FIRE))
	{
		targetDist -= 5 * dt;
	}
	if (Input::IsDown(Input::JUMP))
	{
		targetDist += 5 * dt;
	}
	if (targetDist < 5)
		targetDist = 5;
	if (targetDist > 100)
		targetDist = 100;
	Vector diff = m.pos.Minus(target->m.pos);
	Vector dir = diff.Normal();
	diff = dir.Scale(targetDist);
	m.pos = target->m.pos.Plus(diff);
}

void User::Draw(void)
{
}
