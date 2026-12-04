#include "Image.h"

Image::Image(int w, int h)
{
	width = w;
	height = h;
	int size = width * height;
	bits = new char[size];
}

Image::~Image()
{
	delete []bits;
}
