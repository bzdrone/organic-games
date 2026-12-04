#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Escape.h"
#include "Game.h"
#include "App.h"
#include "Menu.h"
#include "Storage.h"

class Escape1 : public Escape
{
public:
	Escape1(void)
		: Escape("Escape")
	{
	}

	virtual void Enter(void)
	{
		state = MAIN;
		enter = true;
		menu->Clear();
	}

	virtual void Store(void)
	{
		menu->Store();
		Storage::Store(&state, sizeof(state));
		Storage::Store(&nextState, sizeof(nextState));
		Storage::Store(&enter, sizeof(enter));
		Storage::Store(&leave, sizeof(leave));
	}

	virtual void Update(void);

	virtual void Draw(void)
	{
		menu->Draw();
	}

	enum State
	{
		MAIN
	};

	State state, nextState;
	bool enter, leave;

	void SetState(State s)
	{
		nextState = s;
		leave = true;
	}

	bool Main(void);
};

Escape *escape = NULL;

void Escape::Init(void)
{
	escape = new Escape1();
}

void Escape::Clean(void)
{
	if (escape)
		delete escape;
}

AppState *Escape::GetState(void)
{
	return escape;
}

void Escape1::Update(void)
{
	bool changed = true;
	while (changed)
	{
		switch (state)
		{
		case MAIN:
			changed = Main();
			break;
		}
	}
}

bool Escape1::Main(void)
{
	if (enter)
	{
		enter = false;
		leave = false;
		static char *items[] =
		{
			"Return to Game",
			"Abort Mission",
			"Quit"
		};
		menu->Set(SIZEOF(items), items);
	}
	if (leave)
	{
		state = nextState;
		enter = true;
		return true;
	}
	menu->Update();
	if (menu->select && !App::predicting)
	{
		switch (menu->selection)
		{
		case 0:
			App::SetState(AS_GAME);
			menu->SetPlayer(NULL);
			break;
		case 1:
			game->Finish(Game::FR_ABORT);
			App::SetState(AS_GAME);
			menu->SetPlayer(NULL);
			App::LeaveSession();
			break;
		case 2:
			if (menu->GetPlayer() == App::GetLocalPlayer(0))
			{
				// local player quits
				App::SetState(AS_QUIT);
				App::LeaveSession();
			}
			else
			{
				// remote players go back to game
				App::SetState(AS_GAME);
				menu->SetPlayer(NULL);
			}
			break;
		case 3:
		//	if ((localPlayer != NULL) && (localPlayer->controls.start))
		//		session->Leave();
			break;

		}
	}
	return false;
}
