#ifndef CAMERA_H
#define CAMERA_H

#include "Vec2.h"

class Camera {
public:
	static void Create(char *type, int slot);

	Camera(void);

	// transform world coord to screen coord
	Vec2 Transform(Vec2 const &worldPos);

	// get the part of the world currently visible
	void GetViewBox(Vec2 &lowerLeft, Vec2 &upperRight);

	// setup the video device
	void Begin(void);

	// cleanup the video device
	void End(void);

	// update the camera position
	virtual void Update(void);

	Vec2 screenOrigin;
	Vec2 screenSize;

	static int screenPixels;
	static int screenMeters;

protected:
	Dist ixPos;		// present camera position
	Dist iyPos;		// present camera position
};

extern Camera *cameras[];
extern Camera *camera;

// move this
#define M2D(a) (Dist(a))

// move this
inline Dist PIX2D(Dist pix)
{
	Dist SCREEN_PIX = Dist(Camera::screenPixels);
	Dist SCREEN_D = M2D(Camera::screenMeters);
	Dist d = pix * SCREEN_D / SCREEN_PIX;
	return d;
}

#endif
