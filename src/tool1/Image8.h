#ifndef IMAGE8_H
#define IMAGE8_H

#include "Game.h"
#include "Palette.h"

class Image8 {
public:

Image8(int w=0, int h=0);
~Image8();

bool Set(int w, int h);
bool Clean();
bool SaveToPcx(char *name);
bool DrawPixel(int x, int y, U8 c);
bool DrawRect(int x0, int y0, int x1, int y1, U8 c);

// Dummies for C++

Image8(Image8 & rhs);
Image8 & operator= (Image8 & rhs);

// Data

int width;
int height;
U8 *data;
Palette pal;
};

#endif
