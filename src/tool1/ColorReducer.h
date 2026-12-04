#ifndef COLOR_REDUCER_H
#define COLOR_REDUCER_H

#include "Palette.h"

class ColorReducer {
public:
	// reset the color samples
	void Reset(void);

	// add a color sample
	void Add(const Color &c);

	// fill in the palette with the best 256 colors
	void GetPalette(Palette &pal);
};

#endif
