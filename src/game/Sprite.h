#ifndef _Sprite_
#define _Sprite_

class Sprite
{
public:
	// initialize the class
	static void Init(void);

	// clean up after the class
	static void Clean(void);

	// make sure the texture and sprite definition for the given sprite
	// are loaded on the video device
	static int Alloc(char *name);

	// allow the texture to be unloaded if all references to it are freed
	static void Free(char *name);

	// draw a sprite to the video device relative
	static void Draw(int sId);
};

#endif
