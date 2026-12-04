#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Menu.h"
#include "Interface.h"
#include "Font.h"
#include "App.h"
#include "Player.h"
#include "Storage.h"
#include "Palette.h"
#include "Clock.h"
#include "Log.h"

Menu *menu = NULL;
static Font *courier = NULL;

class MenuP : public Menu {
public:
	MenuP(void)
	{
		player = NULL;
		Clear();
	}

	virtual void Set(int count, char **menu, int cancelItem0)
	{
		itemCount = count;
		for (int i = 0; i < itemCount; i++)
			items[i] = menu[i];
		selection = 0;
		cancelItem = cancelItem0;
	}

	virtual void Add(char *item)
	{
		items[itemCount++] = item;
	}

	virtual void Draw(void)
	{
		int x0, y0, x1, y1;
		x0 = 20;
		y0 = 20;
		for (int i = 0; i < itemCount; i++)
		{
			if (selection == i)
				courier->Draw(x0 - 10, y0, x1, y1, ">");
			courier->Draw(x0, y0, x1, y1, items[i]);
			y0 = y1 + 3;
		}

		Interface::Draw(-1);
	}

	virtual void Store(void)
	{
		Storage::Store(&itemCount, sizeof(itemCount));
		Storage::Store(items, sizeof(items));
		Storage::Store(&selection, sizeof(selection));
		Storage::Store(&select, sizeof(select));
		Storage::Store(&lastControls, sizeof(lastControls));
	}

	virtual void Clear(void)
	{
		itemCount = 0;
		selection = -1;
		select = false;
		memset(&lastControls, 0, sizeof(lastControls));
		// assume the debounced controls were already on so that
		// we dont respond to buttons that were already down
		lastControls.up = true;
		lastControls.down = true;
		lastControls.select = true;
		lastControls.start = true;
	}

	void DetectEdge(Controls &controls)
	{
		Controls save = controls;
		controls.up = controls.up && !lastControls.up;
		controls.down = controls.down && !lastControls.down;
		controls.select = controls.select && !lastControls.select;
		controls.start = controls.start && !lastControls.start;
		controls.fire = controls.fire && !lastControls.fire;
		lastControls = save;
	}

	virtual void Update(void)
	{
		select = false;
		Player *controller = App::GetLocalPlayer(0);
		if (player != NULL)
			controller = player;
		if (controller)
		{
			Controls controls = controller->controls;
			DetectEdge(controls);
			if (controls.up)
				--selection;
			else if (controls.down)
				++selection;
			else if (controls.select || controls.fire)
				select = true;
			else if (controls.start)
			{
				select = true;
				selection = cancelItem;
			}
			if (selection < 0)
				selection = itemCount - 1;
			if (selection >= itemCount)
				selection = 0;
		}
	}

	virtual void Select(int item)
	{
		if (item < 0)
			return;
		if (item >= itemCount)
			return;
		selection = item;
	}

	virtual void SetPlayer(Player *p)
	{
		player = p;
	}

	virtual Player *GetPlayer(void)
	{
		return player;
	}

	int itemCount;
	char *items[10];
	int cancelItem;

	Controls lastControls;
	Player *player;
};

void Menu::Init(void)
{
	courier = Interface::AllocFont("courier", 12, Color(255, 255, 255));
	menu = new MenuP();
}

void Menu::Clean(void)
{
	delete menu;
	Interface::FreeFont(courier);
}
