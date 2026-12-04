#ifndef PALETTE_H
#define PALETTE_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class Color {
public:
	Color(void)
	{
	}

	Color(int r0, int g0, int b0)
	{
		r = (U8)r0;
		g = (U8)g0;
		b = (U8)b0;
	}

	U8 r, g, b;
};

class Palette {
public:
	Color colors[256];

	// find closest matching color
	int Find(Color const &color);

	// set the palette that everyone should use
	static void SetCommon(Palette *pal);

	// return the current common palette
	static Palette *GetCommon(void);

protected:
	static Palette *common;
};

#endif
