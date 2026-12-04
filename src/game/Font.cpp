/*****************************************************************************
*
* MODULE: WinFont.CPP
*
* AUTHOR: [Chuck]
* email:  [removed]
*
* DISTRIBUTION: Entered into Pubic Domain, freely distributable
*
* PURPOSE:	Game1 declaration and implementation of WinFont Class
*           Game1 implementation of Font Class
*
* CREATED:  ?  Drone
* MODIFIED:	03/26/00 [Chuck]
* MODIFIED: 12/??/02 Drone (make texture size a power of 2)
*
*****************************************************************************/

//Note: we have to keep graphicsDevice around to load the sprite in GetSprite, slightly bad form

//Note: you'll lose the text if you set it's color to 0.  Use pseudo-black instead.

//Note: this does not work on variable width fonts.  Tested with Fixed width Courier New.

// REVISION NOTE:
// 03/27/00 [Chuck] Fixed a bug that caused clipping of bottom.

//includes
#include "Common.h"
#include "Font.h"
#include "Image.h"
#include "Options.h"
#include "ImageFile.h"
#include "Palette.h"

// declaration of WinFont Class
class ImageFont : public Font {
public:
	ImageFont(char *name, int size);
	~ImageFont( );
	void Load(GraphicsDevice *dev);
	void Unload(void);
	int GetSprite(char c);
	void SetColor(int c);
	
	// GetHeight and GetWidth return info useful for drawing
	int GetHeight(void);
	// GetWidth could be changed to return the width of a specific char later
	int GetWidth(void);

	void GetPos(char c, int imgWidth, int &x, int &y);

	virtual void Draw(int x0, int y0, int &x1, int &y1, char *sz, bool draw);

protected:
	void GetFont(char *name, int size);
	int  tId;
	int* sId;
	Image* image;
	GraphicsDevice* graphicsDevice;
	int width;
	int height;
};

// Font implementation

Font::~Font()
{
}

/*****************************************************************************
*
* MODULE:	Alloc
*
* PARAMS:	name - name of the font to synthesize
*           size - specifies the point size to create
* RETURNS:  pointer to the new font object
*
* PURPOSE:	Create a new instance of the appropriate font
*			
*****************************************************************************/
Font *Font::Alloc(char *name, int size)
{
	return new ImageFont(name, size);
}


/*****************************************************************************
*
* MODULE:	Free
*
* PARAMS:	pointer to the font object to destroy
* RETURNS:  none
*
* PURPOSE:	destroy the font object and free it's resources
*			
*****************************************************************************/
void Font::Free(Font* font)
{
	if( font) delete font;
}


//ImageFont Implementation

/*****************************************************************************
*
* MODULE:	ImageFont constructor
*
* PARAMS:	name - name of the font to synthesize
*           size - specifies the point size to create
* RETURNS:  none
*
* PURPOSE:	Create a ImageFont instance with the specified font and size
*			
*****************************************************************************/
ImageFont::ImageFont(char *name, int size)
{
	//allocate our sprite tracking array
	sId = new int[128];
	//read the font into the image
	GetFont( name, size );
}

/*****************************************************************************
*
* MODULE:	ImageFont destructor
*
* PARAMS:	name - name of the font to synthesize
*           size - specifies the point size to create
* RETURNS:  none
*
* PURPOSE:	Create a ImageFont instance with the specified font and size
*			
*****************************************************************************/
ImageFont::~ImageFont( )
{
	if( sId) delete[] sId;
	if( image) delete image;
}

/*****************************************************************************
*
* MODULE:	GetSprite
*
* PARAMS:	c - the character to return a sprite ID for
* RETURNS:  the sprite number that represents the said character
*
* PURPOSE:	Get a sprite ID for the character in question
*			
*****************************************************************************/
int ImageFont::GetSprite(char c)
{
	char cx = c&127;

	//If we don't have a graphics device, return a -1 sprite
	if( !graphicsDevice ) return (int)-1;
	
	// If we haven't loaded up this sprite yet, do it.
	if( sId[cx]<=0 )
	{
		int x, y;
		GetPos(cx, image->width, x, y);
		sId[cx]= graphicsDevice->AddSprite( tId, 
									x, y,
									x+width, y+height,
									0, 0);
	}

	// Return the sprite ID here.
	return sId[cx];

}

/*****************************************************************************
*
* MODULE:	Load
*
* PARAMS:	dev - a pointer to the GraphicsDevice to load the font into
* RETURNS:  none
*
* PURPOSE:	Load the font texture into the device
*			We keep the dev pointer around so GetSprite knows which device 
*			
*****************************************************************************/
void ImageFont::Load(GraphicsDevice *dev)
{
	
	// validate the GraphicsDevice
	if( !dev ) return;

	// Load our little font sprite sheet texture into the GraphicsDevice
	tId = dev->LoadTexture( image, 0 );
	
	// Keep the graphics device around so GetSprite can create sprites
	graphicsDevice = dev;
}

