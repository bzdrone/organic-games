#ifndef CAMERA_H
#define CAMERA_H

#include "Vec2.h"

class Camera {
public:
	// transform world coord to screen coord
	Vec2 Transform(Vec2 const &worldPos);

	// get the part of the world currently visible
	void GetViewBox(Vec2 &lowerLeft, Vec2 &upperRight);

	// update the camera position
	virtual void Update( void );

	Camera(void);

protected:
	int ixPos;		// present camera position in CM
	int iyPos;		// present camera position in CM
};

extern Camera *camera;

#endif
