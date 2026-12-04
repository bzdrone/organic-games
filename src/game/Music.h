#ifndef MUSIC_H
#define MUSIC_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class Music {
public:
	// initialize the module
	static void Init(void);

	// cleanup the module
	static void Clean(void);

	// play a song
	static void Play(char *song);

	// stop the current song
	static void Stop(void);

	// pause the current song
	static void Pause(void);

	// resume playing the current song
	static void Resume(void);
};

#endif
