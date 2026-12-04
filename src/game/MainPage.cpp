#include "Common.h"

#include "Shell.h"
#include "Menu.h"

class MainPage : public ShellPage {
public:
	virtual bool Update(ShellState &shellState);
};

MainPage mainPage;

ShellPage *GetMainPage(void)
{
	return &mainPage;
}

bool MainPage::Update(ShellState &shellState)
{
	if (shellState.enter)
	{
		shellState.enter = false;
		shellState.leave = false;
		static char *items[] =
		{
			"Single Player",
			"Multi Player",
			"Quit"
		};
		menu->Set(SIZEOF(items), items, 2);
	}
	if (shellState.leave)
	{
		shellState.SetState();
		return true;
	}
	menu->Update();
	if (menu->select)
	{
		switch (menu->selection)
		{
		case 0:
			shellState.SetNextState(SP_SINGLE_PLAYER);
			break;
		case 1:
			shellState.SetNextState(SP_MULTI_PLAYER);
			break;
		case 2:
			App::Quit();
			break;
		}
	}
	return false;
}

