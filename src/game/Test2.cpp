#include "Common.h"
#include "Display.h"
#include "Video.h"
#include "Sprite.h"
#include "App.h"

#define PI 3.14159f
#define E  2.71828f

inline float DegToRad(float deg)
{
	return deg * 2 * PI / 360;
}

class Test2 : public Display {
public:
	Test2() : Display("Test2")
	{
	}

	virtual void Init(void)
	{
		dot = Sprite::Alloc("green_dot");
	}

	virtual void Draw(void)
	{
		if (App::state != AS_GAME)
			return;


		// draw a circle

		float origX = 150;
		float origY = 150;

		float r;
		float limit = DegToRad(360);
		float inc = DegToRad(10);
		for (r = 0; r < limit; r += inc)
		{
			float x = cos(r);
			float y = sin(r);
			video->DrawSprite(dot, int(origX + 20.0f * x), int(origY + 20.0f * y), true);
		}

		// draw a sine wav

		origY -= 50;

		limit = DegToRad(180);

		for (r = -limit; r < +limit; r += inc)
		{
			float x = r;
			float y = sin(r);
			video->DrawSprite(dot, int(origX + 20.0f * x), int(origY + 20.0f * y), true);
		}
	}

	int dot;
};

// Test2 test2;
