#ifndef IMAGEFILE_H
#define IMAGEFILE_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class Image;
class Palette;

class ImageFile {
public:
	static void Read(char *name, Image *&image, Palette *&pal);
	static void Write(char *name, Image *image, Palette *pal);
};

#endif
