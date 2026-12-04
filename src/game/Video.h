#ifndef VIDEO_H
#define VIDEO_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "GraphicsDevice.h"

class Video : public GraphicsDevice {
public:
	static void Init(void);
	static void Clean(void);
	static void BeginDraw(void);
	static void EndDraw(void);

	// set the size of the video device
	virtual void SetSize(int dx, int dy) = 0;

	// clip drawing to the given rectangle
	virtual void Clip(int x0, int y0, int x1, int y1) = 0;

	// remove all clipping
	virtual void UnClip(void) = 0;
};

extern Video *video;

#endif
