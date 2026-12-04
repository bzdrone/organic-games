#ifndef PALETTE_H
#define PALETTE_H

#include "game.h"

class Color {

public:

Color(void);
Color(int r0, int g0, int b0);

U8 r, g, b;
};


class Palette {

public:

Palette();


bool Clean();
int  Find(const Color &color);		// find the index of the closest matching color
bool LoadFromPcx(char * filename);	// Load palette from 8 bit pcx file


int lo_col;
int hi_col;

Color colors[256];

};

#endif
