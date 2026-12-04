#ifndef VOICE_H
#define VOICE_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class Voice {
public:
	void Cancel(void);
	bool IsDone(void);
};

class Voices {
public:
	static void Init(void);
	static void Clean(void);
	static Voice *Say(char *msg);
};

#endif
