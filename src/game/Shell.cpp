#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Shell.h"
#include "Error.h"
#include "Interface.h"
#include "Storage.h"
#include "Font.h"
#include "Player.h"
#include "Palette.h"
#include "Menu.h"
#include "Game.h"
#include "System.h"
#include "App.h"
#include "Clock.h"
#include "Input.h"
#include "Video.h"
#include "SinglePlayerPage.h"

Shell *shell = NULL;

ShellPage *GetMainPage(void);
ShellPage *GetSinglePlayerPage(void);
ShellPage *GetMultiPlayerPage(void);

class ShellP : public Shell {
public:
	ShellP(void)
		: Shell("Shell")
	{
	}

	~ShellP()
	{
	}

	virtual void Enter(void);
	virtual void Leave(void);
	virtual void Update(void);

	virtual void Store(void)
	{
		menu->Store();
		StoreData(pageId);
		StoreData(nextPageId);
		StoreData(enter);
		StoreData(leave);
	}

	virtual void Draw(void)
	{
		menu->Draw();
	}

	void SetNextState(ShellPageId s)
	{
		nextPageId = s;
		leave = true;
	}

	void SetState(void)
	{
		pageId = nextPageId;
	}

	ShellPageId pageId, nextPageId;
	bool enter, leave;
};

void Shell::Init(void)
{
	shell = new ShellP();
}

void Shell::Clean(void)
{
	if (shell)
		delete shell;
}

AppState *Shell::GetState(void)
{
	return shell;
}

void ShellP::Enter(void)
{
	video->SetSize(320, 240);
	video->Clip(0, 0, 320, 240);
	pageId = SP_MAIN;
	enter = true;
	menu->Clear();
}

void ShellP::Leave(void)
{
	leave = true;
	ShellPage *page = NULL;
	switch (pageId)
	{
	case SP_MULTI_PLAYER:
		page = GetMultiPlayerPage();
		break;
	default:
		break;
	}
	if (page)
	{
		ShellState state(pageId, nextPageId, enter, leave);
		page->Update(state);
	}
}

void ShellP::Update(void)
{
	bool changed = true;
	while (changed)
	{
		ShellPage *page = NULL;
		switch (pageId) {
		case SP_MAIN:
			page = GetMainPage();
			break;
		case SP_SINGLE_PLAYER:
			page = GetSinglePlayerPage();
			break;
		case SP_MULTI_PLAYER:
			page = GetMultiPlayerPage();
			break;
		default:
			Assert(false);
			break;
		}
		if (page)
		{
			ShellState state(pageId, nextPageId, enter, leave);
			changed = page->Update(state);
		}
	}
}
