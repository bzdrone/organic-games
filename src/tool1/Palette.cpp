//////////////////////////////////////////////////////////////////
//
// Palette.cpp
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

#include "palette.h"
#include "pcxfile.h"
#include "game.h"
#include "error.h"
#include "limits.h"


///////////////////////////////////////////////////
//
// Color class
//
///////////////////////////////////////////////////


Color::Color(void)
{
r = 0;
g = 0;
b = 0;
}

Color::Color(int r0, int g0, int b0)
{
r = r0;
g = g0;
b = b0;
}



///////////////////////////////////////////////////
//
// Palette class
//
///////////////////////////////////////////////////


Palette::Palette()
{
Clean();
}



bool Palette::Clean()
{
ZeroMemory(&colors, 256 * sizeof(Color));

lo_col = 0;
hi_col = 255;
return(1);
}


int  Palette::Find(const Color &color)
{
int ncol = 0;
int nr = 0;
int nb = 0;
int ng = 0;
int diff;
int lowdiff = INT_MAX;
int i=0;

// start colour comparison

for(i=lo_col; i <= hi_col; i++)
	{
	nr = (color.r - colors[i].r);
	ng = (color.g - colors[i].g);
	nb = (color.b - colors[i].b);

	diff = (nr*nr)+(ng*ng)+(nb*nb);

	if(diff < lowdiff)
		{
		// found a better colour

		ncol = i;
		lowdiff = diff;

		if(diff == 0)
			{
			// we have a precise match, stop looking
			break;
			}
		}
	}	// end for i

return(ncol);
}


bool Palette::LoadFromPcx(char * filename)
{
bool status = 0;
int i=0;
int j=0;
PcxFile pcxf;

if(!filename)
	return(0);

status = pcxf.Load(filename);

if((!status) || (pcxf.bpp != 1))
	return(0);

for(i=0; i < 256; i++)
	{
	colors[i].r = pcxf.pal[j];
	j+= 1;

	colors[i].g = pcxf.pal[j];
	j+= 1;

	colors[i].b = pcxf.pal[j];
	j+= 1;
	}

return(1);
}

