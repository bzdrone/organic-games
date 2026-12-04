/*****************************************************************************
*
* MODULE: WinVideo.CPP
*
* AUTHOR: [Chuck]
* email:  [removed]
*
* DISTRIBUTION: Entered into Pubic Domain, freely distributable
*
* PURPOSE:	Game1 declaration and implementation of WinVideo Class
*           Game1 implementation of Video Class
*
* CREATED:  ?  Drone
* MODIFIED:	03/17/00 [Chuck]
*
*****************************************************************************/
//
// NOTES
//
// RULES:  If you're using a non-zero transparent color, then you must draw
//         with transparency Enabled, or your transparent color will appear
//         as whatever color zero is when transparency is disabled.
// FIX:    Would either require additional code (less speed) or yet an additional
//         set of masks (more resources at runtime).  It's a minor issue IMHO.

// NOTES:  Unfortunately there is a MAX # fo textures and sprites, both
//         defined as 1024.  This could be improved upon.  Ids are recycled if
//         these are unloaded.

// REVISION NOTE 03/17/00 [Chuck]:
//   -Reorganized LoadTexture Color Table initialization (removed kluge)
//   -Validated more params against -1
//   -Removed Palette Realize from Draw - Added Palette Realize to Blit
//      Note to Drone - we could remove Palette Realize from Blit if we can call it
//      everytime the window focus is restored after being lost.

// REVISION NOTE 03/22/00 [Chuck]:
//   -Fixed Bitmap Mask bug in LoadTexture - had to realize a black&white palette

// REVISION NOTE 03/26/00 [Chuck]:
//   -Fixed a small memory leak from the 03/22/00 change.

// includes
#include "Common.h"

#include "Video.h"
#include "WinMain.h"
#include "Palette.h"
#include "Image.h"
#include "Log.h"
#include "App.h"
#include "Input.h"
#include "Options.h"

// definitions & typedefs
#define MAX_TEXTURES 1024
#define MAX_SPRITES 1024

typedef struct _WINVIDEO_SPRITE{
	int tId;
	int x0;
	int y0;
	int x1;
	int y1;
	int xO;
	int yO;
}WINVIDEO_SPRITE,*LPWINVIDEO_SPRITE;

// const globals
static int WIDTH = 320;
static int HEIGHT = 240;

// declaration of WinVideo Class
class WinVideo : public Video {
public:
	WinVideo(void);
	~WinVideo();

	virtual void SetPalette(Palette *pal);
	virtual int LoadTexture(Image *image, int transparent=0);
	virtual void UnloadTexture(int tId);
	virtual int AddSprite(int tId, int x0, int y0, int x1, int y1, int xO, int yO);
	virtual void DeleteSprite(int sId);

	void Draw(int sId, int x0, int y0);
	virtual void DrawSprite(int sId, int x0, int y0, bool bTransparent);
	virtual void DrawLine(int x0, int y0, int x1, int y1, int color);

	virtual void GetSize(int &dx, int &dy)
	{
		dx = WIDTH;
		dy = HEIGHT;
	}

	virtual void SetSize(int dx, int dy);
	virtual void Clip(int x0, int y0, int x1, int y1);
	virtual void UnClip(void);

	void Blit(bool bClearBk, COLORREF cr=0);
	void Clear(COLORREF cr=0);

	HDC videoDC;
	HDC backDC;
	HDC drawDC;
	HBITMAP backBits;
	HBITMAP oldBits;
    HPALETTE hPalette;
	HBITMAP* hBitmap;
	HBITMAP* hBitmapMask;
	LPWINVIDEO_SPRITE winvideoSprite;
};

static void RegisterWindowClass(void);
static void CreateMainWindow(void);
static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
static void HandleMouseEvent(UINT message, LONG lParam);
static long HandleKeyEvent(HWND hWnd, UINT message, UINT wParam, LONG lParam);
static int MapKey(int wParam, int scan, int extended);

// globals
Video *video = NULL;
static WinVideo *winVideo;
short mouseX;
short mouseY;

// implementation of Video class
void Video::Init(void)
{
	Options::Get("options/video/width", WIDTH, WIDTH);
	Options::Get("options/video/height", HEIGHT, HEIGHT);

	CreateMainWindow();
	winVideo = new WinVideo();
	video = winVideo;
}

