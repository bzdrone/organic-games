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

#include "PcxFile.h"
#include "stdio.h"
#include "Error.h"
#include "Log.h"

//////////////////////////////////////////////////////////////////////
// Pcx_DecodeRow
//
// Takes pcx encoded image data from psrc and writes
// raw rgb image data to pdst.
// Variable "width" is length of destination buffer pdst & is width
// of image row.
// Returns number of bytes by from psrc needed to fill width
//////////////////////////////////////////////////////////////////////

int Pcx_DecodeRow(U8 * psrc, U8 * pdst, int width)
{
int offset = 0;
U8 c = 0;
int i=0;
U8 * ps = psrc;
U8 * pd = pdst;

while(offset < width)
	{
	c = *ps;

	if(0xC0 == (0xC0 & c))
		{
		// its in code

		i = (int)(c & 0x3F);
		ps += 1;
		c  = *ps;
		}
	else
		{
		// its just one pixel

		i=1;
		}

		// copy bits to destination

	while (i > 0)
		{
		if(offset >= width)
			{
			break;
			}
		*pd = c;
		offset += 1;
		pd += 1;
		i -= 1;		 
		}

	// move to next source bit.

	ps += 1;
	}

return(ps - psrc);
}



//////////////////////////////////////////////////////////////////////
// Pcx_EncodeRow
//
// Takes raw image data from psrc and writes
// pcx encoded version to pdst.
// Variable "width" is length of source buffer psrc
// Returns number of bytes actually written to pdst
//////////////////////////////////////////////////////////////////////


int Pcx_EncodeRow(U8 * psrc, U8 * pdst, int width)
{
int offset = 0;
U8 * ps = psrc;
U8 * pd = pdst;
U8 token;
U8 colour;
int colourrun = 0;
bool endrun = 0;
bool endrow = 0;

while (!endrow)
	{
	endrun = 0;

	if(!colourrun)		// first pixel in run
		{
		colour = *ps;
		colourrun = 1;
		ps += 1;
		}
	else if(*ps == colour)  // next in run
		{
		colourrun += 1;
		ps += 1;
		}
	else if (*ps != colour)  // colour change - end run
		{
		endrun = 1;
		}

	if(colourrun == 63)		 // max length of run 
		endrun = 1;

	offset = ps - psrc;

	if(offset >= width)		 // check row width
		{
		endrun = 1;
		endrow = 1;
		}

	if(endrun)
		{
		// Ok, end of run, so write to destination

		if((colourrun == 1) && (colour < 0xC0))
			{
			// just copy single pixel

			*pd = colour;
			pd += 1;
			}
		else if (colourrun > 0)
			{
			// pixel/token combo

			token = 0xC0 | colourrun;
			*pd = token;
			pd += 1;
			*pd = colour;
			pd += 1;
			}

		// reset variables

		colourrun = 0;

		}	// end if endrun
	}	// end while

return(pd - pdst);
}


///////////////////////////////////////////////////////////
// PcxFile Class
//
// A wrapper for easily saving files as Pcx Files
// Image data is stored as rgb image bytes. 
// Supports * bit palletised images (bpp = 1)
// or 24 bit direct colour images (no palette, bpp = 3)
///////////////////////////////////////////////////////////


PcxFile::PcxFile()
{
bits = NULL;
Clean();
}


PcxFile::~PcxFile()
{
Clean();
}


