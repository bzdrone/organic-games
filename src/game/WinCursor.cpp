#include "Common.h"
#include "Display.h"
#include "Sprite.h"
#include "Video.h"
#include "Clock.h"
#include "Log.h"
#include "Record.h"
#include "Sync.h"

extern short mouseX, mouseY;

#define CURSOR_SPRITE "red_dot"

// changing the cursor is a good way to see what a sprite looks like
//#define CURSOR_SPRITE "soldier_left"

class WinCursor : public Display {
public:
	WinCursor() : Display("WinCursor")
	{
	}

	virtual void Init(void)
	{
		sId = Sprite::Alloc(CURSOR_SPRITE);
		stable = true;
		lastX = 0;
		lastY = 0;
		stableCount = 0;
	}

	virtual void Clean(void)
	{
		Sprite::Free(CURSOR_SPRITE);
	}

	virtual void Draw(void)
	{
		video->DrawSprite(sId, mouseX, mouseY, true);
	}

	virtual void Sample(void)
	{
		// currently mouseX and mouseY are not recorded in WinMain
		// so we have to do it here to get playbacks to work when
		// we are using this file
		RecordData(mouseX);
		RecordData(mouseY);

		int dx = abs(mouseX - lastX);
		int dy = abs(mouseY - lastY);
		if (stable)
		{
			// see if mouse is moving again
			if ((dx > 4) || (dy > 4))
			{
				stable = false;
				stableCount = 0;
			}
		}
		else
		{
			if ((dx < 4) && (dy < 4))
			{
				++stableCount;
				Time t1 = Clock::GetTime();
				if (stableCount == 1)
					t0 = t1;
				if (t1 - t0 > MS2T(500))
				{
					stable = true;
					consoleLog.Print("mousePos: %d,%d\n", mouseX, mouseY);
				}
			}
			else
			{
				stableCount = 0;
				lastX = mouseX;
				lastY = mouseY;
			}
		}

		Sync::Check(lastX, SYN_LOCAL);
	}

	int sId;
	short lastX, lastY;
	bool stable;
	Time t0;
	int stableCount;
};

WinCursor winCursor;