void Video::Clean(void)
{
	if (video)
		delete video;
}

void Video::BeginDraw(void)
{
}

void Video::EndDraw(void)
{
	winVideo->Blit(true,RGB(96,96,96));
}

// implementation of WinVideo class
/*****************************************************************************
*
* MODULE:	WinVideo constructor
*
* PARAMS:	None
* RETURNS:  None
*
* PURPOSE:	Initialize the class
*			Create DCs used in draw process
*			Allocate storage for tracking textures/sprites
*			Initialize textures/sprites to known state
*			
* RULES:	must be safe to get game dc by the time this executes
*
*****************************************************************************/

WinVideo::WinVideo(void)
{
	videoDC = GetDC(mainWnd);
	backDC = CreateCompatibleDC(videoDC);
	drawDC = CreateCompatibleDC(backDC); 
	//must use videoDC or we'll get a mono background bitmap
	backBits = CreateCompatibleBitmap(videoDC, WIDTH, HEIGHT);
	oldBits = (HBITMAP)SelectObject(backDC, backBits);
	hPalette = NULL;
	hBitmap = new HBITMAP[MAX_TEXTURES];
	hBitmapMask = new HBITMAP[MAX_TEXTURES];
	int i;
	for( i=0; i< MAX_TEXTURES; i++)
	{
		hBitmap[i]=NULL;
		hBitmapMask[i]= NULL;
	}
	winvideoSprite = new WINVIDEO_SPRITE[MAX_SPRITES];
	for( i=0; i< MAX_TEXTURES; i++)
		winvideoSprite[i].tId = 0;
	
	//blank out the background buffer
	WinVideo::Clear(RGB(0,0,0));
}

/*****************************************************************************
*
* MODULE:	WinVideo destructor
*
* PARAMS:	None
* RETURNS:  None
*
* PURPOSE:	Shutdown the class
*			Delete DCs used in draw process
*			Free textures/sprites
*			Release storage for tracking textures/sprites
*			Destroy and Palettes hanging around
*			
*****************************************************************************/
WinVideo::~WinVideo()
{
	int i;
	for( i=1; i<MAX_TEXTURES; i++)
		WinVideo::UnloadTexture(i);
	delete[] hBitmap;
	delete[] hBitmapMask;
	for( i=1;i<MAX_SPRITES; i++ )
		WinVideo::DeleteSprite(i);
	delete[] winvideoSprite;
	DeleteObject( hPalette );
	DeleteDC(drawDC);
	SelectObject(backDC, oldBits);
	DeleteObject(backBits);
	DeleteDC(backDC);
	ReleaseDC(mainWnd, videoDC);
	
}

/*****************************************************************************
*
* MODULE:	Blit
*
* PARAMS:	bool bClearBk - if true the background is erased after blt to screen
*           COLORREF cr=0 - specifies RGB value to clear background to
* RETURNS:  None
*
* PURPOSE:	Copy the off screen video buffer to the screen
*			Clear the buffer if specified (default = clear to black)
*			
*****************************************************************************/

void WinVideo::Blit(bool bClearBk, COLORREF cr)
{
	HPALETTE hpal=SelectPalette( videoDC, hPalette, FALSE);
	
	RealizePalette( videoDC );
	//
	int xDst = 0;
	int yDst = 0;
	int xSrc = 0;
	int ySrc = 0;
	DWORD op = SRCCOPY;
	BOOL ok = BitBlt(videoDC, xDst, yDst, WIDTH, HEIGHT, backDC, xSrc, ySrc, op);
	if (false && !ok)
		consoleLog.Print("Bad Blit\n");
	if( bClearBk) WinVideo::Clear(cr);
	SelectPalette( videoDC, hpal, FALSE);
}

/*****************************************************************************
*
* MODULE:	Clear
*
* PARAMS:	COLORREF cr=0 - specifies RGB value to clear background to
*
* RETURNS:  None
*
* PURPOSE:	Clear the buffer if specified (default = clear to black)
*			
*****************************************************************************/
void WinVideo::Clear(COLORREF cr)
{
	RECT rect = { 0, 0, WIDTH-1, HEIGHT-1 };
	LOGBRUSH brush;

	brush.lbStyle = PS_SOLID;
	brush.lbColor = cr;
	brush.lbHatch = (LONG)0;

	HBRUSH hbr = CreateBrushIndirect( &brush );

	FillRect(backDC, &rect, hbr);

	DeleteObject( hbr );
}


