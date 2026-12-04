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


#include "Image32.h"
#include "Palette.h"
#include "Log.h"
#include "Error.h"
#include "Game.h"
#include "pcxfile.h"


Image32::Image32(int w, int h)
{
bool status = 0;

width = 0;
height = 0;
data = NULL;

status = Set(width, height);
Assert(status);
}



Image32::~Image32()
{
Clean();
}



bool Image32::Set(int w, int h)
{
Clean();

data = new Color[w*h];

if(!data)
	return(0);

width = w;
height = h;

return(1);
}


bool Image32::Clean()
{
width = 0;
height = 0;

if(data)
	delete[] data;

return(1);
}


bool Image32::LoadFromPcx(char *name)
{
bool status = 0;
int x=0;
int y=0;
int c=0;
Color * pcol = NULL;
U8    * psrc = NULL;
PcxFile pcxf;

Assert(name);

status = pcxf.Load(name);

if(!status)
	return(0);

psrc = pcxf.bits;

if(pcxf.bpp == 1)
	{
	status = Set(pcxf.width, pcxf.height);
	pcol = data;

	for(y=0; y < height; y++)
		{

		for(x=0; x < width; x++)
			{
			c = *psrc;
			pcol->r = pcxf.pal[(c*3)];
			pcol->g = pcxf.pal[(c*3)+1];
			pcol->b = pcxf.pal[(c*3)+2];
			
			psrc += 1;
			pcol += 1;
			}
		}	// end for y
	}
else if (pcxf.bpp == 3)
	{
	status = Set(pcxf.width, pcxf.height);
	pcol = data;

	for(y=0; y < height; y++)
		{

		for(x=0; x < width; x++)
			{
			pcol->r = *psrc;
			psrc+= 1;

			pcol->g = *psrc;
			psrc+= 1;

			pcol->b = *psrc;
			psrc+= 1;

			pcol += 1;
			}
		}	// end for y
	}	// end if

return(1);
}
