#include "Common.h"

#include "Video.h"
#include "Palette.h"
#include "Image.h"
#include "Log.h"
#include "App.h"
#include "Input.h"
#include "Options.h"
#include "Rect2.h"

#undef RGB
#define RGB(r,g,b) ((r)<<24|(g)<<8|(b)<<0)
typedef int COLORREF;

// definitions & typedefs
#define MAX_TEXTURES 1024
#define MAX_SPRITES 1024

typedef struct _VIDEO_SPRITE {
  int tId;
  int x0;
  int y0;
  int x1;
  int y1;
  int xO;
  int yO;
} VIDEO_SPRITE;

// const globals
static int WIDTH = 320;
static int HEIGHT = 240;

typedef Image *ImagePtr;

// declaration of WinVideo Class
class PngVideo : public Video {
public:
  PngVideo(void);
  ~PngVideo();
  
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
  
  Image *backBits;
  Palette *palette;
  ImagePtr *bitmap;
  ImagePtr *bitmapMask;
  VIDEO_SPRITE *videoSprite;
  Rect2 clipRect;
};

// globals
Video *video = NULL;
static PngVideo *pngVideo;

// implementation of Video class
void Video::Init(void)
{
  Options::Get("options/video/width", WIDTH, WIDTH);
  Options::Get("options/video/height", HEIGHT, HEIGHT);

  pngVideo = new PngVideo();
  video = pngVideo;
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
  pngVideo->Blit(true,RGB(96,96,96));
}

PngVideo::PngVideo(void)
{
  backBits = new Image(WIDTH, HEIGHT);
  palette = NULL;
  bitmap = new ImagePtr[MAX_TEXTURES];
  bitmapMask = new ImagePtr[MAX_TEXTURES];
  int i;
  for( i=0; i< MAX_TEXTURES; i++) {
    bitmap[i]=NULL;
    bitmapMask[i]= NULL;
  }
  videoSprite = new VIDEO_SPRITE[MAX_SPRITES];
  for( i=0; i< MAX_TEXTURES; i++)
    videoSprite[i].tId = 0;
	
  //blank out the background buffer
  PngVideo::Clear(RGB(0,0,0));
}

PngVideo::~PngVideo()
{
  int i;
  for( i=1; i<MAX_TEXTURES; i++)
    PngVideo::UnloadTexture(i);
  delete[] bitmap;
  delete[] bitmapMask;
  for( i=1;i<MAX_SPRITES; i++ )
    PngVideo::DeleteSprite(i);
  delete[] videoSprite;
  delete palette;
  delete backBits;
}

void PngVideo::Blit(bool bClearBk, COLORREF cr)
{
  int xDst = 0;
  int yDst = 0;
  int xSrc = 0;
  int ySrc = 0;
  // BOOL ok = BitBlt(videoDC, xDst, yDst, WIDTH, HEIGHT, backDC, xSrc, ySrc, SRCCOPY);
  bool ok = true;
  if (false && !ok)
    consoleLog.Print("Bad Blit\n");
  if(bClearBk)
    PngVideo::Clear(cr);
}

void PngVideo::Clear(COLORREF cr)
{
  //  RECT rect = { 0, 0, WIDTH-1, HEIGHT-1 };
  //  brush.lbStyle = PS_SOLID;
  //  brush.lbColor = cr;
  //  brush.lbHatch = (LONG)0;
  //  FillRect(backDC, &rect, hbr);
}


void PngVideo::SetPalette(Palette *pal)
{
  if (palette) {
    delete palette;
    palette = NULL;
  }

  if (!pal)
    return;

  palette = new Palette();
  *palette = *pal;
}

int PngVideo::LoadTexture(Image *image, int transparent)
{
  //lets not bother with a null image
  if(!image)
    return -1;

  //search the hbitmap array for an open tId.
  // todo:   If none found, expand array.
  int tId=0;
  
  for(int i=1; i< MAX_TEXTURES; i++){
    if( !bitmap[i] ){
      tId = i;
      break;
    }
  }
  
  //did we find an open ID?
  if( !tId ){
    // no, delete resources & return a failure code
    return -1;
  }

  Image *newImage = new Image(image->width, image->height);
  memcpy(newImage->bits, image->bits, image->width * image->height);

  bitmap[tId] = newImage;
  //bitmapMask[tId] = hbmpMask;
  
  return tId;
}

