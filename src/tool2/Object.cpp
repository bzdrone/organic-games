#include "Common.h"
#include "Object.h"
#include "Video.h"

#include "Light.h"
#include "User.h"
#include "Target.h"
#include "Cube.h"

Object *Object::objects[MAX_OBJECTS];

Object *Object::Create(char *type)
{
	Object *o = NULL;
	if (strcmp(type, "light") == 0)
		o = new Light();
	else if (strcmp(type, "user") == 0)
		o = new User();
	else if (strcmp(type, "target") == 0)
		o = new Target();
	else if (strcmp(type, "cube") == 0)
		o = new Cube();
	return o;
}

void Object::Destroy(Object *o)
{
	delete o;
}

Object::Object()
{
	index = -1;
	for (int i = 0; i < MAX_OBJECTS; ++i)
	{
		if (objects[i] == NULL)
		{
			index = i;
			objects[index] = this;
			break;
		}
	}
}

Object::~Object()
{
	if (index >= 0)
		objects[index] = NULL;
}

void Object::Init(Vector &pos)
{
	m = Matrix::I;
	m.SetPos(pos);
}

void Object::Save(void)
{
}

void Object::Load(void)
{
}

void Object::Think(void)
{
}

void Object::Move(void)
{
}

void Object::Draw(void)
{
	Video::PushMatrix(m);
	Render();
	Video::PopMatrix();
}

void Object::Render(void)
{
}

void Object::Init(void)
{
	for (int i = 0; i < MAX_OBJECTS; ++i)
		objects[i] = NULL;
}

void Object::Clean(void)
{
	for (int i = 0; i < MAX_OBJECTS; ++i)
	{
		Object *&o = objects[i];
		if (o != NULL)
		{
			Destroy(o);
			o = NULL;
		}
	}
}
