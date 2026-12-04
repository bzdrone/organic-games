/*****************************************************************************
*
* MODULE: Camera.CPP
*
* AUTHOR: [Chuck]
* email:  [removed]
*
* DISTRIBUTION: Entered into Pubic Domain, freely distributable
*
* PURPOSE:	Game1 declaration and implementation of SideScrollerCamera Class
*           Game1 implementation of Camera Class
*
* CREATED:  ?  Drone
* MODIFIED:	05/04/00 [Chuck]
*
*****************************************************************************/

#include "Common.h"
#include "Object.h"
#include "Camera.h"
#include "World.h"
#include "Ship.h"
#include "Mission.h"
#include "Timer.h"
#include "World.h"

class SideScrollerCamera:public Camera {
public:
	virtual void Update( void );
	SideScrollerCamera( void );
protected:
	int iDirectionalOffset;		// horizontal offset for directional change
	int iCameraSpeed;			// speed of camera in cm/msec
};

SideScrollerCamera cam1;
Camera *camera = &cam1;

inline int CM2PIX(int cm)
{
	int SCREEN_PIX = 240;
	int SCREEN_CM = M2CM(50);
	int pix = cm * SCREEN_PIX / SCREEN_CM;
	return pix;
}

inline int PIX2CM(int pix)
{
	int SCREEN_PIX = 240;
	int SCREEN_CM = M2CM(50);
	int cm = pix * SCREEN_CM / SCREEN_PIX;
	return cm;
}

Vec2 Camera::Transform(Vec2 const &wPos)
{
	Vec2 sPos;
	sPos.x = CM2PIX(wPos.x - ixPos);
	sPos.y = 240 - CM2PIX(wPos.y - iyPos);
	return sPos;
}

void Camera::GetViewBox(Vec2 &lowerLeft, Vec2 &upperRight)
{
	lowerLeft = Vec2(ixPos, iyPos);
	upperRight = Vec2(ixPos + PIX2CM(320), iyPos + PIX2CM(240));
}

void Camera::Update( void )
{
}

Camera::Camera( void )
{
	ixPos = 0;
	iyPos = 0;
}

/**********************************************************************************
*
* SideScrollerCamera::Update
* Update the camera state
*
**********************************************************************************/
void SideScrollerCamera::Update( void )
{
	if (ship == NULL)
		return;

	int iTimeRefMsecs = World::timer->GetDelta();

	//the next line *should* take into account the sprite width not use 40=80/2
	int iTarget = ship->pos.x - PIX2CM(160 - 40);
	int iTargetDelta;

	if( ship->dir == 1 )
		iTarget += iDirectionalOffset;
	else
		if( ship->dir == 3 )
			iTarget -= iDirectionalOffset;

	// decide which direction to move the camera
	iTargetDelta = iTarget - ixPos;

	// if it's rightwise then move the camera to the right
	if( iTargetDelta > 0 )
	{
		ixPos += (iCameraSpeed*iTimeRefMsecs);
		if( ixPos > iTarget )
			ixPos = iTarget;
		return;
	}
	// if the direction is leftwise then move the camera to the left
	if( iTargetDelta < 0 )
	{
		ixPos -= (iCameraSpeed*iTimeRefMsecs);
		if( ixPos < iTarget )
			ixPos = iTarget;
	}
}


/**********************************************************************************
*
* SideScrollerCamera constructor
* Initialize the camera!
*
**********************************************************************************/
SideScrollerCamera::SideScrollerCamera( void )
{
	// set the directional offset for this default side scroller camera
	iDirectionalOffset = 1200;

	// set the camera speed (cm/msec) for this default camera
	iCameraSpeed = 3;
}
