#ifndef _Image_
#define _Image_

class Image
{
public:
	Image(int w, int h);
	~Image();

	int width;
	int height;
	char *bits;
};

#endif
