#include "Common.h"

/*****************************************************************************
*
* MODULE: Camera.CPP
*
* AUTHOR: [Chuck]
* email:  [removed]
*
* DISTRIBUTION: Entered into Pubic Domain, freely distributable
*
* PURPOSE:	Game1 implementation of Camera Class
*
* CREATED:  ?  Drone
* MODIFIED:	05/04/00 [Chuck]
* MODIFIED: 04/22/03 Drone - convert to float
* MODIFIED: 05/03/03 Drone - moved game specific camera out
*
*****************************************************************************/

#include "Camera.h"
#include "App.h"
#include "World.h"
#include "Object.h"
#include "Ship.h"
#include "Mission.h"
#include "Timer.h"
#include "World.h"
#include "Player.h"
#include "Video.h"

int Camera::screenPixels = 240;
int Camera::screenMeters = 50;

Camera *cameras[2];
Camera *camera;

inline Dist D2PIX(Dist d)
{
	Dist SCREEN_PIX = Dist(Camera::screenPixels);
	Dist SCREEN_D = M2D(Camera::screenMeters);
	Dist pix = (d * SCREEN_PIX / SCREEN_D);
	return pix;
}

struct CameraClassInfo {
	char *name;
	unsigned int classId;
	Camera *(*CreateFn)(int slot);
};

extern Camera *CreateSideScroller(int slot);

CameraClassInfo cameraClassTable[] =
{
	{ "SideScroller", 'SSCL', CreateSideScroller },
};

static int FindClass(const char *name)
{
	int i;
	for (i = 0; i < SIZEOF(cameraClassTable); i++)
	{
		if (strcmp(cameraClassTable[i].name, name) == 0)
			break;
	}
	if (i == SIZEOF(cameraClassTable))
		return -1;
	return i;
}

void Camera::Create(char *type, int slot)
{
	if (cameras[slot])
	{
		delete cameras[slot];
		cameras[slot] = NULL;
	}
	int i = FindClass(type);
	if (i < 0)
		cameras[slot] = new Camera();
	else
		cameras[slot] = (*cameraClassTable[i].CreateFn)(slot);
}

Vec2 Camera::Transform(Vec2 const &wPos)
{
	Vec2 sPos;
	sPos.x = screenOrigin.x + D2PIX(wPos.x - ixPos);
	sPos.y = screenOrigin.y + 240 - D2PIX(wPos.y - iyPos);
	return sPos;
}

void Camera::GetViewBox(Vec2 &lowerLeft, Vec2 &upperRight)
{
	lowerLeft = Vec2(ixPos, iyPos);
	upperRight = Vec2(ixPos + PIX2D(320), iyPos + PIX2D(240));
}

void Camera::Begin(void)
{
	video->Clip((int)screenOrigin.x, (int)screenOrigin.y, (int)screenOrigin.x + 320, (int)screenOrigin.y + 240);
}

void Camera::End(void)
{
	video->UnClip();
}

void Camera::Update( void )
{
}

Camera::Camera( void )
{
	ixPos = 0;
	iyPos = 0;

	screenOrigin = Vec2(0, 0);
	screenSize = Vec2(320, 240);
}