void PngVideo::UnloadTexture(int tId)
{
  //validate the texture id is inbounds
  if( tId<1 || tId>= MAX_TEXTURES )
    return;
	
  //validate the texture was even allocated
  if( !bitmap[ tId ] )
    return;
  
  delete bitmap[ tId ];
  bitmap[ tId ] = NULL;
  bitmapMask[ tId ] = NULL;
}

int PngVideo::AddSprite(int tId, int x0, int y0, int x1, int y1, int xO, int yO)
{
  int sId=0;
  
  //validate the texture id is inbounds
  if ( tId<1 || tId>= MAX_TEXTURES )
    return -1;
  
  //validate the texture was even allocated
  if ( !bitmap[ tId ] )
    return -1;
  
  // search for an open sprite ID (doesn't have a texture assigned yet
  for (int i=1; i< MAX_SPRITES; i++) {
    if (!videoSprite[i].tId ) {
      sId = i;
      break;
    }
  }
  
  // did we find an open sId?
  if( !sId )
    // no, fail the call
    return -1;
  else {
    // yes, keep the sprite
    videoSprite[sId].tId = tId;
    videoSprite[sId].x0 = x0;
    videoSprite[sId].y0 = y0;
    videoSprite[sId].x1 = x1;
    videoSprite[sId].y1 = y1;
    videoSprite[sId].xO = xO;
    videoSprite[sId].yO = yO;
  }
  return sId;
}

void PngVideo::DeleteSprite(int sId)
{
  //validate the sprite id is inbounds
  if ( sId<1 || sId>= MAX_SPRITES )
    return;

  // blank out the texture Id so it's available
  videoSprite[ sId ].tId = 0;
}

void PngVideo::Draw(int sId, int x0, int y0)
{
  //ideally we'd only validate these in a debug build and dump an error
  if ( sId<1 || sId>= MAX_SPRITES )
    return;
  if ( !videoSprite[ sId ].tId )
    return;
  if( !bitmap[ videoSprite[ sId ].tId ])
    return;
 
  Image *drawBits = bitmap[videoSprite[sId].tId];

  x0 -= videoSprite[sId].xO;
  y0 -= videoSprite[sId].yO;
  int dx = videoSprite[sId].x1 - videoSprite[sId].x0;
  int dy = videoSprite[sId].y1 - videoSprite[sId].y0;
  int x1 = x0 + dx;
  int y1 = y0 + dy;
  int srcY = videoSprite[sId].y0;
  for (int y = y0; y < y1; y++, srcY++)
  {
    int srcX = videoSprite[sId].x0;
    for (int x = x0; x < x1; x++, srcX++)
    {
      int dst = y * backBits->width + x;
      int src = srcY * drawBits->width + srcX;
      backBits->bits[dst] = drawBits->bits[src];
    }
  }
}


void PngVideo::DrawSprite(int sId, int x0, int y0, bool bTransparent)
{
  //ok, let's cheat... if bTransparent is false then let's call the other overload.
  if( !bTransparent ){
    PngVideo::Draw(sId, x0, y0);
    return;
  }
  
  //ideally we'd only validate these in a debug build and dump an error
  if( sId<1 || sId>= MAX_SPRITES ) return;
  if( !videoSprite[ sId ].tId ) return;
  if( !bitmap[ videoSprite[ sId ].tId ]) return;
  
  Image *drawBits = bitmap[videoSprite[sId].tId];

  x0 -= videoSprite[sId].xO;
  y0 -= videoSprite[sId].yO;
  int dx = videoSprite[sId].x1 - videoSprite[sId].x0;
  int dy = videoSprite[sId].y1 - videoSprite[sId].y0;
  int x1 = x0 + dx;
  int y1 = y0 + dy;
  int srcY = videoSprite[sId].y0;
  for (int y = y0; y < y1; y++, srcY++)
  {
    int srcX = videoSprite[sId].x0;
    for (int x = x0; x < x1; x++, srcX++)
    {
      int dst = y * backBits->width + x;
      int src = srcY * drawBits->width + srcX;
      backBits->bits[dst] = drawBits->bits[src];
    }
  }
}

void PngVideo::DrawLine(int x0, int y0, int x1, int y1, int color)
{
}

void PngVideo::SetSize(int dx, int dy)
{
  WIDTH = dx;
  HEIGHT = dy;
}

void PngVideo::Clip(int x0, int y0, int x1, int y1)
{
  clipRect = Rect2(x0, y0, x1, y1);
}

void PngVideo::UnClip(void)
{
  clipRect = Rect2(0,0, WIDTH, HEIGHT);
}
