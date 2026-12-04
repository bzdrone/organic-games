#include "Common.h"
#include "Cube.h"

void Cube::Init(Vector &pos)
{
	Object::Init(pos);
	spin = 0;
}

void Cube::Move(void)
{
	spin = spin + 2.0;
	if (spin > 360.0)
		spin = spin - 360.0;
}

void Cube::Draw(void)
{
	glPushMatrix();
	glRotatef(spin, 0.0, 0.0, 1.0);
	glColor3f(1.0, 1.0, 1.0);
	glRectf(-25.0, -25.0, 25.0, 25.0);
	glPopMatrix();
}