/*****************************************************************************
*
* MODULE:	SetPalette
*
* PARAMS:	Palette* pal - Pointer to Palette class to be used
*
* RETURNS:  None
*
* PURPOSE:	Create a Windows GDI Palette using the Palette class specified
*			Realize the GDI Palette
*           Keep the Palette around for reading in images
*           If a previous existed, destroy it
*			
*****************************************************************************/
void WinVideo::SetPalette(Palette *pal)
{
	LOGPALETTE          *pPal;
	HPALETTE			hpal;
	
	if( !pal ) return;
	
	//clear out the previous palette if loaded
	if( hPalette)
	{
		DeleteObject( hPalette );
		hPalette = NULL;
	}

    pPal = (LOGPALETTE*)LocalAlloc(LPTR,sizeof(LOGPALETTE) + 256 * sizeof(PALETTEENTRY));

    pPal->palNumEntries = 256;
    pPal->palVersion    = 0x300;

    for (int i = 0; i < 256; i++){
        pPal->palPalEntry[i].peRed   = pal->colors[i].r;
        pPal->palPalEntry[i].peGreen = pal->colors[i].g;
        pPal->palPalEntry[i].peBlue  = pal->colors[i].b;
        pPal->palPalEntry[i].peFlags = (BYTE)0;
    }
    

	hPalette = CreatePalette(pPal);
    LocalFree((HANDLE)pPal);

    hpal = SelectPalette(videoDC,hPalette,FALSE);
    RealizePalette(videoDC);
	SelectPalette(videoDC,hpal,FALSE);

}