bool PcxFile::Load(char * filename)
{
Assert(filename);
FILE * fp = NULL;
size_t dsize = 0;
size_t dread = 0;
U8 * d = NULL;
U8 * psrc = NULL;
int  ilen   = 0;
bool status = 0;

status = Clean();

fp = fopen(filename, "rb");

if(!fp)
	return(0);

// get the file size

fseek(fp, 0, SEEK_END);
dsize = ftell(fp);
fseek(fp, 0, SEEK_SET);

// Allocate the memory

d = new U8[dsize+2];

if(!d)
	{
	// Error
	err.Print("Error Allocating Palette Memory for file %s\n", filename);
	fclose(fp);
	Clean();
	return(0);
	}

// read in the file data

dread = fread(d, sizeof(U8), dsize, fp);

if(dread != dsize)
	{
	// Error
	err.Print("Error reading file %s\n", filename);
	fclose(fp);

	if(d)
		delete[] d;

	Clean();
	return(0);
	}

fclose(fp);

// set the header 

ZeroMemory(&h, sizeof(pcxheader_t));
memcpy(&h, d, sizeof(pcxheader_t));

// set the palette

ZeroMemory(pal, sizeof(U8) * 256);

if(h.bitsperpixel != 8)
	return(0);

if(h.nplanes == 1)
	{
	// its a palettised graphic, make a palette

	bpp = 1;

	// move to end of file, then back to palette

	psrc = d + dsize;
	psrc -= 768;

	memcpy(&pal, psrc, 768);
	}
else if(h.nplanes == 3)
	{
	bpp = 3;
	}

// set the image info

width  = h.x1 - h.x0 + 1;
height = h.y1 - h.y0 + 1;
ilen = bpp * width * height;

bits = new U8[ilen+2];

if(!bits)
	{
	// Error
	err.Print("Error Allocating Image Memory for file %s\n", filename);
	Clean();
	return(0);
	}

ZeroMemory(bits, ilen+2);
psrc = d + sizeof(pcxheader_t);

// read the image, its already in r g b order

if(h.encoding != 1)
	{
	return(0);
	}

int r=0;
int advance = 0;

if(bpp == 1)
	{

	int dbufflen = width * bpp * 2;
	U8 * dbuff = NULL;
	U8 * pdrow = NULL;

	dbuff = new U8[dbufflen];

	if(!dbuff)
		{
		// Error
		err.Print("Error Allocating Decoding Buffer for file %s\n", filename);
		Clean();
		return(0);
		}

	psrc = d + sizeof(pcxheader_t);
	pdrow = bits;
		
	for(r=0; r < height; r++)
		{
		advance = Pcx_DecodeRow(psrc, dbuff, width);
		memcpy(pdrow, dbuff, width);

		psrc += advance;	
		pdrow += width;
		ZeroMemory(dbuff, dbufflen);
		}

	if(dbuff)
		delete[] dbuff;

	}
else if (bpp == 3)
	{
	// 24 bit picture.

	int dbufflen = width * bpp * 2;
	U8 * dbuff = NULL;

	U8 * pd_r = NULL;
	U8 * pd_g = NULL;
	U8 * pd_b = NULL;
	U8 * pdrow = bits;
	
	pd_r = new U8[dbufflen];
	pd_g = new U8[dbufflen];
	pd_b = new U8[dbufflen];

	if((!pd_r) || (!pd_g) || (!pd_b))
		{
		// Error
		err.Print("Error Allocating 24 bit Decoding Buffer for file %s\n", filename);
		Clean();
		return(0);
		}

	psrc = d + sizeof(pcxheader_t);

	for(r=0; r < height; r++)
		{
		ZeroMemory(pd_r, dbufflen);	
		ZeroMemory(pd_g, dbufflen);	
		ZeroMemory(pd_b, dbufflen);	

		advance = Pcx_DecodeRow(psrc, pd_r, width);
		psrc += advance;

		advance = Pcx_DecodeRow(psrc, pd_g, width);
		psrc += advance;
		
		advance = Pcx_DecodeRow(psrc, pd_b, width);
		psrc += advance;

		// set the image bits

		int i=0;

		for(i=0; i < width; i++)
			{
			*pdrow = pd_r[i];
			pdrow++;

			*pdrow = pd_g[i];
			pdrow++;

			*pdrow = pd_b[i];
			pdrow++;
			}
		}

	if(pd_r)
		delete[] pd_r;

	if(pd_g)
		delete[] pd_g;

	if(pd_b)
		delete[] pd_b;

	}	// end if bpp = 3;

// clean up 

if(d)
	delete[] d;

return(1);
}



