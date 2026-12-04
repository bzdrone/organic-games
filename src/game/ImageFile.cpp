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

FILE *Fopen(const char *name, const char *mode)
{
  return fopen(name, mode);
}

size_t Fread(void *ptr, size_t size, size_t count, FILE *f)
{
  return fread(ptr, size, count, f);
}

int Getc(FILE *f)
{
  return getc(f);
}
 
void ImageFile::Read(char *name, Image *&image, Palette *&pal)
{
	char fullName[512];
	sprintf(fullName, "data" PATH_SEP "%s.pcx", name);
	FILE *f = Fopen(fullName, "rb");
	if (f == NULL)
	{
		image = NULL;
		pal = NULL;
		return;
	}
	// read image
	PCXHeader hdr;
	Fread(&hdr, sizeof(hdr), 1, f);
	int width = hdr.Xmax - hdr.Xmin + 1;
	int height = hdr.Ymax - hdr.Ymin + 1;
	image = new Image(width, height);
	char *line = image->bits;
	for (int y = 0; y < height; ++y)
	{
		int x = 0;
		while (x < hdr.BytesPerLine)
		{
			int c = Getc(f);
			int n = 1;
			if ((c & 0xc0) == 0xc0)
			{
				n = c & 0x3f;
				c = Getc(f);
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
	Fread(buffer, sizeof(char), 1, f);
	Fread(buffer, sizeof(char) * 3, 256, f);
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

void ImageFile::Write(char *name, Image *image, Palette *pal)
{
	int i;
	char fullName[512];
	sprintf(fullName, "save\\%s.pcx", name);
	FILE *f = fopen(fullName, "wb");
	if (f == NULL)
	{
		return;
	}
	PCXHeader hdr;
	memset(&hdr, 0, sizeof(hdr));
	hdr.BitsPerPixel = 8;
	hdr.BytesPerLine = image->width;
	hdr.Xmin = 0;
	hdr.Xmax = image->width - 1;
	hdr.Ymin = 0;
	hdr.Ymax = image->height - 1;
	hdr.Manufacturer = 10;
	hdr.Version = 5;
	hdr.Encoding = 1;
	hdr.HRez = image->width;
	hdr.VRez = image->height;
	U8 greyScale = 0;
	for (i = 0; i < 15; i++)
	{
		U8 *c = &hdr.Colormap[i*3];
		c[0] = greyScale;
		c[1] = greyScale;
		c[2] = greyScale;
		greyScale += 16;
	}
	hdr.NPlanes = 1;
	hdr.PaletteInfo = 1;
	fwrite(&hdr, sizeof(hdr), 1, f);
	char *line = image->bits;
	for (int y = 0; y < image->height; y++)
	{
		int x = 0;
		while (x < image->width)
		{
			int c = line[x];
			int n = 1;
			++x;
			n |= 0xc0;
			fputc(n, f);
			fputc(c, f);
		}
		line += image->width;
	}
	fputc(0, f);
	for (int i = 0; i < 256; i++)
	{
		Color &c = pal->colors[i];
		fputc(c.r, f);
		fputc(c.g, f);
		fputc(c.b, f);
	}
	fclose(f);
}
