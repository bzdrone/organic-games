#include "Common.h"

#include "Shell.h"
#include "Menu.h"
#include "Session.h"
#include "App.h"

class SinglePlayerPage : public ShellPage {
public:
	virtual bool Update(ShellState &shell);
};

ShellPage *GetSinglePlayerPage(void);

SinglePlayerPage singlePlayerPage;

ShellPage *GetSinglePlayerPage(void)
{
	return &singlePlayerPage;
}

bool SinglePlayerPage::Update(ShellState &shellState)
{
	if (shellState.enter)
	{
		shellState.enter = false;
		shellState.leave = false;
		static char *items[] =
		{
			"Back To Main",
			"Mission 1",
			"Pong",
			"One Player",
			"Two Player"
		};
		menu->Set(SIZEOF(items), items);
	}
	if (shellState.leave)
	{
		shellState.SetState();
		return true;
	}
	menu->Update();
	if (menu->select)
	{
		switch (menu->selection) {
		case 0:
			shellState.SetNextState(SP_MAIN);
			break;
		case 1:
			{
				Session *s = Session::Create(NULL);
				App::SetNext(s);
				App::SetState(AS_GAME);
				strcpy(shell->missionName, "mission1");
			}
			break;
		case 2:
			{
				Session *s = Session::Create(NULL);
				App::SetNext(s);
				App::SetState(AS_GAME);
				strcpy(shell->missionName, "tst1");
			}
			break;
		case 3:
			shell->localPlayerCount = 1;
			break;
		case 4:
			shell->localPlayerCount = 2;
			break;
		}
	}
	return false;
}
