#include "Mission.h"
#include "Object.h"
#include "Vector.h"
#include "Video.h"

Object *user;
Object *target;

void Mission::Init(void)
{
	user = Object::Create("user");
	Vector userPos(0, 10, -20);
	user->Init(userPos);
	target = Object::Create("target");
	Vector targetPos(0, 0, 0);
	target->Init(targetPos);
	if (false)
	{
		Object *test = Object::Create("cube");
		test->Init(Vector(0, 0, 0));
	}
}

void Mission::Update(void)
{
	Video::SetCameraMatrix(user->GetMatrix());
}
