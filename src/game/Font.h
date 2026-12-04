#ifndef _Font_
#define _Font_

#include "GraphicsDevice.h"

class Font {
public:
	virtual ~Font();

	static Font *Alloc(char *name, int size);
	static void Free(Font *font);

	// make the font a given color index (must be called before Load)
	virtual void SetColor(int c) = 0;

	// load a font onto a graphics device
	virtual void Load(GraphicsDevice *dev) = 0;

	// unload from current graphics device
	virtual void Unload(void) = 0;

	// get the sprite id of a character
	virtual int GetSprite(char c) = 0;

	// draw some text at x0, y0 and return lower right corner in x1, y1
	virtual void Draw(int x0, int y0, int &x1, int &y1, char *str, bool draw = true) = 0;
};

#endif
