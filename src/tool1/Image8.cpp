//////////////////////////////////////////////////////////////////
//
// Image8.cpp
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

#include "Image8.h"
#include "Palette.h"
#include "Log.h"
#include "Error.h"
#include "Game.h"
#include "pcxfile.h"

Image8::Image8(int w, int h)
{
bool status = 0;

data = NULL;
width = 0;
height = 0;

if((w) &&(h))
	{
	status = Set(w,h);
	}
}


Image8::~Image8()
{
Clean();
}


bool Image8::Set(int w, int h)
{
Clean();

if((w) && (h))
	{
	int ilen = (w * h)+2;

	data = new U8[ilen];

	if(!data)
		return(0);

	width  = w;
	height = h;
	ZeroMemory(data, ilen);
	}
else
	{
	return(0);
	}

return(1);
}



bool Image8::Clean()
{
if(data)
	delete[] data;

data = NULL;
width = 0;
height = 0;
pal.Clean();
return(1);
}



bool Image8::SaveToPcx(char *name)
{
if((!data) || (!width) || (!height) || (!name))
	return(0);

PcxFile pcxf;
int i=0;
U8 * p = 0;
int ilen = 0;
bool status = 0;
	
// Set PcxFile variables

pcxf.width  = width;
pcxf.height = height;
pcxf.bpp    = 1;

// SetPalette

p = &(pcxf.pal[0]);

for(i=0; i < 256; i++)
	{
	*p = pal.colors[i].r;
	p++;

	*p = pal.colors[i].g;
	p++;

	*p = pal.colors[i].b;
	p++;
	}

// Set Image bits - a bit inefficient this, but easy to do...

ilen = width*height;

pcxf.bits = new U8[ilen+2];

if(!pcxf.bits)
	return(0);

memcpy(pcxf.bits, data, ilen);

// Ready to save file

status = pcxf.Save(name);

return(status);
}


bool Image8::DrawPixel(int x, int y, U8 c)
{
if(	(x < 0) || (x >= width) ||
	(y < 0) || (y >= height) )
	{
	return(0);
	}

if(!data)
	return(0);

int offset = (width * y) + x;
U8 * pc = data + offset;

*pc = c;

return(1);
}


bool Image8::DrawRect(int x0, int y0, int x1, int y1, U8 c)
{
if(	(x0 < 0) || (x0 >= width) ||
	(y0 < 0) || (y0 >= height)||
	(x1 < 0) || (x1 >= width) ||
	(y1 < 0) || (y1 >= height) )
	{
	return(0);
	}

int x=0;
int y=0;
bool status = 0;

for(x=x0; x < x1; x++)
	{
	for(y=y0; y < y1; y++)
		{
		status = DrawPixel(x, y, c);
		}
	}

return(1);
}





