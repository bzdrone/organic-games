#ifndef IMAGE32_H
#define IMAGE32_H

class Color;

class Image32 {
public:

Image32(int w=0, int h=0);
~Image32();

bool Set(int w, int h);
bool Clean();
bool LoadFromPcx(char *name);

// Dummies for C++

Image32(Image32 & rhs);
Image32 & operator= (Image32 & rhs);

// Data

int width;
int height;
Color *data;

};

#endif
