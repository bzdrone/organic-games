//////////////////////////////////////////////////////////////////
//
// Image32.cpp
//
// Version 1.0
//
// By : Steve.
//
// For : Drone's Organic Software Project
//
// Date 31 July 2000
//
// This code is all public domain - use it in what you want
// for free, as long as its not criminal.
// You use it at your own risk - I accept no liability
// for any damage caused by this code, accidentally, or otherwise.
//
//////////////////////////////////////////////////////////////////


#include "ImageUtils.h"

// A local Swap function
// I'm sure there is a standard one somewhere :(

template<class T>
void Swap(T& x, T& y)
{
T temp;

temp = y;
y = x;
x = temp;
}





//////////////////////////////////////////////////////////////
// Copy() 
// Copies image data from a 32 bit image into an 8 bit image,
// converting colours to the target images palette on the way.
//////////////////////////////////////////////////////////////

bool Copy(Image32 *srcImg, const Rect &srcRect, Image8 *dstImg, const Rect &dstRect)
{
if((!srcImg) || (!dstImg))
	return(0);

if((srcRect.x0 == srcRect.x1) || (dstRect.y0 == dstRect.y1)) 
	return(0);

Rect rsrc = srcRect;
Rect rdst = dstRect;
int w = 0;
int h = 0;
U8    * pdst = NULL;
Color * psrc = NULL;

// check source rectangle info
// note not all of destination rectangle info is used yet,
// so don't bother checking - maybe we'll implement scaling later on
// or something...

if(rsrc.x0 > rsrc.x1)
	{
	Swap(rsrc.x0, rsrc.x1);
	}

if(rsrc.y0 > rsrc.y1)
	{
	Swap(rsrc.y0, rsrc.y1);
	}

if(rsrc.x1 > srcImg->width)
	return(0);

if(rsrc.y1 > srcImg->height)
	return(0);

if(rdst.x1 > dstImg->width)
	return(0);

if(rdst.y1 > dstImg->height)
	return(0);

w = rsrc.x1 - rsrc.x0;
h = rsrc.y1 - rsrc.y0;

int x=0;
int y=0;
int c=0;

// copy the image.

for(y = 0; y < h; y++)
	{
	for(x = 0; x < w; x++)
		{
		// calculate pointer offsets..

		psrc = srcImg->data + (srcImg->width * (y+rsrc.y0)) + (x+rsrc.x0);
		pdst = dstImg->data + (dstImg->width * (y+rdst.y0)) + (x+rdst.x0);

		// ..find nearest colour..

		c = dstImg->pal.Find(*psrc);
	
		//.. & copy colour
		
		*pdst = U8(c);
		}
	}	// end for y

return(1);
}
