#include "Common.h"

#include <png++/image.hpp>

#include "Log.h"
#include "Options.h"

#include "Image.h"
#include "ImageFile.h"
#include "Palette.h"

int main(int argc, char **argv)
{
  debugLog.Print("log\n");
  Options::Load("options");
  char *mode;
  Options::Get("options/record/mode", mode, "playback");
  int width;
  Options::Get("options/video/width", width, 64);
  debugLog.Print("width %d\n", width);
  Image *spriteSheet;
  Palette *spritePal;
  ImageFile::Read("sprites", spriteSheet, spritePal);
  png::image<png::rgb_pixel> image(spriteSheet->width, spriteSheet->height);
  for (int r = 0; r < spriteSheet->height; r++) {
    for (int c = 0; c < spriteSheet->width; c++) {
      Color &color = spritePal->colors[spriteSheet->bits[r*spriteSheet->width+c]];
      image[r][c] = png::rgb_pixel(color.r, color.g, color.b);
    }
  }
  image.write("sprites.png");
  return 0;
}

void *op_new(size_t sz)
{
  return malloc(sz);
}

void op_delete(void *ptr)
{
  free(ptr);
}
