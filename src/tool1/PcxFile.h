#ifndef __PCXFILE_H__
#define __PCXFILE_H__

// A General Pcx file loader
// Image and palette information are loaded into memory in a format that is easy
// to read from, write to , save and load.

#include "Game.h"

#pragma pack (push,1)

typedef struct {
   U8  manufacturer;    // must be 10
   U8  version;         // 0, 2, 3, or 5
   U8  encoding;        // 1 = run-length image compression, 0 = uncomp.
   U8  bitsperpixel;    // number of bits per pixel per plane
   U16 x0;		        // left edge
   U16 y0;		        // top edge
   U16 x1;			    // right edge
   U16 y1;				// bottom edge
   U16 hres;		    // horizontal resolution in dpi
   U16 vres;		    // vertical resolution in dpi
   U8  colormap16[48];  // palette for 16-color images
   U8  reserved;        // 0
   U8  nplanes;         // number of planes per pixel
   U16 pitch;			// number of U8s per line (even)
   U16 paletteinfo;		// 1 = color/bw  2 = grayscale
   U16 screenwidth;		// in pixels
   U16 screenheight;	// in pixels
   U8  pad[54];         // 0
}  pcxheader_t;

#pragma pack (pop)



class PcxFile {

public:

int width;
int height;
int bpp;
U8 * bits;
U8   pal[768];


PcxFile();
~PcxFile();

bool Load(char * filename);
bool Save(char * filename);
bool Clean();

private:

pcxheader_t h;

};









#endif //__PCXFILE_H__