/*****************************************************************************
*
* MODULE:	Unload
*
* PARAMS:	none
* RETURNS:  none
*
* PURPOSE:	Unload the font from the current graphics device
*			Free the texture and all sprites we used.
*			
*****************************************************************************/

void ImageFont::Unload(void)
{
	int i;
	
	// Validate the GraphicsDevice
	if( !graphicsDevice ) return;

	// Free the sprites
	for( i=0; i<128; i++)
	{
		if( sId[i] )
			graphicsDevice->DeleteSprite( sId[i]);
	}

	// Free the texture
	graphicsDevice->UnloadTexture( tId );
	
	// Null the pointer we've maintained to the device
	graphicsDevice = NULL;

}

/*****************************************************************************
*
* MODULE:	SetColor
*
* PARAMS:	c - the new palette index for the font letters
* RETURNS:  none
*
* PURPOSE:	Set the font color to a new palette index.
*			Free the texture and all sprites we used.
* RULES:	Must be called PRIOR to Load.
*			Don't set the new index to 0 or you'll lose your image data.
*			
*****************************************************************************/
void ImageFont::SetColor(int c)
{
	char color=LOBYTE(c);
	char bkcolor=0;

	int i;

	// just manually filter the data in our image bits
	for( i=0; i< image->height * image->width; i++)
		if( *(image->bits + i) )
			*(image->bits + i) = color;
		else
			*(image->bits + i) = bkcolor;

}

/*****************************************************************************
*
* MODULE:	GetHeight
*
* PARAMS:	none
* RETURNS:  The height of a character for this font.
*
* PURPOSE:	Get the height of a character for this font.
* NOTES:	Note a part of device independant class Font, so you cannot use
*           this in a device independant manner.  Maybe it should be in Font?
*			
*****************************************************************************/
int ImageFont::GetHeight( void )
{
	// return the height!
	return height;
}

/*****************************************************************************
*
* MODULE:	GetWidth
*
* PARAMS:	none
* RETURNS:  The width of a character for this font.
*
* PURPOSE:	Get the width of a character for this font.
* NOTES:	Note a part of device independant class Font, so you cannot use
*           this in a device independant manner.  Maybe it should be in Font?
*			
*****************************************************************************/
int ImageFont::GetWidth( void )
{
	// return the width!
	return width;
}

/***************
GetPos
***************/
void ImageFont::GetPos(char c, int imgWidth, int &x, int &y)
{
	int rowCount = imgWidth / width;
	x = c % rowCount;
	y = c / rowCount;
	x *= width;
	y *= height;
}

/*****************************************************************************
*
* MODULE:	textOut
*
* PARAMS:	dev - a pointer to the GraphicsDevice to output the string into
*			x0  - x location to draw text at.
*			y0  - y location to draw text at.
*			x1	- (out) final x location
*			y1	- (out) final y location
*			sz  - the string to draw the text of.
* RETURNS:  none
*
* PURPOSE:	Output a text string into a GraphicsDevice at a specified location.
* NOTES:	Note a part of device independant class Font, so you cannot use
*           this in a device independant manner.  Maybe it should be in Font?
*			
*****************************************************************************/
void ImageFont::Draw(int x0, int y0, int &x1, int &y1, char *str, bool draw)
{
	int i;
	int num=strlen( str );

	//initialize draw at starting location
	x1=x0;
	y1=y0;

	//loop through each char and draw it to the screen
	for(i=0; i<num; i++)
	{
		if (draw)
			graphicsDevice->DrawSprite( GetSprite(str[i]), x1, y1, true);
		x1+=width;
	}
	y1+=height;
}

/*****************************************************************************
*
* MODULE:	GetFont
*
* PARAMS:	name - name of the font to synthesize
*           size - specifies the point size to create
* RETURNS:  none
*
* PURPOSE:	Create the font of the specified name and size
* NOTES:	This would be more readable if broken down into a series of
*			smaller steps.  Not sure that's worth the effort since this works.
*			
*****************************************************************************/
void ImageFont::GetFont(char *name, int size)
{
	char fontName[32];
	sprintf(fontName, "%s_%d", name, size);
	Options::Load(fontName);
	char option[32];
	sprintf(option, "%s/font/width", fontName);
	Options::Get(option, width);
	sprintf(option, "%s/font/height", fontName);
	Options::Get(option, height);
	Palette *pal;
	ImageFile::Read(fontName, image, pal);
	delete pal;
}