/*****************************************************************************
*
* MODULE:	LoadTexture
*
* PARAMS:	Image* image		Pointer to Image class to be loaded
*           int transparent=0 	Color that we shall consider transparent
*
* RETURNS:  tID					An Idendifier for the texture that was loaded
*								-1 if the texture could was not loaded
*
* PURPOSE:	Load the texture in as a format compatable with the display device
*
* RULES:	If the tranparent color is non-zero, the texture must be drawn
*			with transparency enabled (or the transparent color will be drawn
*			as color 0, usually black).
*			
*****************************************************************************/
int WinVideo::LoadTexture(Image *image, int transparent)
{
	HBITMAP hbmp,hbmpMask;
	HPALETTE hpal;
	LOGPALETTE* pPal;

	BITMAPINFO* pbmi;
    pbmi = (BITMAPINFO*)LocalAlloc(LPTR,sizeof(BITMAPINFO) + 256 * sizeof(RGBQUAD));

	//lets not bother with a null image
	if(!image) return -1;

	// BITMAPINFOHEADER is so much quicker to fill out than V4, V5.
	pbmi->bmiHeader.biSize = sizeof( BITMAPINFOHEADER );
	pbmi->bmiHeader.biWidth =(LONG) image->width;
	//top down or bottom up?  Lets assume we flip it.
	pbmi->bmiHeader.biHeight =0 - (LONG) image->height;
	pbmi->bmiHeader.biPlanes = 1;
	pbmi->bmiHeader.biBitCount = 8;
	pbmi->bmiHeader.biCompression = BI_RGB;
	pbmi->bmiHeader.biSizeImage = 0;
	pbmi->bmiHeader.biXPelsPerMeter = 1;
	pbmi->bmiHeader.biYPelsPerMeter = 1;
	pbmi->bmiHeader.biClrUsed = 0 ;
	pbmi->bmiHeader.biClrImportant = 0;

	// prep the palette indexes.
	WORD w;
	for( w=0; w<256; w++)
		*((WORD*)pbmi->bmiColors +w) = w;

	// prep the bit fields - must originate as DWORD aligned.
	int dwAdjustedBytes = ((image->width+3)>>2)<<2;
	int dwAdjustedSize  = dwAdjustedBytes*image->height;
	char* lpbits	 = new char[dwAdjustedSize];
	char* lpbitsMask = new char[dwAdjustedSize];

	// ok, now read each scanline compensating for alignment
	int i;
	if( dwAdjustedBytes == image->width )
		//no alignment probs - just copy the bits
		memcpy( lpbits, image->bits, dwAdjustedSize );
	else
		for( i=0; i<image->height; i++)
			memcpy((BYTE*)(lpbits+i*dwAdjustedBytes),
					(BYTE*)(image->bits + i*image->width), image->width);

    //copy bits into mask bits
	memcpy( lpbitsMask, lpbits, dwAdjustedSize );


	BYTE trans_color = LOBYTE( LOWORD( transparent) );
	
	/* MASK BITMAP
					*/

	//now, create the mask
	// in the mask, tranparent color becomes white, non transparent = black
	for(i = 0; i< dwAdjustedSize; i++)
	{
		if( *(BYTE*)(lpbitsMask+i) == (BYTE)trans_color)
			*(BYTE*)(lpbitsMask+i) = (BYTE)1;
		else
			*(BYTE*)(lpbitsMask+i)=(BYTE)0;
	}

	//create a special black&white palette just for the mask
    pPal = (LOGPALETTE*)LocalAlloc(LPTR,sizeof(LOGPALETTE) + 2 * sizeof(PALETTEENTRY));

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

	hpal = CreatePalette(pPal);
    LocalFree((HANDLE)pPal);


	//realize the special mask palette before translating into format compat w/screen dc
	hpal = SelectPalette(videoDC,hpal,FALSE);
    RealizePalette(videoDC);
	//create the mask bitmap
	hbmpMask = CreateCompatibleBitmap( videoDC, image->width, image->height);
	SetDIBits( videoDC, hbmpMask, 0, image->height, lpbitsMask, pbmi, DIB_PAL_COLORS);
	hpal = SelectPalette(videoDC,hpal,FALSE);
	DeleteObject( hpal );

	/* MAIN BITMAP
					*/
	//realize the palette before translating the bits into format compat w/screen dc
	hpal = SelectPalette(videoDC,hPalette,FALSE);
    RealizePalette(videoDC);

	//kill the transparent color in the main bitmap
	for(i = 0; i< dwAdjustedSize; i++)
	{
		if( *(BYTE*)(lpbits+i) == (BYTE)trans_color)
			*(BYTE*)(lpbits+i) = (BYTE)0;
	}

	//create the main bitmap
	// use the video dc to be sure we don't get a mono background bitmap
	hbmp = CreateCompatibleBitmap( videoDC, image->width, image->height);
	SetDIBits( videoDC, hbmp, 0, image->height, lpbits, pbmi, DIB_PAL_COLORS);
	SelectPalette(videoDC,hpal,FALSE);

	

	//now we can restore previous palette

	// release our temporary resources
	LocalFree((HANDLE)pbmi);
	delete[] lpbits;
	delete[] lpbitsMask;


	//search the hbitmap array for an open tId.
	// todo:   If none found, expand array.
	int tId=0;

	for( i=1; i< MAX_TEXTURES; i++){
		if( !hBitmap[i] ){
			tId = i;
			break;
		}
	}

	//did we find an open ID?
	if( !tId ){
		// no, delete resources & return a failure code
		DeleteObject( hbmp );
		DeleteObject( hbmpMask );
		return -1;
	}
	else{
		// yes, keep resources
		hBitmap[tId] = hbmp;
		hBitmapMask[tId] = hbmpMask;
	}

	return tId;
	
}

/*****************************************************************************
*
* MODULE:	UnloadTexture
*
* PARAMS:	tID			An Idendifier for the texture to be unloaded
*
* RETURNS:  None
*
* PURPOSE:	Unoad the texture and its mask
*			Free and resources held by texture and mask
*			Mark texture and its mask as free
*
*****************************************************************************/

void WinVideo::UnloadTexture(int tId)
{
	//validate the texture id is inbounds
	if( tId<1 || tId>= MAX_TEXTURES ) return;
	
	//validate the texture was even allocated
	if( !hBitmap[ tId ] ) return;

	//release the main bitmap
	DeleteObject( hBitmap[ tId ] );
	hBitmap[ tId ] = NULL;
	//release the mask bitmap
	DeleteObject( hBitmapMask[ tId ] );
	hBitmapMask[ tId ] = NULL;
}

/*****************************************************************************
*
* MODULE:	AddSprite
*
* PARAMS:	tId			An Identifier for the texture for this sprite
*			x0,y0		Identifies the upper left corner this sprite uses of
*						the given texture
*			x1,y1		Identifies the lower right corner this sprite uses of
*						the given texture
* RETURNS:  sId			An Identifier used to refer to the sprite later
*
* PURPOSE:	Create a sprite based on the previously loaded texture
*			The sprite consists of a given section of the texture
*			The section is bounded by x0,y0 and x1,y1
*
*****************************************************************************/

