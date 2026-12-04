#ifndef INTERFACE_H
#define INTERFACE_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class Display;
class Font;
class Color;

/*
	This class is a container for all things which are purely visual.
	Mainly it is for status displays, but it may be extended later. Any
	thing which has game play effects should not be here but be part of
	the World class instead.
*/

class Interface {
public:
	static void Init(void);
	static void Clean(void);

	// allow displays an opportunity to respond to and modify the current sample
	static void Sample(void);

	// draw all displays for the given player
	static void Draw(int playerNum);

	// add a display object to the interface
	static void Register(Display *);

	// allow fonts to be shared by displays
	static Font *AllocFont(char *name, int size, const Color &color);
	static void FreeFont(Font *font);

	static int curPlayer;
};

#endif
