#include "Common.h"
#include "Target.h"

struct VECTOR {
	float x;
	float y;
	float z;
};

static VECTOR verts[] =
{
	{ 1, 0, 0 },	// right
	{ 0, 1, 0 },	// up
	{ 0, 0, 1 },	// front
	{ -1, 0, 0 },	// left
	{ 0, -1, 0 },	// down
	{ 0, 0, -1 },	// back
};

enum {
	RIGHT,
	UP,
	FRONT,
	LEFT,
	DOWN,
	BACK
};

inline void Verts(int *i)
{
	while (*i >= 0)
	{
		VECTOR &vec = verts[*i++];
		Vector v(vec.x, vec.y, vec.z);
		v = v * 5;
		glVertex3f(v.x, v.y, v.z);
	}
}

void Target::Render(void)
{
	if (true)
	{
	//	glDisable(GL_LIGHTING);
		glBegin(GL_LINE_STRIP);
		glColor3f(1, 1, 1);
		int list[] =
		{
			RIGHT, BACK, LEFT, FRONT,
			RIGHT, UP, LEFT, DOWN,
			RIGHT,
			-1
		};
		Verts(list);
		glEnd();
	//	glEnable(GL_LIGHTING);
	}
	else
	{
		auxWireCube(5.0f);
	}
}

void Target::Draw(void)
{
	Render();
}