int WinVideo::AddSprite(int tId, int x0, int y0, int x1, int y1, int xO, int yO)
{
	int sId=0;

	//validate the texture id is inbounds
	if( tId<1 || tId>= MAX_TEXTURES ) return -1;

	//validate the texture was even allocated
	if( !hBitmap[ tId ] ) return -1;

	// search for an open sprite ID (doesn't have a texture assigned yet
	for( int i=1; i< MAX_SPRITES; i++){
		if( !winvideoSprite[i].tId ){
			sId = i;
			break;
		}
	}

	// did we find an open sId?
	if( !sId )
		// no, fail the call
		return -1;
	else
	{
		// yes, keep the sprite
		winvideoSprite[sId].tId = tId;
		winvideoSprite[sId].x0 = x0;
		winvideoSprite[sId].y0 = y0;
		winvideoSprite[sId].x1 = x1;
		winvideoSprite[sId].y1 = y1;
		winvideoSprite[sId].xO = xO;
		winvideoSprite[sId].yO = yO;
	}
	return sId;
}

/*****************************************************************************
*
* MODULE:	DeleteSprite
*
* PARAMS:	sId			The identifier of the sprite to be deleted
*
* RETURNS:  None
*
* PURPOSE:	Delete the Sprite
*			Identify the Sprite as unused			
*
*
*****************************************************************************/
void WinVideo::DeleteSprite(int sId)
{
	//validate the sprite id is inbounds
	if( sId<1 || sId>= MAX_SPRITES ) return;

	// blank out the texture Id so it's available
	winvideoSprite[ sId ].tId = 0;
}


/*****************************************************************************
*
* MODULE:	Draw
*
* PARAMS:	sId			The identifier of the sprite to be drawn
*			x0,y0		The screen location to draw the sprite
*
* RETURNS:  None
*
* PURPOSE:	Draw the sprite to the screen without any transparency
*			This overload must be kept around since it overrides a pure
*			virtual member of GraphicsDevice		
*
*****************************************************************************/
void WinVideo::Draw(int sId, int x0, int y0)
{

	//ideally we'd only validate these in a debug build and dump an error
	if( sId<1 || sId>= MAX_SPRITES ) return;
	if( !winvideoSprite[ sId ].tId ) return;
	if( !hBitmap[ winvideoSprite[ sId ].tId ]) return;

	//Get the texture we're using
	HBITMAP hbmp=(HBITMAP)SelectObject( drawDC, hBitmap[winvideoSprite[sId].tId] );

	//Blt the texture section - no transparency here, straight copy
	BitBlt(	backDC,
			x0 - winvideoSprite[sId].xO,
			y0 - winvideoSprite[sId].yO,
			winvideoSprite[sId].x1-winvideoSprite[sId].x0,
			winvideoSprite[sId].y1-winvideoSprite[sId].y0,
			drawDC,
			winvideoSprite[sId].x0,
			winvideoSprite[sId].y0,
			SRCCOPY);

	//restore previous selections
	SelectObject( drawDC, hbmp);

}


