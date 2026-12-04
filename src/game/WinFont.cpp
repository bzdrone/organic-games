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

#include "ImageFile.h"
#include "Options.h"
#include "Palette.h"

// declaration of WinFont Class
class WinFont : public Font {
public:
	WinFont(char *name, int size);
	~WinFont( );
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
	Image* GetFont(char *name, int size);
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
	return new WinFont(name, size);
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


//WinFont Implementation

/*****************************************************************************
*
* MODULE:	Winfont constructor
*
* PARAMS:	name - name of the font to synthesize
*           size - specifies the point size to create
* RETURNS:  none
*
* PURPOSE:	Create a WinFont instance with the specified font and size
*			
*****************************************************************************/
WinFont::WinFont(char *name, int size)
{
	//allocate our sprite tracking array
	sId = new int[128];
	//read the font into the image
	image = GetFont( name, size );

#if 0
	// enable this to generate font image files
	char fontName[32];
	sprintf(fontName, "%s_%d", name, size);
	Palette *pal = new Palette();
	for (int i = 0; i < 256; i++)
		pal->colors[i] = Color(i, i, i);
	pal->colors[1] = Color(255, 255, 255);
	ImageFile::Write(fontName, image, pal);
	delete pal;

	char option[32];
	Options::Clear(fontName);
	sprintf(option, "%s/font/width", fontName);
	Options::Set(option, width);
	sprintf(option, "%s/font/height", fontName);
	Options::Set(option, height);
	Options::Save(fontName);
#endif
}

/*****************************************************************************
*
* MODULE:	Winfont destructor
*
* PARAMS:	name - name of the font to synthesize
*           size - specifies the point size to create
* RETURNS:  none
*
* PURPOSE:	Create a WinFont instance with the specified font and size
*			
*****************************************************************************/
WinFont::~WinFont( )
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
int WinFont::GetSprite(char c)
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
void WinFont::Load(GraphicsDevice *dev)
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

void WinFont::Unload(void)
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
void WinFont::SetColor(int c)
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
int WinFont::GetHeight( void )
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
int WinFont::GetWidth( void )
{
	// return the width!
	return width;
}

/***************
GetPos
***************/
void WinFont::GetPos(char c, int imgWidth, int &x, int &y)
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
void WinFont::Draw(int x0, int y0, int &x1, int &y1, char *str, bool draw)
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
Image* WinFont::GetFont(char *name, int size)
{
	int i,w,h,aw;
	HDC screenDC;
	HDC memDC;
	char* bits=NULL;
	LOGFONT font;
	HFONT hfont, hfontold;

	// Initialize the sprite IDs to 0
	for( i=0; i<128; i++)
		sId[i]=0;

	screenDC=GetDC( NULL );
	memDC=CreateCompatibleDC(screenDC);

	// create a font that satisfies our specified size and face name
	font.lfHeight = MulDiv(size, GetDeviceCaps(memDC, LOGPIXELSY), 72);
	font.lfWidth = 0;
	font.lfEscapement = 0;
	font.lfOrientation = 0; 
	font.lfWeight = 0;
	font.lfItalic = FALSE;
	font.lfUnderline = FALSE;
	font.lfStrikeOut = FALSE; 
	font.lfCharSet = ANSI_CHARSET;
	font.lfOutPrecision = OUT_DEFAULT_PRECIS;
	font.lfClipPrecision = CLIP_DEFAULT_PRECIS; 
	font.lfQuality = DEFAULT_QUALITY;
	font.lfPitchAndFamily= DEFAULT_PITCH | FF_DONTCARE;
	strcpy( font.lfFaceName, name );

	hfont = CreateFontIndirect( &font );
	hfontold = (HFONT) SelectObject( memDC, hfont );	

	// Get the extexts of the font we created
	SIZE cellsize;
	GetTextExtentPoint32( memDC, "Aj", 1, &cellsize );

	width = cellsize.cx;
	height = cellsize.cy;

	// Calculate the extents of our texture
#if 0
	w = 128*width;
	h = height;
#else
	w = 256;
	h = 256;
#endif
	// The adjusted width must be DWORD aligned.  It already will be because it's
	// divisible by 128, but let's worry about it just for fun.
	aw = (((w+3)>>2)<<2);

	// allocate a temporary buffer to hold the GetDIBBits (DWORD aligned) data.
	bits = new char[aw*h];

	// create a new Image of the necessary dimensions
	Image* pimage = new Image(w,h);

	// load a bitmap into our memory DC so we can get bits out of it
	HBITMAP hbitmapold;
	HBITMAP hbitmap = CreateCompatibleBitmap( memDC,w,h );
	hbitmapold = (HBITMAP) SelectObject( memDC, hbitmap );

	// create a string with all the chars in the book
	char sz[128];
	for(i=0; i<32; i++)
		sz[i]=32;
	for( i=32; i<127; i++)
		sz[i]=LOBYTE( i );
	sz[127]=0;

	// set up the colors to get black background/white foreground
	COLORREF oldBkColor=SetBkColor( memDC,RGB(0,0,0));
	COLORREF oldTextColor=SetTextColor( memDC,RGB(255,255,255));

	// output our char string into the memDC/bitmap
	for (i = 0; i < 128; i++)
	{
		char c = (char)i;
		if (c < 32)
			c = 32;
		int x, y;
		GetPos(i, pimage->width, x, y);
		sz[0] = c;
		sz[1] = 0;
		TextOut( memDC, x, y, sz, strlen(sz) );
	}

	// restore previous colors just for good form
	SetBkColor( memDC,oldBkColor);
	SetTextColor( memDC,oldTextColor);

	// allocate a buffer for the bitmap info/color table combo
	BITMAPINFO* pbmi=(BITMAPINFO*) GlobalAlloc(GPTR, sizeof( BITMAPINFO ) + sizeof( RGBQUAD )*256);

	// fill out the bitmap info to tell GetDIBits what color representation we want
	pbmi->bmiHeader.biBitCount = 8;
	pbmi->bmiHeader.biClrImportant = 0;
	pbmi->bmiHeader.biClrUsed = 0;
	pbmi->bmiHeader.biCompression = BI_RGB;
	pbmi->bmiHeader.biHeight = -h;
	pbmi->bmiHeader.biPlanes = 1;
	pbmi->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	pbmi->bmiHeader.biSizeImage = 0;
	pbmi->bmiHeader.biWidth = w;
	pbmi->bmiHeader.biXPelsPerMeter = 0;
	pbmi->bmiHeader.biYPelsPerMeter = 0;

	// fill out the color table with 16bit indexes into the palette
	WORD wd;
	for( wd=0; wd<256; wd++)
		*((WORD*)pbmi->bmiColors +wd) = wd;

    // allocate a buffer to hold some palette entries
	LOGPALETTE* pPal = (LOGPALETTE*)LocalAlloc(LPTR, sizeof(LOGPALETTE) + 2 * sizeof(PALETTEENTRY));

    // fill out the palette data
	pPal->palNumEntries = 2;
    pPal->palVersion    = 0x300;

    pPal->palPalEntry[0].peRed   = (BYTE)0;
    pPal->palPalEntry[0].peGreen = (BYTE)0;
    pPal->palPalEntry[0].peBlue  = (BYTE)0;
    pPal->palPalEntry[0].peFlags = (BYTE)0;
    
    pPal->palPalEntry[1].peRed   = (BYTE)255;
    pPal->palPalEntry[1].peGreen = (BYTE)255;
    pPal->palPalEntry[1].peBlue  = (BYTE)255;
    pPal->palPalEntry[1].peFlags = (BYTE)0;

	// Load up our palette
	HPALETTE hpal = CreatePalette(pPal);
    LocalFree((HANDLE)pPal);


	//realize the special mask palette before translating into format compat w/screen dc
	hpal = SelectPalette(memDC,hpal,FALSE);
    RealizePalette(memDC);	

	// now read our bits out of the memDC/bitmap into our DWORD aligned buffer
	GetDIBits( memDC, hbitmap, 0, h, bits, pbmi, DIB_PAL_COLORS);

	// restore previous palette for good form
	hpal = SelectPalette(memDC,hpal,FALSE);
	DeleteObject( hpal );

	// now copy from our DWORD aligned buffer to the non-aligned image buffer
	for( i=0; i< h; i++)
		memcpy( pimage->bits + i*w, bits + i*aw, w);

	// free everything
	delete[] bits;
	GlobalFree( pbmi );
	SelectObject( memDC, hbitmapold);
	DeleteObject( hbitmap );
	SelectObject( memDC, hfontold );
	DeleteObject( hfont );
	DeleteDC( memDC );
	ReleaseDC( NULL, screenDC );

	// return a pointer to the image we created.
	return pimage;

}

