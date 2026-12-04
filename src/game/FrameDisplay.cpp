#include "Common.h"
#include "Display.h"
#include "Interface.h"
#include "Video.h"
#include "Sprite.h"
#include "Session.h"

class FrameDisplay : public Display {
public:
	FrameDisplay(void) : Display("Frame")
	{
	}

	virtual void Init(void)
	{
		index = 0;
		redDot = Sprite::Alloc("red_dot");
		greenDot = Sprite::Alloc("green_dot");
	}

	virtual void Draw(void)
	{
		int turn = 0;
		if (session)
			turn = session->localTurn;
		turn &= (32 - 1);
		video->DrawSprite(redDot, index * 10, 230, true);
		video->DrawSprite(greenDot, turn * 10, 235, true);

		if (++index >= 32)
			index = 0;
	}

	int redDot;
	int greenDot;
	int index;
};

// static FrameDisplay frameDisplay;
