#ifndef _ImageFile_
#define _ImageFile_

class Image;
class Palette;

class ImageFile
{
public:
	static void Read(char *name, Image *&image, Palette *&pal);
};

#endif
