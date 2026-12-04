#ifndef _Palette_
#define _Palette_

class Color {
public:
	Color(void)
	{
	}

	Color(int r0, int g0, int b0)
	{
		r = r0;
		g = g0;
		b = b0;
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
