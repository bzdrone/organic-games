#include "Common.h"

/*****************************************************************************
*
* MODULE: SideScrollerCamera.CPP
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
* MODIFIED: 04/22/03 Drone - convert to float
* MODIFIED: 05/03/03 Drone - moved out of Camera.cpp
*
*****************************************************************************/

#include "Camera.h"
#include "App.h"
#include "Player.h"
#include "Object.h"
#include "World.h"

#define CM2D(a) (Dist(a)*(1/Dist(100)))

class SideScrollerCamera : public Camera {
public:
	virtual void Update( void );
	SideScrollerCamera(int slot);
protected:
	int slot;
	Dist iDirectionalOffset;		// horizontal offset for directional change
	Dist iCameraSpeed;				// speed of camera in cm/msec
};

Camera *CreateSideScroller(int slot)
{
	return new SideScrollerCamera(slot);
}

/**********************************************************************************
*
* SideScrollerCamera::Update
* Update the camera state
*
**********************************************************************************/
void SideScrollerCamera::Update( void )
{
	Player *player = App::GetLocalPlayer(slot);
	if (player == NULL)
		return;
	Object *vehicle = player->GetVehicle();
	if (vehicle == NULL)
		return;

	Time iTimeRefMsecs = world->timer->GetDelta();

	//the next line *should* take into account the sprite width not use 40=80/2
	Dist iTarget = vehicle->GetPos().x - PIX2D(screenSize.x) / 2; //  - PIX2D(160 - 40);
	Dist iTargetDelta;

	Dist dot = Dot(vehicle->GetDir(), Vec2::right);
	int dir;
	if (dot > Dist(0.80))
		dir = 1;
	else if (dot < -Dist(0.80))
		dir = 3;
	else
		dir = 0;

	if( dir == 1 )
		iTarget += iDirectionalOffset;
	else
		if( dir == 3 )
			iTarget -= iDirectionalOffset;

	vehicle->Unlock();
	vehicle = NULL;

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
SideScrollerCamera::SideScrollerCamera(int slot0)
{
	screenOrigin.x = Dist(slot0 * 320);

	slot = slot0;

	// set the directional offset for this default side scroller camera
	iDirectionalOffset = CM2D(1200);

	// set the camera speed (m/sec) for this default camera
	iCameraSpeed = Dist(30);
}
