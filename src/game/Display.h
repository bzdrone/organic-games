#ifndef DISPLAY_H
#define DISPLAY_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

/*

  This is the base class for things like status displays whose main
  function is to display information. They update once per frame
  which is not the same as once per world turn. The information in
  a display is not kept in sync between machines in a multiplayer game.
  a display may also respond to and modify local input

*/

class DisplayElement;

class Display {
public:
	Display(char *name);

	virtual void Init(void);
	virtual void Clean(void);

	virtual void Sample(void);
	virtual void Draw(void);

	char *name;
	DisplayElement *root;
};

#endif
