#ifndef MENU_H
#define MENU_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class Player;

class Menu {
public:
	static void Init(void);
	static void Clean(void);

	// clear out the last menu
	virtual void Clear(void) = 0;

	// set the current menu
	virtual void Set(int count, char **menu, int cancelItem = 0) = 0;

	// add an item to the current menu
	virtual void Add(char *item) = 0;

	// set the player controlling the menu
	virtual void SetPlayer(Player *p) = 0;

	// get the player controlling the menu
	virtual Player *GetPlayer(void) = 0;

	// process the menu (ie handle input events)
	virtual void Update(void) = 0;

	// draw the menu
	virtual void Draw(void) = 0;

	// save the state of the menu
	virtual void Store(void) = 0;

	// set the selected item
	virtual void Select(int item) = 0;

	int selection;
	bool select;
};

extern Menu *menu;

#endif
