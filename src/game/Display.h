#ifndef DISPLAY_H
#define DISPLAY_H

/*

  This is the base class for things like status displays whos main
  function is to display information. They update once per frame
  which is not the same as once per world turn. The information in
  a display is not kept in sync between machines in a multiplayer game.

*/

class Display {
public:
	Display(void);
	virtual void Init(void);
	virtual void Clean(void);
	virtual void Draw(void);
};

#endif
