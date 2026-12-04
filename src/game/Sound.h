#ifndef SOUND_H
#define SOUND_H

#include "Vec2.h"

class Object;

class Sound {
public:
	void SetVolume(int volume);
	void SetPosition(const Vec2 &pos);
	void SetLooping(void);
	void Attach(Object *o);
	void Detach(void);
	void Play(void);
	void Stop(void);
	bool IsDone(void);
};

class Sounds {
public:
	// initialize the module
	static void Init(void);

	// cleanup the module
	static void Clean(void);

	// update the module
	static void Update(void);

	// allocate a sound object
	static Sound *Alloc(char *snd);

	// free a sound object
	static void Free(Sound *snd);

	// allocate, play, and free a sound
	static void Play(char *snd);
};

#endif