/*****************************************************************************
*
* MODULE:	Draw
*
* PARAMS:	sId			The identifier of the sprite to be drawn
*			x0,y0		The screen location to draw the sprite
*			bTransparent	If true, enables drawing as transparent
*
* RETURNS:  None
*
* PURPOSE:	Draw the sprite to the screen with OR without transparency
*
*****************************************************************************/
// Since draw will be called frequently we will not utilize the other overload here,
// we'll just code it twice to save a couple clock cycles each time
void WinVideo::DrawSprite(int sId, int x0, int y0, bool bTransparent)
{

	HBITMAP hbmp;
	
	//ok, let's cheat... if bTransparent is false then let's call the other overload.
	if( !bTransparent ){
		WinVideo::Draw(sId, x0, y0);
		return;
	}
	
	//ideally we'd only validate these in a debug build and dump an error
	if( sId<1 || sId>= MAX_SPRITES ) return;
	if( !winvideoSprite[ sId ].tId ) return;
	if( !hBitmap[ winvideoSprite[ sId ].tId ]) return;

	//Get the texture mask we're using
	hbmp=(HBITMAP)SelectObject( drawDC, hBitmapMask[winvideoSprite[sId].tId] );
	
	//Blt the texture mask - (erase non-transparent section from screen)
	BitBlt(	backDC,
			x0 - winvideoSprite[sId].xO,
			y0 - winvideoSprite[sId].yO,
			winvideoSprite[sId].x1-winvideoSprite[sId].x0,
			winvideoSprite[sId].y1-winvideoSprite[sId].y0,
			drawDC,
			winvideoSprite[sId].x0,
			winvideoSprite[sId].y0,
			SRCAND);

	
	//Get the texture mask we're using
	SelectObject( drawDC, hBitmap[winvideoSprite[sId].tId] );
	
	//Blt the texture mask - (XOR the "hole" we cut above with the texure)
	BitBlt(	backDC,
			x0 - winvideoSprite[sId].xO,
			y0 - winvideoSprite[sId].yO,
			winvideoSprite[sId].x1-winvideoSprite[sId].x0,
			winvideoSprite[sId].y1-winvideoSprite[sId].y0,
			drawDC,
			winvideoSprite[sId].x0,
			winvideoSprite[sId].y0,
			SRCINVERT);

	//restore previous selections
	SelectObject( drawDC, hbmp);
}

void WinVideo::DrawLine(int x0, int y0, int x1, int y1, int color)
{
	SelectObject(backDC, GetStockObject(WHITE_PEN));
	MoveToEx(backDC, x0, y0, NULL);
	LineTo(backDC, x1, y1);
	SelectObject(backDC, GetStockObject(BLACK_PEN));
}

void WinVideo::SetSize(int dx, int dy)
{
	WIDTH = dx;
	HEIGHT = dy;
	RECT winRect, clientRect;
	GetWindowRect(mainWnd, &winRect);
	int winWidth = winRect.right - winRect.left + 1;
	int winHeight = winRect.bottom - winRect.top + 1;
	GetClientRect(mainWnd, &clientRect);
	int clientWidth = clientRect.right - clientRect.left + 1;
	int clientHeight = clientRect.bottom - clientRect.top + 1;
	SetWindowPos(mainWnd, NULL, winRect.left, winRect.top,
		winWidth + (WIDTH - clientWidth), winHeight + (HEIGHT - clientHeight), 0);
	GetClientRect(mainWnd, &clientRect);

	HBITMAP newBits = CreateCompatibleBitmap(videoDC, WIDTH, HEIGHT);
	SelectObject(backDC, newBits);
	DeleteObject(backBits);
	backBits = newBits;
}

void WinVideo::Clip(int x0, int y0, int x1, int y1)
{
	HRGN hClip = CreateRectRgn(x0, y0, x1 - 1, y1 - 1);
	SelectClipRgn(backDC, hClip);
	DeleteObject(hClip);
}

void WinVideo::UnClip(void)
{
	SelectClipRgn(backDC, NULL);
}

static void RegisterWindowClass(void)
{
	// register the main window class for this application
	WNDCLASS wc;
	memset(&wc, 0, sizeof(wc));
	wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wc.lpfnWndProc = WndProc;
	wc.lpszClassName = "Game1";
	wc.hInstance = mainInst;
	if (!RegisterClass(&wc))
		exit(0);
}

static void CreateMainWindow(void)
{
	RegisterWindowClass();
	// create the main window and store its handle in mainWnd
	int x = 0;
	int y = 0;
	int width = WIDTH;
	int height = HEIGHT;
	HWND parent = 0;
	HMENU menu = 0;
	void *param = NULL;
	mainWnd = CreateWindow("Game1", "GameWindow",
		WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
		x, y, width, height,
		parent, menu, mainInst, param);
	if (mainWnd == NULL)
		exit(0);
	ShowWindow(mainWnd, SW_SHOWDEFAULT);
	UpdateWindow(mainWnd);
	RECT winRect, clientRect;
	GetWindowRect(mainWnd, &winRect);
	int winWidth = winRect.right - winRect.left + 1;
	int winHeight = winRect.bottom - winRect.top + 1;
	GetClientRect(mainWnd, &clientRect);
	int clientWidth = clientRect.right - clientRect.left + 1;
	int clientHeight = clientRect.bottom - clientRect.top + 1;
	SetWindowPos(mainWnd, NULL, winRect.left, winRect.top,
		width + (width - clientWidth), height + (height - clientHeight), 0);
	GetClientRect(mainWnd, &clientRect);
}

