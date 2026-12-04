#include "Common.h"

#include "Misc.h"
#include "Display.h"
#include "Font.h"
#include "Interface.h"
#include "Palette.h"

class TestDisplay : public Display {
public:
	TestDisplay(void) : Display("Test")
	{
	}

	~TestDisplay()
	{
	}

	virtual void Init(void)
	{
		normalFont = Interface::AllocFont("courier", 12, Color(255, 255, 255));
	}

	virtual void Clean(void)
	{
		Interface::FreeFont(normalFont);
	}

	virtual void Draw(void)
	{
		int x0 = 20;
		int y0 = 80;
		int x1, y1;
		normalFont->Draw(x0, y0, x1, y1, "abcdefghijklmnopqrstuvwxyz");
		y0 = y1;
		normalFont->Draw(x0, y0, x1, y1, "ABCDEFGHIJKLMNOPQRSTUVWXYZ");

	}

	Font *normalFont;
};

// TestDisplay testDisplay;
