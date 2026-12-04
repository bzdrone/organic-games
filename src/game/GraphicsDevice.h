#ifndef _GraphicsDevice_
#define _GraphicsDevice_

/*
	This is the base class for any device that can be drawn into.
*/

/*
	The contents of this file are public domain
*/

class Palette;
class Image;

class GraphicsDevice
{
public:
	virtual ~GraphicsDevice()
	{
	}

	// set the palette for this device
	virtual void SetPalette(Palette *pal) = 0;

	// load a texture onto this device and specify the transparent color
	virtual int LoadTexture(Image *image, int transColor) = 0;

	// unload a texture from this device
	virtual void UnloadTexture(int tId) = 0;

	// define a rectangle on a texture as a sprite
	virtual int AddSprite(int tId, int x0, int y0, int x1, int y1, int xO, int yO) = 0;

	// remove a defined sprite
	virtual void DeleteSprite(int sId) = 0;

	// draw a sprite at the given location with or without transparency
	virtual void Draw(int sId, int x0, int y0, bool useTrans) = 0;
};

#endif