bool PcxFile::Save(char * filename)
{

Assert(filename);
FILE * fp = NULL;
size_t dwritten = 0;
int  ilen   = 0;

fp = fopen(filename, "wb");

if(!fp)
	{
	err.Print("Could not open pcx file to save %s\n", filename);
	return(0);
	}
	
// Set the header

ZeroMemory(&h, sizeof(pcxheader_t));

h.manufacturer = 10;    
h.version  = 5;         
h.encoding = 1;         
h.bitsperpixel = 8;	    
h.x0 = 0;		        
h.y0 = 0;		        
h.x1 = width - 1;		
h.y1 = height - 1;		
h.hres = width;		    
h.vres = height;	    

if(bpp == 1)
	{
	h.nplanes = 1;						
	h.pitch = (width + 1) & 0xFFFE;		
	}
else if (bpp == 3)
	{
	h.nplanes = 3;						
	h.pitch = (width + 1) & 0xFFFE;		
	}

h.paletteinfo = 1;		
h.screenwidth  = 0;		
h.screenheight = 0;		

// write out the header

dwritten = fwrite(&h, 1, sizeof(pcxheader_t), fp);

// some new local variables....

ilen = bpp * width * height;

int ibufflen = ilen * 3;
int advance = 0;
int r=0;
U8 * ibuff = NULL;

ibuff = new U8[ibufflen];
ZeroMemory(ibuff, ibufflen);

ilen = 0;

//.. then encode image pixels

if(bpp == 1)
	{
	U8 * ps = bits;
	U8 * pd = ibuff;

	for(r=0; r < height; r++)
		{
		advance = Pcx_EncodeRow(ps, pd, width);

		ps += width;
		pd += advance;
		ilen += advance;
		}

	// write out the pixels

	dwritten = fwrite(ibuff, 1, ilen, fp);

	}	// end if bpp == 1

else if (bpp == 3)
	{
	U8 * colbuff = NULL;
	U8 * pd = ibuff;
	int i=0;
	U8 * psourcerow = NULL;

	colbuff = new U8[ibufflen];

	// need to encode a seperate red, blue & green segment
	// for each row of image.

	for(r=0; r < height; r++)
		{
		// construct red buffer

		psourcerow = bits + (width * r * bpp);

		for(i=0; i < width; i++)
			{
			colbuff[i] = *psourcerow;
			psourcerow += bpp; 
			}

		advance = Pcx_EncodeRow(colbuff, pd, width);
		pd += advance;
		ilen += advance;

		// construct green buffer

		psourcerow = bits + (width * r * bpp) + 1;

		for(i=0; i < width; i++)
			{
			colbuff[i] = *psourcerow;
			psourcerow += bpp; 
			}

		advance = Pcx_EncodeRow(colbuff, pd, width);
		pd += advance;
		ilen += advance;

		// construct blue buffer

		psourcerow = bits + (width * r * bpp) + 2;

		for(i=0; i < width; i++)
			{
			colbuff[i] = *psourcerow;
			psourcerow += bpp; 
			}

		advance = Pcx_EncodeRow(colbuff, pd, width);
		pd += advance;
		ilen += advance;

		}	// end for r;

	// pixels encoded, so write'em out

	dwritten = fwrite(ibuff, 1, ilen, fp);

	if(dwritten != ilen)
		{
		// Error
		err.Print("Error writing 24 bit pcx file image %s\n", filename);
		}

	// clean up

	if(colbuff)
		delete[] colbuff;

	}	// end if bpp == 3


// write out the palette

if(bpp == 1)
	{
	U8 pflag = 12;

	dwritten = fwrite(&pflag, 1, 1,   fp);

	dwritten = fwrite(&pal  , 1, 768, fp);
	}

fclose(fp);

return(1);
}


bool PcxFile::Clean()
{
width  = 0;
height = 0;
bpp    = 0;

if(bits)
	{
	delete[] bits;
	bits = NULL;
	}

ZeroMemory(&pal, 768);

return(1);
}