static int entryCount = 0;

static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	long result = 0;

	++entryCount;

	// handle windows messages
	if ((message >= WM_MOUSEFIRST) && (message <= WM_MOUSELAST))
		HandleMouseEvent(message, lParam);
	else if ((message >= WM_KEYFIRST) && (message <= WM_KEYLAST))
		result = HandleKeyEvent(hWnd, message, wParam, lParam);
	else {
		switch (message) { 
		case WM_PAINT:
			PAINTSTRUCT ps;
			HDC hdc;
			hdc = BeginPaint(hWnd, &ps);
			EndPaint(hWnd, &ps);
			break;        
			
		case WM_DESTROY:
			App::Quit();
			PostQuitMessage(0);
			break;
		
		case WM_CLOSE:
			DestroyWindow(hWnd);
			break;

		case WM_SETFOCUS:
			debugLog.Print("got focus\n");
			result = (DefWindowProc(hWnd, message, wParam, lParam));
			break;
		case WM_KILLFOCUS:
			debugLog.Print("kill focus\n");
			result = (DefWindowProc(hWnd, message, wParam, lParam));
			break;

		default:
			result = (DefWindowProc(hWnd, message, wParam, lParam));
			break;
		}
	}

	--entryCount;

	return result;
}

static void HandleMouseEvent(UINT message, LONG lParam)
{
	enum { LeftBtn, RightBtn, MiddleBtn };
	
	switch (message) {
	case WM_LBUTTONDOWN:
		input->PostEvent(Input::MOUSE, LeftBtn, Input::DOWN);
		break;
	case WM_LBUTTONUP:
		input->PostEvent(Input::MOUSE, LeftBtn, Input::UP);
		break;
	case WM_RBUTTONDOWN:
		input->PostEvent(Input::MOUSE, RightBtn, Input::DOWN);
		break;
	case WM_RBUTTONUP:
		input->PostEvent(Input::MOUSE, RightBtn, Input::UP);
		break;
	case WM_MOUSEMOVE:
		mouseX = LOWORD(lParam);
		mouseY = HIWORD(lParam);
		break;
	}
}

static long HandleKeyEvent(HWND hWnd, UINT message, UINT wParam, LONG lParam)
{
	int scan = (lParam >> 16) & 0xff;
	int extended = (lParam >> 24) & 0x1;
	int button = MapKey(wParam, scan, extended);
	switch (message) {
	case WM_KEYDOWN:
		if (lParam & (1 << 30))
		{
			// auto repeat
		}
		else
		{
			// debugLog.Print("keydown(%d): %d, scan(0x%x)\n", entryCount, button, scan);
			input->PostEvent(Input::KEYBOARD, button, Input::DOWN);
		}
		break;
	case WM_KEYUP:
		// debugLog.Print("keyup(%d): %d, scan(0x%x)\n", entryCount, button, scan);
		input->PostEvent(Input::KEYBOARD, button, Input::UP);
		break;
	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}
	return 0;
}

static int MapKey(int wParam, int scan, int extended)
{
	int key;
	switch (wParam) {
	case VK_SPACE:
		key = ' ';
		break;
	case VK_ESCAPE:
		key = '\033';
		break;
	case VK_RETURN:
		key = '\r';
		break;
	case VK_UP:
		key = ASCII_US;
		break;
	case VK_DOWN:
		key = ASCII_LF;
		break;
	case VK_LEFT:
		key = ASCII_BS;
		break;
	case VK_RIGHT:
		key = ASCII_FS;
		break;
	case VK_OEM_COMMA:
		key = ',';
		break;
	case VK_OEM_PERIOD:
		key = '.';
		break;
	case VK_OEM_4:
		key = '[';
		break;
	case VK_OEM_6:
		key = ']';
		break;
	default:
		switch (scan)
		{
		case 0x29:
			// DIK_GRAVE
			key = '~';
			break;
		default:
			if ((wParam >= 'A') && (wParam <= 'Z'))
				key = 'a' + (wParam - 'A');
			else
				key = wParam;
			break;
		}
		break;
	}
	return key;
}
