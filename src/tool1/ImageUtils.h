#ifndef IMAGEUTILS_H
#define IMAGEUTILS_H

#include "Image32.h"
#include "Image8.h"
#include "Palette.h"

struct Rect {
	int x0;
	int y0;
	int x1;
	int y1;
};


// copy part of an image from src to dst

bool Copy(Image32 *srcImg, const Rect &srcRect, Image8 *dstImg, const Rect &dstRect);

#endif
