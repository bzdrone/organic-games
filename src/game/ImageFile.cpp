#include "Common.h"
#include "ImageFile.h"
#include "Palette.h"
#include "Image.h"

struct PCXHeader {
	U8 Manufacturer;
	U8 Version;
	U8 Encoding;
	U8 BitsPerPixel;
	U16 Xmin;
	U16 Ymin;
	U16 Xmax;
	U16 Ymax;
	U16 HRez;
	U16 VRez;
	U8 Colormap[48];
	U8 Reserved;
	U8 NPlanes;
	U16 BytesPerLine;
	U16 PaletteInfo;
	U8 Filler[58];
};

void ImageFile::Read(char *name, Image *&image, Palette *&pal)
{
	char fullName[512];
	sprintf(fullName, "data\\%s.pcx", name);
	FILE *f = fopen(fullName, "rb");
	if (f == NULL)
	{
		image = NULL;
		pal = NULL;
		return;
	}
	// read image
	PCXHeader hdr;
	fread(&hdr, sizeof(hdr), 1, f);
	int width = hdr.Xmax - hdr.Xmin + 1;
	int height = hdr.Ymax - hdr.Ymin + 1;
	image = new Image(width, height);
	char *line = image->bits;
	for (int y = 0; y < height; ++y)
	{
		int x = 0;
		while (x < hdr.BytesPerLine)
		{
			int c = getc(f);
			int n = 1;
			if ((c & 0xc0) == 0xc0)
			{
				n = c & 0x3f;
				c = getc(f);
			}
			while (n--)
			{
				if (x < width)
					line[x] = c;
				x++;
			}
		}
		line += width;
	}
	// read palette
	pal = new Palette();
	char buffer[3*256];
	fread(buffer, sizeof(char), 1, f);
	fread(buffer, sizeof(char) * 3, 256, f);
	char *p = buffer;
	for (int i = 0; i < 256; ++i)
	{
		Color &color = pal->colors[i];
		color.r = p[0];
		color.g = p[1];
		color.b = p[2];
		p += 3;
	}
	fclose(f);
}
