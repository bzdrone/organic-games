#ifndef _Video_
#define _Video_

#include "GraphicsDevice.h"

class Video : public GraphicsDevice
{
public:
	static void Init(void);
	static void Clean(void);
	static void Update(void);
};

extern Video *video;

#endif
