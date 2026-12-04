#ifndef _Video_
#define _Video_

#include "Matrix.h"

class Image;
class Palette;

class Video {
public:
	static void Init(void);
	static void Clean(void);
	static void Update(void);

	static void BeginFrame(void);
	static void EndFrame(void);

	static void SetCameraMatrix(Matrix const &m);

	static void PushMatrix(Matrix &m);
	static void PopMatrix();

	void Dump(Image *&image, Palette *&pal);
};

#endif
