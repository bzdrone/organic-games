#ifndef INTERFACE_H
#define INTERFACE_H

class Display;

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

	static void Update(void);

	// add a display object to the interface
	static void Register(Display *);
};

#endif
